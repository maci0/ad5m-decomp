#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>

#include <QtCore/QDebug>

extern FILE *vpopen(const char *cmd, const char *mode);
extern int vpclose(FILE *fp);

class Tool {
public:
    static int system(const char *cmd, std::vector<std::string> &resvec);
};

#line 152 "../source/common/Tool.cpp"
// ADDRESS: FIRMWAREEXE 0x0015beb8
// SYMBOL: _ZN4Tool6systemEPKcRSt6vectorISsSaISsEE
int __attribute__((optimize("no-section-anchors"))) Tool::system(const char *cmd, std::vector<std::string> &resvec) {
    resvec.clear();
    FILE *pp = vpopen(cmd, "r");
    if (!pp) {
        qCritical() << "../source/common/Tool.cpp" << __func__ << 158 << "open: " << strerror(errno);
        return -1;
    }
    char tmp[1024];
    while (fgets(tmp, sizeof(tmp), pp) != NULL) {
        size_t len = strlen(tmp);
        if (tmp[len - 1] == '\n') {
            tmp[len - 1] = '\0';
        }
        resvec.push_back(tmp);
    }
    vpclose(pp);
    return resvec.size();
}
