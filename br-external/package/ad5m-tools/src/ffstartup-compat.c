/*
 * ffstartup-compat: Clean-room open-source replacement for FlashForge's
 * ffstartup-arm launcher and process supervisor.
 *
 * Reads /opt/PROGRAM/ffstartup.cfg, resolves the newest semantic version
 * directories under /opt/PROGRAM/{kernel,control,library,software}/, loads
 * env.cfg (with $VAR / ${VAR} expansion), and supervises the target UI
 * process with restart-on-crash and clean SIGTERM/SIGINT forwarding.
 *
 * License: MIT
 */

#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <limits.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

#define MAX_LINE_LEN 2048
#define MAX_ARGS 64
#define MAX_ENV_RECORD 64

typedef struct {
    char program_root[PATH_MAX];
    char config_path[PATH_MAX];
    char target[PATH_MAX];
    char target_args[MAX_LINE_LEN];
    char env_file[PATH_MAX];
    char kernel_ver[128];
    char control_ver[128];
    char library_ver[128];
    char software_ver[128];
    bool restart_on_crash;
    int restart_delay_ms;
    int max_restarts;
    bool resolve_only;
} Config;

typedef struct {
    char kernel_dir[PATH_MAX];
    char control_dir[PATH_MAX];
    char library_dir[PATH_MAX];
    char software_dir[PATH_MAX];
    char env_cfg_path[PATH_MAX];
    char target_path[PATH_MAX];
} ResolvedPaths;

static volatile sig_atomic_t g_stop = 0;
static volatile sig_atomic_t g_child_pid = 0;

static void handle_signal(int sig) {
    g_stop = 1;
    pid_t child = (pid_t)g_child_pid;
    if (child > 0) {
        kill(child, sig);
    }
}

static char *trim_inplace(char *s) {
    while (*s && isspace((unsigned char)*s)) {
        s++;
    }
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[--len] = '\0';
    }
    return s;
}

static void strip_quotes_inplace(char *s) {
    size_t len = strlen(s);
    if (len >= 2 && ((s[0] == '"' && s[len - 1] == '"') ||
                     (s[0] == '\'' && s[len - 1] == '\''))) {
        memmove(s, s + 1, len - 2);
        s[len - 2] = '\0';
    }
}

static bool parse_bool(const char *val) {
    if (!val || !*val) {
        return false;
    }
    if (strcmp(val, "1") == 0 || strcmp(val, "true") == 0 ||
        strcmp(val, "TRUE") == 0 || strcmp(val, "yes") == 0 ||
        strcmp(val, "YES") == 0 || strcmp(val, "on") == 0) {
        return true;
    }
    return false;
}

/*
 * Semantic version comparator: compares dot/dash-separated segments numerically
 * when both segments are digits (so "5.10.0" > "5.2.0"), otherwise
 * lexicographically.
 */
static int compare_versions(const char *a, const char *b) {
    const char *pa = a;
    const char *pb = b;

    while (*pa || *pb) {
        while (*pa == '.' || *pa == '-' || *pa == '_') {
            pa++;
        }
        while (*pb == '.' || *pb == '-' || *pb == '_') {
            pb++;
        }
        if (!*pa && !*pb) {
            return 0;
        }
        if (!*pa) {
            return -1;
        }
        if (!*pb) {
            return 1;
        }

        const char *sa = pa;
        while (*pa && *pa != '.' && *pa != '-' && *pa != '_') {
            pa++;
        }
        size_t la = (size_t)(pa - sa);

        const char *sb = pb;
        while (*pb && *pb != '.' && *pb != '-' && *pb != '_') {
            pb++;
        }
        size_t lb = (size_t)(pb - sb);

        bool num_a = la > 0;
        for (size_t i = 0; i < la; i++) {
            if (!isdigit((unsigned char)sa[i])) {
                num_a = false;
                break;
            }
        }
        bool num_b = lb > 0;
        for (size_t i = 0; i < lb; i++) {
            if (!isdigit((unsigned char)sb[i])) {
                num_b = false;
                break;
            }
        }

        if (num_a && num_b) {
            /* Compare digit runs by stripped length, then lexically:
               truncating to a fixed buffer would tie distinct huge
               segments (and strtoul saturates past ULONG_MAX). */
            const char *na = sa;
            const char *nb = sb;
            while (na + 1 < sa + la && *na == '0') {
                na++;
            }
            while (nb + 1 < sb + lb && *nb == '0') {
                nb++;
            }
            size_t nla = (size_t)((sa + la) - na);
            size_t nlb = (size_t)((sb + lb) - nb);
            if (nla != nlb) {
                return nla < nlb ? -1 : 1;
            }
            int cmp = memcmp(na, nb, nla);
            if (cmp != 0) {
                return cmp < 0 ? -1 : 1;
            }
        } else {
            size_t min_len = la < lb ? la : lb;
            int cmp = memcmp(sa, sb, min_len);
            if (cmp != 0) {
                return cmp;
            }
            if (la != lb) {
                return (la < lb) ? -1 : 1;
            }
        }
    }
    return 0;
}

static bool is_directory(const char *path) {
    struct stat st;
    return stat(path, &st) == 0 && S_ISDIR(st.st_mode);
}

static int resolve_component_dir(const char *root, const char *component,
                                 const char *pinned_ver, char *out,
                                 size_t out_sz) {
    char base[PATH_MAX];
    int n = snprintf(base, sizeof(base), "%s/%s", root, component);
    if (n < 0 || (size_t)n >= sizeof(base)) {
        return -1;
    }

    if (pinned_ver && *pinned_ver && strcmp(pinned_ver, "latest") != 0) {
        n = snprintf(out, out_sz, "%s/%s", base, pinned_ver);
        if (n < 0 || (size_t)n >= out_sz) {
            return -1;
        }
        return is_directory(out) ? 0 : -1;
    }

    DIR *dir = opendir(base);
    if (!dir) {
        out[0] = '\0';
        return -1;
    }

    char best[256] = {0};
    struct dirent *ent;
    while ((ent = readdir(dir)) != NULL) {
        if (ent->d_name[0] == '.') {
            continue;
        }
        char cand[PATH_MAX];
        n = snprintf(cand, sizeof(cand), "%s/%s", base, ent->d_name);
        if (n < 0 || (size_t)n >= sizeof(cand)) {
            continue;
        }
        if (!is_directory(cand)) {
            continue;
        }
        if (best[0] == '\0' || compare_versions(ent->d_name, best) > 0) {
            snprintf(best, sizeof(best), "%s", ent->d_name);
        }
    }
    closedir(dir);

    if (best[0] == '\0') {
        out[0] = '\0';
        return -1;
    }

    n = snprintf(out, out_sz, "%s/%s", base, best);
    if (n < 0 || (size_t)n >= out_sz) {
        out[0] = '\0';
        return -1;
    }
    return 0;
}

static int load_config_file(const char *path, Config *cfg) {
    FILE *fp = fopen(path, "r");
    if (!fp) {
        return -1;
    }

    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *s = trim_inplace(line);
        if (*s == '\0' || *s == '#' || *s == ';' || *s == '[') {
            continue;
        }
        char *eq = strchr(s, '=');
        if (!eq) {
            continue;
        }
        *eq = '\0';
        char *key = trim_inplace(s);
        char *val = trim_inplace(eq + 1);
        strip_quotes_inplace(val);

        if (strcmp(key, "program_root") == 0 || strcmp(key, "root") == 0) {
            snprintf(cfg->program_root, sizeof(cfg->program_root), "%s", val);
        } else if (strcmp(key, "target") == 0 || strcmp(key, "app") == 0 ||
                   strcmp(key, "exec") == 0) {
            snprintf(cfg->target, sizeof(cfg->target), "%s", val);
        } else if (strcmp(key, "args") == 0) {
            snprintf(cfg->target_args, sizeof(cfg->target_args), "%s", val);
        } else if (strcmp(key, "env_file") == 0) {
            snprintf(cfg->env_file, sizeof(cfg->env_file), "%s", val);
        } else if (strcmp(key, "kernel") == 0 ||
                   strcmp(key, "kernel_version") == 0) {
            snprintf(cfg->kernel_ver, sizeof(cfg->kernel_ver), "%s", val);
        } else if (strcmp(key, "control") == 0 ||
                   strcmp(key, "control_version") == 0) {
            snprintf(cfg->control_ver, sizeof(cfg->control_ver), "%s", val);
        } else if (strcmp(key, "library") == 0 ||
                   strcmp(key, "library_version") == 0) {
            snprintf(cfg->library_ver, sizeof(cfg->library_ver), "%s", val);
        } else if (strcmp(key, "software") == 0 ||
                   strcmp(key, "software_version") == 0) {
            snprintf(cfg->software_ver, sizeof(cfg->software_ver), "%s", val);
        } else if (strcmp(key, "restart_on_crash") == 0) {
            cfg->restart_on_crash = parse_bool(val);
        } else if (strcmp(key, "restart_delay_ms") == 0) {
            char *end = NULL;
            long v = strtol(val, &end, 10);
            cfg->restart_delay_ms = (end != val && *end == '\0' && v >= 0 && v <= INT_MAX)
                                        ? (int)v : 0;
        } else if (strcmp(key, "max_restarts") == 0) {
            char *end = NULL;
            long v = strtol(val, &end, 10);
            cfg->max_restarts = (end != val && *end == '\0' && v >= 0 && v <= INT_MAX)
                                    ? (int)v : 0;
        }
    }

    fclose(fp);
    return 0;
}

static void expand_env_vars(const char *src, char *dst, size_t dst_sz) {
    size_t di = 0;
    const char *p = src;
    while (*p && di + 1 < dst_sz) {
        if (*p == '$') {
            p++;
            char var[128];
            size_t vi = 0;
            if (*p == '{') {
                p++;
                while (*p && *p != '}' && vi + 1 < sizeof(var)) {
                    var[vi++] = *p++;
                }
                if (*p == '}') {
                    p++;
                }
            } else {
                while (*p && (isalnum((unsigned char)*p) || *p == '_') &&
                       vi + 1 < sizeof(var)) {
                    var[vi++] = *p++;
                }
            }
            var[vi] = '\0';
            if (vi > 0) {
                const char *val = getenv(var);
                if (val) {
                    size_t vlen = strlen(val);
                    size_t avail = dst_sz - 1 - di;
                    size_t copy = vlen < avail ? vlen : avail;
                    memcpy(dst + di, val, copy);
                    di += copy;
                }
            }
        } else {
            dst[di++] = *p++;
        }
    }
    dst[di] = '\0';
}

static int load_env_cfg(const char *path, char loaded_keys[][128],
                        int *loaded_count, int max_keys) {
    FILE *fp = fopen(path, "r");
    if (!fp) {
        return -1;
    }

    char line[MAX_LINE_LEN];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *s = trim_inplace(line);
        if (*s == '\0' || *s == '#') {
            continue;
        }
        if (strncmp(s, "export ", 7) == 0 || strncmp(s, "export\t", 7) == 0) {
            s = trim_inplace(s + 7);
        }
        char *eq = strchr(s, '=');
        if (!eq) {
            continue;
        }
        *eq = '\0';
        char *key = trim_inplace(s);
        char *raw_val = trim_inplace(eq + 1);
        strip_quotes_inplace(raw_val);

        if (*key == '\0') {
            continue;
        }
        char expanded[MAX_LINE_LEN];
        expand_env_vars(raw_val, expanded, sizeof(expanded));
        setenv(key, expanded, 1);

        if (loaded_keys && loaded_count && *loaded_count < max_keys) {
            snprintf(loaded_keys[*loaded_count], 128, "%s", key);
            (*loaded_count)++;
        }
    }

    fclose(fp);
    return 0;
}

static void sleep_ms(int ms) {
    if (ms <= 0) {
        return;
    }
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (long)(ms % 1000) * 1000000L;
    while (nanosleep(&ts, &ts) == -1 && errno == EINTR && !g_stop) {
        /* continue remaining sleep unless signaled to stop */
    }
}

static int build_argv(const char *target_path, const char *extra_args,
                      char *arg_buf, size_t arg_buf_sz, char *argv_out[],
                      int max_argv) {
    int argc = 0;
    argv_out[argc++] = (char *)target_path;
    if (extra_args && *extra_args && argc + 1 < max_argv) {
        snprintf(arg_buf, arg_buf_sz, "%s", extra_args);
        char *p = arg_buf;
        while (*p && argc + 1 < max_argv) {
            while (*p && isspace((unsigned char)*p)) {
                p++;
            }
            if (!*p) {
                break;
            }
            argv_out[argc++] = p;
            while (*p && !isspace((unsigned char)*p)) {
                p++;
            }
            if (*p) {
                *p++ = '\0';
            }
        }
    }
    argv_out[argc] = NULL;
    return argc;
}

static void print_usage(const char *prog) {
    fprintf(stderr,
            "Usage: %s [options]\n"
            "  -r, --root <dir>              Program root (default: /opt/PROGRAM)\n"
            "  -c, --config <path>           Config file (default: <root>/ffstartup.cfg)\n"
            "  -t, --target <path>           Override target UI executable\n"
            "      --restart-delay-ms <ms>   Delay before restart (default: 1000)\n"
            "      --max-restarts <n>        Max restarts on crash (0 = unlimited)\n"
            "      --resolve, --dry-run      Print resolved paths/env and exit\n"
            "  -h, --help                    Show this help\n",
            prog);
}

int main(int argc, char *argv[]) {
    Config cfg;
    memset(&cfg, 0, sizeof(cfg));
    snprintf(cfg.program_root, sizeof(cfg.program_root), "/opt/PROGRAM");
    snprintf(cfg.target, sizeof(cfg.target), "firmwareExe");
    cfg.restart_on_crash = true;
    cfg.restart_delay_ms = 1000;
    cfg.max_restarts = 0;

    bool cli_root_set = false;
    bool cli_config_set = false;
    bool cli_target_set = false;
    bool cli_delay_set = false;
    bool cli_max_set = false;
    char cli_root[PATH_MAX] = {0};
    char cli_target[PATH_MAX] = {0};
    int cli_delay = 1000;
    int cli_max = 0;

    for (int i = 1; i < argc; i++) {
        if ((strcmp(argv[i], "-r") == 0 || strcmp(argv[i], "--root") == 0) &&
            i + 1 < argc) {
            if (snprintf(cli_root, sizeof(cli_root), "%s", argv[i + 1]) >=
                (int)sizeof(cli_root)) {
                fprintf(stderr, "ffstartup-compat: '--root' path too long\n");
                return 2;
            }
            i++;
            cli_root_set = true;
        } else if ((strcmp(argv[i], "-c") == 0 ||
                    strcmp(argv[i], "--config") == 0) &&
                   i + 1 < argc) {
            if (snprintf(cfg.config_path, sizeof(cfg.config_path), "%s",
                         argv[i + 1]) >= (int)sizeof(cfg.config_path)) {
                fprintf(stderr, "ffstartup-compat: '--config' path too long\n");
                return 2;
            }
            i++;
            cli_config_set = true;
        } else if ((strcmp(argv[i], "-t") == 0 ||
                    strcmp(argv[i], "--target") == 0) &&
                   i + 1 < argc) {
            if (snprintf(cli_target, sizeof(cli_target), "%s", argv[i + 1]) >=
                (int)sizeof(cli_target)) {
                fprintf(stderr, "ffstartup-compat: '--target' path too long\n");
                return 2;
            }
            i++;
            cli_target_set = true;
        } else if (strcmp(argv[i], "--restart-delay-ms") == 0 && i + 1 < argc) {
            char *end = NULL;
            long v = strtol(argv[i + 1], &end, 10);
            if (end == argv[i + 1] || *end != '\0' || v < 0 || v > INT_MAX) {
                fprintf(stderr, "ffstartup-compat: '--restart-delay-ms' needs a non-negative integer, got '%s'\n", argv[i + 1]);
                return 2;
            }
            cli_delay = (int)v;
            cli_delay_set = true;
            i++;
        } else if (strcmp(argv[i], "--max-restarts") == 0 && i + 1 < argc) {
            char *end = NULL;
            long v = strtol(argv[i + 1], &end, 10);
            if (end == argv[i + 1] || *end != '\0' || v < 0 || v > INT_MAX) {
                fprintf(stderr, "ffstartup-compat: '--max-restarts' needs a non-negative integer, got '%s'\n", argv[i + 1]);
                return 2;
            }
            cli_max = (int)v;
            cli_max_set = true;
            i++;
        } else if ((strcmp(argv[i], "-r") == 0 || strcmp(argv[i], "--root") == 0 ||
                    strcmp(argv[i], "-c") == 0 || strcmp(argv[i], "--config") == 0 ||
                    strcmp(argv[i], "-t") == 0 || strcmp(argv[i], "--target") == 0 ||
                    strcmp(argv[i], "--restart-delay-ms") == 0 ||
                    strcmp(argv[i], "--max-restarts") == 0) &&
                   i + 1 >= argc) {
            fprintf(stderr, "ffstartup-compat: option '%s' requires an argument\n", argv[i]);
            print_usage(argv[0]);
            return 2;
        } else if (strcmp(argv[i], "--resolve") == 0 ||
                   strcmp(argv[i], "--dry-run") == 0) {
            cfg.resolve_only = true;
        } else if (strcmp(argv[i], "-h") == 0 ||
                   strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        } else {
            fprintf(stderr, "ffstartup-compat: unknown option '%s'\n", argv[i]);
            print_usage(argv[0]);
            return 2;
        }
    }

    if (cli_root_set) {
        snprintf(cfg.program_root, sizeof(cfg.program_root), "%s", cli_root);
    }
    if (!cli_config_set) {
        if (snprintf(cfg.config_path, sizeof(cfg.config_path),
                     "%s/ffstartup.cfg", cfg.program_root) >=
            (int)sizeof(cfg.config_path)) {
            fprintf(stderr, "ffstartup-compat: config path too long\n");
            return 2;
        }
    }

    /* Config file is optional; defaults still apply if absent. */
    (void)load_config_file(cfg.config_path, &cfg);

    /* Explicit CLI overrides take precedence over config file. */
    if (cli_root_set) {
        snprintf(cfg.program_root, sizeof(cfg.program_root), "%s", cli_root);
    }
    if (cli_target_set) {
        snprintf(cfg.target, sizeof(cfg.target), "%s", cli_target);
    }
    if (cli_delay_set) {
        cfg.restart_delay_ms = cli_delay < 0 ? 0 : cli_delay;
    }
    if (cli_max_set) {
        cfg.max_restarts = cli_max < 0 ? 0 : cli_max;
    }

    ResolvedPaths rp;
    memset(&rp, 0, sizeof(rp));
    resolve_component_dir(cfg.program_root, "kernel", cfg.kernel_ver,
                          rp.kernel_dir, sizeof(rp.kernel_dir));
    resolve_component_dir(cfg.program_root, "control", cfg.control_ver,
                          rp.control_dir, sizeof(rp.control_dir));
    resolve_component_dir(cfg.program_root, "library", cfg.library_ver,
                          rp.library_dir, sizeof(rp.library_dir));
    resolve_component_dir(cfg.program_root, "software", cfg.software_ver,
                          rp.software_dir, sizeof(rp.software_dir));

    if (rp.kernel_dir[0]) {
        setenv("AD5M_KERNEL_DIR", rp.kernel_dir, 1);
    }
    if (rp.control_dir[0]) {
        setenv("AD5M_CONTROL_DIR", rp.control_dir, 1);
    }
    if (rp.library_dir[0]) {
        setenv("AD5M_LIBRARY_DIR", rp.library_dir, 1);
    }
    if (rp.software_dir[0]) {
        setenv("AD5M_SOFTWARE_DIR", rp.software_dir, 1);
    }

    if (cfg.env_file[0]) {
        snprintf(rp.env_cfg_path, sizeof(rp.env_cfg_path), "%s", cfg.env_file);
    } else if (rp.library_dir[0]) {
        int n = snprintf(rp.env_cfg_path, sizeof(rp.env_cfg_path),
                         "%.*s/env.cfg", (int)(sizeof(rp.env_cfg_path) - 10),
                         rp.library_dir);
        if (n < 0 || (size_t)n >= sizeof(rp.env_cfg_path)) {
            rp.env_cfg_path[0] = '\0';
        }
    }

    char loaded_keys[MAX_ENV_RECORD][128];
    int loaded_count = 0;
    if (rp.env_cfg_path[0]) {
        (void)load_env_cfg(rp.env_cfg_path, loaded_keys, &loaded_count,
                           MAX_ENV_RECORD);
    }

    if (cfg.target[0] == '/') {
        snprintf(rp.target_path, sizeof(rp.target_path), "%s", cfg.target);
    } else if (rp.software_dir[0]) {
        size_t dir_len = strlen(rp.software_dir);
        size_t tgt_len = strlen(cfg.target);
        if (dir_len + 1 + tgt_len < sizeof(rp.target_path)) {
            memcpy(rp.target_path, rp.software_dir, dir_len);
            rp.target_path[dir_len] = '/';
            memcpy(rp.target_path + dir_len + 1, cfg.target, tgt_len + 1);
        } else {
            fprintf(stderr, "ffstartup-compat: target path too long\n");
            return 1;
        }
    } else {
        snprintf(rp.target_path, sizeof(rp.target_path), "%s", cfg.target);
    }

    if (cfg.resolve_only) {
        printf("PROGRAM_ROOT=%s\n", cfg.program_root);
        printf("CONFIG_PATH=%s\n", cfg.config_path);
        printf("KERNEL_DIR=%s\n", rp.kernel_dir);
        printf("CONTROL_DIR=%s\n", rp.control_dir);
        printf("LIBRARY_DIR=%s\n", rp.library_dir);
        printf("SOFTWARE_DIR=%s\n", rp.software_dir);
        printf("ENV_CFG=%s\n", rp.env_cfg_path);
        printf("TARGET=%s\n", rp.target_path);
        printf("RESTART_ON_CRASH=%d\n", cfg.restart_on_crash ? 1 : 0);
        printf("RESTART_DELAY_MS=%d\n", cfg.restart_delay_ms);
        printf("MAX_RESTARTS=%d\n", cfg.max_restarts);
        for (int i = 0; i < loaded_count; i++) {
            const char *v = getenv(loaded_keys[i]);
            printf("ENV:%s=%s\n", loaded_keys[i], v ? v : "");
        }
        return 0;
    }

    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handle_signal;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGINT, &sa, NULL);

    char arg_buf[MAX_LINE_LEN];
    char *child_argv[MAX_ARGS];
    build_argv(rp.target_path, cfg.target_args, arg_buf, sizeof(arg_buf),
               child_argv, MAX_ARGS);

    int restarts = 0;
    int last_exit = 0;

    while (!g_stop) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("ffstartup-compat: fork");
            return 1;
        }
        if (pid == 0) {
            if (rp.software_dir[0] && chdir(rp.software_dir) != 0) {
                fprintf(stderr, "ffstartup-compat: chdir '%s' failed: %s\n",
                        rp.software_dir, strerror(errno));
            }
            execvp(child_argv[0], child_argv);
            fprintf(stderr, "ffstartup-compat: exec '%s' failed: %s\n",
                    child_argv[0], strerror(errno));
            _exit(127);
        }

        g_child_pid = pid;
        int status = 0;
        while (waitpid(pid, &status, 0) == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("ffstartup-compat: waitpid");
            return 1;
        }
        g_child_pid = 0;

        if (g_stop) {
            return 0;
        }

        if (WIFEXITED(status)) {
            last_exit = WEXITSTATUS(status);
            if (last_exit == 0) {
                return 0;
            }
            fprintf(stderr,
                    "ffstartup-compat: target '%s' exited with code %d\n",
                    rp.target_path, last_exit);
        } else if (WIFSIGNALED(status)) {
            int sig = WTERMSIG(status);
            last_exit = 128 + sig;
            fprintf(stderr,
                    "ffstartup-compat: target '%s' terminated by signal %d\n",
                    rp.target_path, sig);
        }

        if (!cfg.restart_on_crash) {
            return last_exit;
        }
        restarts++;
        if (cfg.max_restarts > 0 && restarts > cfg.max_restarts) {
            fprintf(stderr,
                    "ffstartup-compat: reached max restarts (%d), stopping\n",
                    cfg.max_restarts);
            return last_exit;
        }

        sleep_ms(cfg.restart_delay_ms);
    }

    return 0;
}
