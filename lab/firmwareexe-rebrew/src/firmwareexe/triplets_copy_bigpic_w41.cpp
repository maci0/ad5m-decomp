#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <functional>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>

// Minimal declarations matching stock AD5M Pro firmwareExe layouts.
// Separate TU required so GCC 4.9.4 inlines std::function's ctor via
// inline-functions-called-once (matching stock showBigPicture.cpp).
namespace ffsdk {
class FileManager {
public:
    static std::string fileName(const std::string &path);
    static int copy(const std::string &src, const std::string &dst,
                    const std::function<void(int, int)> &progressCb);
};
} // namespace ffsdk

class ShowBigPicture : public QDialog {
public:
    QString m_filePath; // +0x14
    void sig_copySuccessful();
    void sig_copyFailed();
};

extern void BigCameraPictureCopyProgressCB(int, int);

// Push __FUNCTION__ off .rodata+0x00 so GCC emits ldr r1, [pc, #imm] instead of movw/movt.
static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x00176c28
// SYMBOL: _Z27pthreadCopyBigCameraPicturePv
void *pthreadCopyBigCameraPicture(void *arg) {
    ShowBigPicture *self = (ShowBigPicture *)arg;
    qCritical() << "../source/dialog/showBigPicture.cpp" << __FUNCTION__;
    QString srcPath = self->m_filePath;
    QString targetPath = "/media/" + QString().fromStdString(ffsdk::FileManager::fileName(srcPath.toStdString()));
    qCritical() << "../source/dialog/showBigPicture.cpp" << __FUNCTION__ << "copy targetPath:" << targetPath;
    int ret = ffsdk::FileManager::copy(srcPath.toStdString(), targetPath.toStdString(),
                                       std::bind(BigCameraPictureCopyProgressCB,
                                                 std::placeholders::_1, std::placeholders::_2));
    qDebug() << "ffsdk::FileManager::copy log files end";
    if (ret == 0) {
        self->sig_copySuccessful();
    } else {
        self->sig_copyFailed();
    }
    return NULL;
}
