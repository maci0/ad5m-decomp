/*
 * ad5m-chime: Clean-room open-source replacement for FlashForge's `play`
 * completion chime utility.
 *
 * Synthesizes a 3-note ascending update-complete arpeggio (C5-E5-G5) using a
 * self-contained integer sine lookup table (no libm dependency) and outputs it
 * via:
 *   1. Buzzer sysfs toggle (--buzzer-sysfs <path> or auto-probed sysfs paths)
 *   2. OSS /dev/dsp (--oss <dev>)
 *   3. WAV file output (--wav <path>) or raw S16_LE PCM (--raw <path>)
 *   4. Console bell fallback (\a) unless --strict is given
 *
 * License: MIT
 */

#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

#ifdef __linux__
#include <linux/soundcard.h>
#endif

typedef struct {
    int freq_hz;
    int duration_ms;
} Note;

/* 64-entry signed 16-bit full-cycle sine lookup table (peak ~20000). */
static const int16_t SINE_LUT[64] = {
        0,   1960,   3902,   5806,   7654,   9428,  11111,  12688,
    14142,  15460,  16629,  17638,  18478,  19139,  19616,  19904,
    20000,  19904,  19616,  19139,  18478,  17638,  16629,  15460,
    14142,  12688,  11111,   9428,   7654,   5806,   3902,   1960,
        0,  -1960,  -3902,  -5806,  -7654,  -9428, -11111, -12688,
   -14142, -15460, -16629, -17638, -18478, -19139, -19616, -19904,
   -20000, -19904, -19616, -19139, -18478, -17638, -16629, -15460,
   -14142, -12688, -11111,  -9428,  -7654,  -5806,  -3902,  -1960,
};

static void sleep_ms(int ms) {
    if (ms <= 0) {
        return;
    }
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (long)(ms % 1000) * 1000000L;
    while (nanosleep(&ts, &ts) == -1 && errno == EINTR) {
    }
}

static size_t compute_total_samples(const Note *notes, size_t n_notes,
                                    int sample_rate) {
    size_t total = 0;
    for (size_t i = 0; i < n_notes; i++) {
        total += (size_t)(((uint64_t)notes[i].duration_ms * (uint64_t)sample_rate) /
                          1000U);
    }
    return total;
}

static int16_t *render_pcm(const Note *notes, size_t n_notes, int sample_rate,
                           size_t *out_samples) {
    size_t total = compute_total_samples(notes, n_notes, sample_rate);
    int16_t *buf = calloc(total > 0 ? total : 1, sizeof(int16_t));
    if (!buf) {
        return NULL;
    }

    size_t pos = 0;
    for (size_t i = 0; i < n_notes; i++) {
        size_t count =
            (size_t)(((uint64_t)notes[i].duration_ms * (uint64_t)sample_rate) /
                     1000U);
        int freq = notes[i].freq_hz;
        if (freq <= 0 || count == 0) {
            pos += count;
            continue;
        }
        /* 16.16 fixed-point phase step across 64-entry LUT. */
        uint32_t phase = 0;
        uint32_t step = (uint32_t)(((uint64_t)freq * (64ULL << 16)) /
                                   (uint64_t)sample_rate);
        size_t fade = count / 10;
        if (fade == 0) {
            fade = 1;
        }
        for (size_t s = 0; s < count; s++) {
            uint32_t idx = (phase >> 16) & 63U;
            int32_t sample = SINE_LUT[idx];
            if (s < fade) {
                sample = (int32_t)(((int64_t)sample * (int64_t)s) /
                                   (int64_t)fade);
            } else if (s + fade > count) {
                sample = (int32_t)(((int64_t)sample * (int64_t)(count - s)) /
                                   (int64_t)fade);
            }
            buf[pos + s] = (int16_t)sample;
            phase += step;
        }
        pos += count;
    }

    *out_samples = total;
    return buf;
}

static void put_le16(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)(v & 0xFFU);
    p[1] = (uint8_t)((v >> 8) & 0xFFU);
}

static void put_le32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xFFU);
    p[1] = (uint8_t)((v >> 8) & 0xFFU);
    p[2] = (uint8_t)((v >> 16) & 0xFFU);
    p[3] = (uint8_t)((v >> 24) & 0xFFU);
}

static int write_wav_file(const char *path, const int16_t *pcm,
                          size_t n_samples, int sample_rate) {
    FILE *fp = fopen(path, "wb");
    if (!fp) {
        return -1;
    }

    uint32_t data_bytes = (uint32_t)(n_samples * sizeof(int16_t));
    uint32_t riff_size = 36U + data_bytes;
    uint8_t hdr[44] = {0};
    memcpy(hdr + 0, "RIFF", 4);
    put_le32(hdr + 4, riff_size);
    memcpy(hdr + 8, "WAVE", 4);
    memcpy(hdr + 12, "fmt ", 4);
    put_le32(hdr + 16, 16U);                        /* PCM fmt chunk size */
    put_le16(hdr + 20, 1U);                         /* PCM format */
    put_le16(hdr + 22, 1U);                         /* mono */
    put_le32(hdr + 24, (uint32_t)sample_rate);      /* sample rate */
    put_le32(hdr + 28, (uint32_t)sample_rate * 2U); /* byte rate */
    put_le16(hdr + 32, 2U);                         /* block align */
    put_le16(hdr + 34, 16U);                        /* bits per sample */
    memcpy(hdr + 36, "data", 4);
    put_le32(hdr + 40, data_bytes);

    int rc = 0;
    if (fwrite(hdr, 1, sizeof(hdr), fp) != sizeof(hdr)) {
        rc = -1;
    } else if (n_samples > 0) {
        for (size_t i = 0; i < n_samples; i++) {
            uint8_t le[2];
            put_le16(le, (uint16_t)pcm[i]);
            if (fwrite(le, 1, 2, fp) != 2) {
                rc = -1;
                break;
            }
        }
    }
    if (fclose(fp) != 0) {
        rc = -1;
    }
    return rc;
}

static int write_raw_file(const char *path, const int16_t *pcm,
                          size_t n_samples) {
    FILE *fp = fopen(path, "wb");
    if (!fp) {
        return -1;
    }
    int rc = 0;
    for (size_t i = 0; i < n_samples; i++) {
        uint8_t le[2];
        put_le16(le, (uint16_t)pcm[i]);
        if (fwrite(le, 1, 2, fp) != 2) {
            rc = -1;
            break;
        }
    }
    if (fclose(fp) != 0) {
        rc = -1;
    }
    return rc;
}

static int write_sysfs_str(const char *path, const char *val) {
    int fd = open(path, O_WRONLY);
    if (fd < 0) {
        return -1;
    }
    size_t len = strlen(val);
    ssize_t w = write(fd, val, len);
    close(fd);
    return (w == (ssize_t)len) ? 0 : -1;
}

static int play_buzzer_sysfs(const char *path, const Note *notes,
                             size_t n_notes) {
    if (write_sysfs_str(path, "0") != 0) {
        return -1;
    }
    for (size_t i = 0; i < n_notes; i++) {
        if (notes[i].freq_hz > 0) {
            if (write_sysfs_str(path, "1") != 0) {
                return -1;
            }
            sleep_ms(notes[i].duration_ms);
            (void)write_sysfs_str(path, "0");
        } else {
            sleep_ms(notes[i].duration_ms);
        }
    }
    return 0;
}

static int play_oss(const char *dev, const int16_t *pcm, size_t n_samples,
                    int sample_rate) {
#ifdef __linux__
    int fd = open(dev, O_WRONLY);
    if (fd < 0) {
        return -1;
    }
    int fmt = AFMT_S16_LE;
    int ch = 1;
    int rate = sample_rate;
    if (ioctl(fd, SNDCTL_DSP_SETFMT, &fmt) < 0 ||
        ioctl(fd, SNDCTL_DSP_CHANNELS, &ch) < 0 ||
        ioctl(fd, SNDCTL_DSP_SPEED, &rate) < 0) {
        close(fd);
        return -1;
    }
    const uint8_t *bytes = (const uint8_t *)pcm;
    size_t remaining = n_samples * sizeof(int16_t);
    while (remaining > 0) {
        ssize_t w = write(fd, bytes, remaining);
        if (w < 0) {
            if (errno == EINTR) {
                continue;
            }
            close(fd);
            return -1;
        }
        bytes += w;
        remaining -= (size_t)w;
    }
    close(fd);
    return 0;
#else
    (void)dev;
    (void)pcm;
    (void)n_samples;
    (void)sample_rate;
    return -1;
#endif
}

static void print_usage(const char *prog) {
    fprintf(stderr,
            "Usage: %s [options]\n"
            "  --wav <path>           Write synthesized chime as 16-bit mono WAV\n"
            "  --raw <path>           Write synthesized chime as raw S16_LE PCM\n"
            "  --oss <dev>            Play via OSS device (default: /dev/dsp)\n"
            "  --buzzer-sysfs <path>  Pulse buzzer sysfs node (1/0)\n"
            "  --note-ms <ms>         Override base note duration (default: 120)\n"
            "  --sample-rate <hz>     Override sample rate (default: 44100)\n"
            "  --strict               Exit non-zero if no audio backend succeeds\n"
            "  -h, --help             Show this help\n",
            prog);
}

int main(int argc, char *argv[]) {
    const char *wav_path = NULL;
    const char *raw_path = NULL;
    const char *oss_dev = NULL;
    const char *buzzer_path = NULL;
    int note_ms = 120;
    int sample_rate = 44100;
    bool strict = false;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--wav") == 0 && i + 1 < argc) {
            wav_path = argv[++i];
        } else if (strcmp(argv[i], "--raw") == 0 && i + 1 < argc) {
            raw_path = argv[++i];
        } else if (strcmp(argv[i], "--oss") == 0 && i + 1 < argc) {
            oss_dev = argv[++i];
        } else if (strcmp(argv[i], "--buzzer-sysfs") == 0 && i + 1 < argc) {
            buzzer_path = argv[++i];
        } else if ((strcmp(argv[i], "--wav") == 0 || strcmp(argv[i], "--raw") == 0 ||
                    strcmp(argv[i], "--oss") == 0 ||
                    strcmp(argv[i], "--buzzer-sysfs") == 0 ||
                    strcmp(argv[i], "--note-ms") == 0 ||
                    strcmp(argv[i], "--sample-rate") == 0) &&
                   i + 1 >= argc) {
            fprintf(stderr, "ad5m-chime: option '%s' requires an argument\n", argv[i]);
            print_usage(argv[0]);
            return 2;
        } else if (strcmp(argv[i], "--note-ms") == 0 && i + 1 < argc) {
            char *end = NULL;
            errno = 0;
            long v = strtol(argv[++i], &end, 10);
            if (errno != 0 || end == argv[i] || *end != '\0' || v < 1 || v > 10000) {
                fprintf(stderr, "ad5m-chime: '--note-ms' needs an integer in 1..10000, got '%s'\n", argv[i]);
                return 2;
            }
            note_ms = (int)v;
        } else if (strcmp(argv[i], "--sample-rate") == 0 && i + 1 < argc) {
            char *end = NULL;
            errno = 0;
            long v = strtol(argv[++i], &end, 10);
            if (errno != 0 || end == argv[i] || *end != '\0' || v < 8000 || v > 96000) {
                fprintf(stderr, "ad5m-chime: '--sample-rate' needs an integer in 8000..96000, got '%s'\n", argv[i]);
                return 2;
            }
            sample_rate = (int)v;
        } else if (strcmp(argv[i], "--strict") == 0) {
            strict = true;
        } else if (strcmp(argv[i], "-h") == 0 ||
                   strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        } else {
            fprintf(stderr, "ad5m-chime: unknown option '%s'\n", argv[i]);
            print_usage(argv[0]);
            return 2;
        }
    }

    int gap_ms = note_ms / 4;
    if (gap_ms < 1) {
        gap_ms = 1;
    }
    const Note chime[] = {
        {523, note_ms},         /* C5 */
        {0, gap_ms},            /* rest */
        {659, note_ms},         /* E5 */
        {0, gap_ms},            /* rest */
        {784, note_ms * 2},     /* G5 */
    };
    const size_t n_notes = sizeof(chime) / sizeof(chime[0]);

    if (buzzer_path) {
        if (play_buzzer_sysfs(buzzer_path, chime, n_notes) != 0) {
            fprintf(stderr, "ad5m-chime: buzzer sysfs '%s' failed: %s\n",
                    buzzer_path, strerror(errno));
            return 1;
        }
        return 0;
    }

    size_t n_samples = 0;
    int16_t *pcm = render_pcm(chime, n_notes, sample_rate, &n_samples);
    if (!pcm) {
        fprintf(stderr, "ad5m-chime: out of memory\n");
        return 1;
    }

    int rc = 0;
    const char *fail_path = NULL;
    if (wav_path) {
        rc = write_wav_file(wav_path, pcm, n_samples, sample_rate);
        fail_path = wav_path;
    } else if (raw_path) {
        rc = write_raw_file(raw_path, pcm, n_samples);
        fail_path = raw_path;
    } else if (oss_dev) {
        rc = play_oss(oss_dev, pcm, n_samples, sample_rate);
        fail_path = oss_dev;
    } else {
        /* Default auto-probe: buzzer sysfs -> OSS /dev/dsp -> console bell. */
        static const char *const SYSFS_CANDIDATES[] = {
            "/sys/class/leds/buzzer/brightness",
            "/sys/class/pwm/pwmchip0/pwm0/enable",
        };
        bool played = false;
        for (size_t i = 0;
             i < sizeof(SYSFS_CANDIDATES) / sizeof(SYSFS_CANDIDATES[0]); i++) {
            if (play_buzzer_sysfs(SYSFS_CANDIDATES[i], chime, n_notes) == 0) {
                played = true;
                break;
            }
        }
        if (!played && play_oss("/dev/dsp", pcm, n_samples, sample_rate) == 0) {
            played = true;
        }
        if (!played) {
            if (strict) {
                rc = 1;
            } else {
                fputc('\a', stdout);
                fflush(stdout);
            }
        }
    }

    if (rc != 0 && fail_path) {
        fprintf(stderr, "ad5m-chime: failed to write/play '%s': %s\n",
                fail_path, strerror(errno));
    }
    free(pcm);
    return rc == 0 ? 0 : 1;
}
