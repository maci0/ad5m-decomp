#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <iostream>
#include <string>

#ifndef QT_NO_EXCEPTIONS
#define QT_NO_EXCEPTIONS
#endif

// __func__ .rodata anchor prime (camera_ui.cpp precedent): GCC 4.9.4
// pools __func__ string addresses (ldr [pc]) for qCritical()/qDebug()
// users once an anchor __func__ array exists; without it the movw/
// movt materialization misses stock by one pool word (getUserBufferInfo
// 0x21e0d0: first-pooled user in this TU).
static const char *__attribute__((used)) s_camera10_rodata_anchor_fn() { return __func__; }

// InputCamera TU (class-owned consolidation): single InputCamera
// cluster 0x0021dcfc..0x0021fb14, 10 bodies in stock VA order, all
// under -O2 -std=gnu++11 -ffunction-sections. The first 7 have
// toml rows (verified against rebrew-functions.toml): the first 3
// (setSnapShotFileName 0x21dcfc, getSnapShotFilePathName 0x21dda0,
// setSnapshotDir 0x21dfc8) carry file=/name=/symbol= with no -I
// (stub Qt below, RELOC); the other 4 (getUserBufferInfo 0x21e0d0,
// stopCameraThread 0x21e274, transforImageError 0x21e46c,
// getCameraCaptureFps 0x21f274) carry source= rows (no
// kind=/name=/symbol=) whose recorded cflags add
// -I../../build/upstream-libs/qt-4.8.6/include (real Qt headers,
// via the __has_include branch below). Per-file `rebrew test
// src/firmwareexe/ff_batch10_camera.cpp --no-promote` passed all
// 7 RELOC (164/296/262/420/504/548/564B) pre-2026-12-15 additions.
// The last 3 (startCaptureImageError 0x21f4a8 672B,
// getCameraFrameFormat 0x21f748 972B, setCameraFrameFormat
// 0x21fb14 476B; sizes vs firmwareExe .symtab FUNC rows) now
// carry toml rows via `rebrew test --va/--size/--cflags`
// (Qt-include flags): startCaptureImageError RELOC 672B;
// getCameraFrameFormat/setCameraFrameFormat SIZE_MISMATCH with
// blockers recorded (see rebrew-functions.toml). SYMBOL corrected to the
// symtab spelling _ZN11InputCamera20... (this TU formerly
// spelled 19..., not in .symtab, so no object symbol ever
// matched) and its first qCritical removed -- stock 0x21f748
// opens with the VIDIOC_G_FMT ioctl (movw r1,#0x5604 / blx
// ioctl) and logs only on ret==-1; setCameraFrameFormat still
// near-miss (scheduler width/height load pairing + cold-block
// layout, obj 480 vs 476B).
// Do not hand-edit toml. Class stub reconciled with camera_ui.cpp
// (fuller InputCamera). InputCamera.cpp TU provenance (45
// functions in tu-coverage.txt, 19 matched: 14 in camera_ui.cpp,
// 10 here, 2 in flashforge_ui.cpp, 1 D0Ev stub in
// ff_batch7_dtors.cpp; ff_batch7_controllers.cpp holds only the
// CameraWorker projection reaching InputCamera tail slots, no
// InputCamera ADDRESS) spans two normalised flag groups -- this
// TU's -O2 -std=gnu++11 -ffunction-sections (10 here + 2 in
// camera_ui.cpp at 0x21e690/0x21e930) vs plain -O2 (elsewhere,
// incl. the dtors row with empty top-level cflags). Single
// inputcamera.cpp would mix those groups and swallow the flag
// split; keep this -ffunction-sections cluster as its own
// class-owned TU (do not merge -O0 ffsdk TUs here).
// moc_InputCamera companions stay with their plain -O2 homes
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero LIBRARY rows bound here (7 toml-bound bodies: 3 file= FUNCTION/RELOC rows + 4 source= rows with no kind= -- first-party either way, never LIBRARY; 3 ADDRESS-only bodies above likewise first-party);
// toolchain-archive probes (libstdc++.a 5/170B already LIBRARY,
// libc_nonshared.a 5/96B untomled, libgcc.a 0; upstream source-dir
// dry-runs zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2,
// paho-mqtt-c 156/-O3 -fPIC -- all already LIBRARY) touch none of
// this TU's VAs. Do not hand-edit toml.
// (qt_static_metacall 0x271508 EXACT in ff_batch7_moc.cpp,
// metaObject 0x27150c, qt_metacast 0x271520, qt_metacall 0x27154c).
// Return types: int here is binary-proven (setSnapshotDir -1 path
// mov.w r0,#-1 @0x21e098, success movs r0,#0 @0x21e020; same pattern
// 0x21dd1a/0x21ddfe in the other two). camera_ui.cpp previously
// spelled these three void (conflicting return type across TUs;
// mangled symbol identical, so link succeeded with UB); it now
// spells int, reconciled with this TU. Vtable/meta verified vs symtab:
// _ZTV11InputCamera @0x3e5c70 OBJECT 56 .rodata, _ZTI11InputCamera
// @0x3e5c64 OBJECT 12 (words {0x6a1508, name 0x3e5c54, base
// _ZTI7QObject @0x6a14d8 OBJECT 8 .bss sec26}), SMO
// _ZN11InputCamera16staticMetaObjectE @0x3e5bf8 OBJECT 16 (super
// QObject @0x6a14b8, stringdata 13B @0x3e5c08, data 60B @0x3e5c18:
// revision 6, 0 methods/signals — qt_static_metacall @0x271508 is
// 2B bx lr, consistent). This TU defines no vtable/meta objects.

// Real Qt 4.8.6 headers when built with the Qt include path
// (the 4 source= rows above add the Qt -I; the 3 file= rows do
// not, so the stub branch verifies those; stub layout matches
// upstream: QTextStream sole d_ptr 4B, QString sole Data* d 4B,
// QDebug::Stream {ts,buffer,ref,type,space,message_output}).
#if defined(__has_include) && __has_include(<QtCore/QDebug>)
#include <QtCore/QDebug>
#include <QtCore/QTextStream>
#else
enum QtMsgType { QtDebugMsg, QtWarningMsg, QtCriticalMsg, QtFatalMsg };
class QTextStreamPrivate;
class QTextStream {
    QTextStreamPrivate *d_ptr; // +0x00 (4B, qtextstream.h)
public:
    QTextStream();
    ~QTextStream();
};
class QString {
    struct Data *d; // +0x00 (4B, qstring.h)
public:
    QString();
    ~QString();
};
class QDebug {
public:
    struct Stream {
        QTextStream ts;      // +0x00 (4B)
        QString buffer;      // +0x04 (4B)
        int ref;             // +0x08
        QtMsgType type;      // +0x0c
        bool space;          // +0x10
        bool message_output; // +0x11
    } *stream;
    QDebug(QtMsgType t);
    ~QDebug();
    QDebug &operator<<(const char *t);
    QDebug &operator<<(bool t);
};

static inline QDebug qDebug() { return QDebug(QtDebugMsg); }
static inline QDebug qCritical() { return QDebug(QtCriticalMsg); }
// 16B QMetaObject stub (moc_show_camera_picture.cpp shape) so
// InputCamera::staticMetaObject below types at stock size 16
// (void* / empty stub would type it 4B/1B). Only used as a
// static member type; no body here touches the SMO.
struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
    enum Call {
        InvokeMetaMethod = 0, ReadProperty, WriteProperty, ResetProperty,
        QueryPropertyDesignable, QueryPropertyScriptable,
        QueryPropertyStored, QueryPropertyEditable, QueryPropertyUser,
        CreateInstance
    };
};
class QObject;
#endif

namespace ffsdk {
// Canonical layout per ffsdk.cpp (also ff_batch7_controllers.cpp):
// one pthread_mutex_t (24B on ARM32). Used for InputCamera's
// m_rtmpMutex/m_errorMutex/m_runningMutex/m_exitMutex below, whose
// offsets were proven in camera_ui.cpp. Trivially-copyable member
// (no ctor/dtor declared): this TU touches only +0x33c/+0x340, so
// the member spelling changes no codegen; ffsdk.cpp owns the locks.
class Mutex {
public:
    pthread_mutex_t m_mutex;
    void lock();
    void unlock();
};
} // namespace ffsdk

// Head members per camera_ui.cpp canonical InputCamera (same
// offsets; the first three bodies touch only +0x33c/+0x340, the
// remaining four touch m_fd/m_clientInfo/mutexen below):
// m_rtmpStreamStatus@+0x20 (getRtmpStreamStatus 0x21df30 locks
// m_rtmpMutex@+0x24, ffsdk::Mutex 24B),
// m_fd@+0x58 (checkCameraSupportFormat ioctl fd), m_fmtDesc@+0xcc
// (V4l2FmtDesc 64B, ioctl 0xc0405602), m_clientInfo@+0x304
// (getConnectedClientNumber locks m_clientInfo->mutex).
struct V4l2FmtDesc {
    uint32_t index;          // +0x00
    uint32_t type;           // +0x04
    uint32_t flags;          // +0x08
    uint8_t description[32]; // +0x0c
    uint32_t pixelformat;    // +0x2c
    uint32_t reserved[4];    // +0x30 (64B total)
};

// v4l2_format head at InputCamera +0x10c (20B evidenced prefix):
// setCameraFrameFormat 0x21fb14 stores type=1@+0x10c,
// m_frameWidth@+0x110, m_frameHeight@+0x114, 'MJPG'@+0x118,
// field=4@+0x11c; getCameraFrameFormat 0x21f748 logs fmt.type/
// pix.width/pix.height/pix.field from the same words. Only the
// five touched words are spelled; the kernel pix tail stays pad.
struct V4l2Format {
    uint32_t type;        // +0x00 (VIDIOC_G_FMT ioctl 0xc0cc5604)
    uint32_t width;       // +0x04 (pix.width)
    uint32_t height;      // +0x08 (pix.height)
    uint32_t pixelformat; // +0x0c ('MJPG')
    uint32_t field;       // +0x10 (pix.field)
};

// v4l2_requestbuffers at InputCamera +0x2a4 (20B, ioctl
// 0xc0145608 in requestVideoBufferFromTheKernel 0x223e74:
// count=2@+0x2a4, type=1@+0x2a8, memory=1@+0x2ac).
struct V4l2RequestBuffers {
    uint32_t count;    // +0x00
    uint32_t type;     // +0x04
    uint32_t memory;   // +0x08
    uint32_t reserved[2]; // +0x0c (20B total)
};

// v4l2_buffer at InputCamera +0x2b8 (68B, ioctl 0xc0445609 in
// mapVideoBufferToUserSpace 0x224204: index=0@+0x2b8, type=1@
// +0x2bc, memory=1@+0x2e8, offset@+0x2ec, length@+0x2f0 fed to
// mmap). Untouched middle/tail words stay pad.
struct V4l2BufferTimecode {
    uint32_t type;      // +0x00
    uint32_t flags;     // +0x04
    uint8_t frames[4];  // +0x08
    uint8_t pad0[4];    // +0x0c..+0x0f (12B total)
};

struct V4l2Buffer {
    uint32_t index;     // +0x00
    uint32_t type;      // +0x04
    uint32_t bytesused; // +0x08 (kernel v4l2_buffer)
    uint32_t flags;     // +0x0c
    uint32_t field;     // +0x10
    struct timeval timestamp; // +0x14 (8B on ARM32)
    V4l2BufferTimecode timecode; // +0x1c (12B)
    uint32_t sequence;  // +0x28
    uint32_t memory;    // +0x30
    uint32_t offset;    // +0x34 (m.offset union word)
    uint32_t length;    // +0x38
    uint32_t reserved2; // +0x3c
    uint32_t reserved;  // +0x40 (68B total)
};

struct CameraClientInfo;

// user_buffer_info (getUserBufferInfo 0x21e0d0: str this+0x2b8@[out+0],
// this+0x2fc@[out+4], m_fd@[out+8], m_clientInfo@[out+12]). The +0x04
// word is the mmap starts array: mapVideoBufferToUserSpace 0x224314
// stores calloc(count,8) there, the loop fills starts[i].start/length.
struct user_buffer_info {
    void *mmap;                   // +0x00 (&m_v4l2Buffer)
    void *mmapStarts;             // +0x04 (was field4)
    int fd;                       // +0x08
    CameraClientInfo *clientInfo; // +0x0c
};

// VIDIOC_G_PARM (0xc0cc5615) target at this+0x1d8 in getCameraCaptureFps
// 0x21f274: numerator@+0x1e4, denominator@+0x1e8, uidiv denom/num.
struct V4l2StreamParm {
    uint8_t pad0[12];     // +0x00..+0x0b
    uint32_t numerator;   // +0x0c
    uint32_t denominator; // +0x10
};

struct CameraClientInfo {
    uint8_t pad0[8];       // +0x00 (unaccessed head; canonical camera_ui.cpp pad0)
    int clientCount;       // +0x08 (getConnectedClientNumber ldr @0x21dca0)
    pthread_mutex_t mutex; // +0x0c (24B)
};

class InputCamera {
public:
    // Qt4 meta-object storage in stock (this TU defines no
    // vtable/meta objects, header note):
    // _ZN11InputCamera16staticMetaObjectE @0x3e5bf8 OBJECT 16
    // .rodata (super
    // _ZN7QObject16staticMetaObjectE @0x6a14b8, stringdata 13B
    // @0x3e5c08, data 60B @0x3e5c18; _ZTV11InputCamera @0x3e5c70
    // OBJECT 56). Canonical spelling per
    // include/classes/InputCamera.h (16B QMetaObject stub above
    // on the stub path; real Qt type on the source= path):
    static const QMetaObject staticMetaObject;
    // _ZN11InputCamera25staticMetaObjectExtraDataE @0x3e5ca8 8B
    // GLOBAL HIDDEN .rodata (SMO word3 extradata={0,0x271509} =
    // {0, qt_static_metacall Thumb+1}); real type is
    // QMetaObjectExtraData {objects*, static_metacall} (8B ARM32;
    // ff_batch9_moc03.cpp precedent) -- a lone `static const void*`
    // per InputCamera.h would type it 4B. Decl-only; no body here
    // touches either word, codegen-neutral.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    // Reconciled with camera_ui.cpp's fuller InputCamera (verified
    // against firmwareExe): m_snapMutex@+0x308 (pthread_mutex_t, 24B),
    // m_openMutex@+0x320 (24B), m_snapShot@+0x338, m_cameraOpenStatus@
    // +0x339 (set/getSnapShot 0x21dcc0/0x21dce0: add r?,#0x308 +
    // strb/ldrb [this,#0x338]; set/getCameraOpenStatus 0x21ded8/
    // 0x21def8: add.w #0x320 + strb/ldrb [this,#0x339]). The strings
    // then follow: C2 0x21ebe0/0x21ebee and D2 0x221f3e/0x221f30 prove
    // std::string @+0x33c (snapshot dir, default "/data/camera" in
    // setSnapshotDir 0x21dfc8: add.w r4,r0,#0x33c) and @+0x340
    // (snapshot file name, default "camera.jpg" in
    // setSnapShotFileName 0x21dcfc: add.w r4,r0,#0x340;
    // getSnapShotFilePathName 0x21dda0: add.w #0x33c/#0x340).
    // +0x344 is m_cameraCaptureWaitTime (flashforge_ui.cpp / ctor
    // 0x21ec02 str.w [r4,#0x344]=0x4e20; set/get 0x21dec8/0x21ded0),
    // +0x348 m_transforImageError (0x21df14 ldrb [r4,#0x348] under
    // mutex +0x354), +0x34c m_streamFlag (D2 0x221f02 str.w 0),
    // +0x350 m_canSendFrame (camera_ui sendFrame).
    // Spelled vptr-first (not : public QObject) to keep this TU's
    // -ffunction-sections codegen: camera_ui.cpp's QObject base
    // would emit a derived vtable here. Same +0x00 word.
    void *vptr;                     // +0x00 (QObject vptr, camera_ui.cpp InputCamera : public QObject; _ZTV11InputCamera @0x3e5c70)
    uint8_t pad0[0x1c];             // +0x04..+0x1f
    bool m_rtmpStreamStatus;        // +0x20
    uint8_t pad21[3];               // +0x21..+0x23
    ffsdk::Mutex m_rtmpMutex;       // +0x24 (24B -> 0x3c)
    uint8_t pad3c[0x18];            // +0x3c..+0x53
    // Device path string at +0x54: ctor 0x21eb84 add.w r0,r4,#84 +
    // bl string-ctor("/dev/video0" @0x3ae128), D2 disposes [this+84],
    // openCameraDevice 0x2204e8/0x2204f6 loads [r7,#84] and passes
    // the data pointer to open(...,0x80002) storing the fd at +0x58.
    std::string m_devPath;          // +0x54 (4B COW, "/dev/video0")
    int m_fd;                       // +0x58
    // Frame size at +0x5c/+0x60: ctor 0x21ebd6/0x21ebd8 stores
    // 480/640; setCameraFrameFormat copies them into the
    // v4l2_format pix.width/pix.height words (+0x110/+0x114).
    int m_frameWidth;               // +0x5c (480)
    int m_frameHeight;              // +0x60 (640)
    uint8_t pad64[0xcc - 0x64];     // +0x64..+0xcb
    V4l2FmtDesc m_fmtDesc;          // +0xcc (64B -> 0x10c)
    V4l2Format m_fmt;               // +0x10c (20B evidenced head)
    uint8_t pad120[0x1d8 - 0x120];  // +0x120..+0x1d7
    V4l2StreamParm m_streamParm;    // +0x1d8 (getCameraCaptureFps ioctl target)
    uint8_t pad1ec[0x2a4 - 0x1ec];  // +0x1ec..+0x2a3
    V4l2RequestBuffers m_reqBufs;   // +0x2a4 (20B -> 0x2b8)
    V4l2Buffer m_v4l2Buffer;        // +0x2b8 (68B -> 0x2fc; was m_mmap)
    // mmap starts array at +0x2fc: calloc(count,8) 0x224314, filled
    // with {start,length} pairs by the mmap loop, handed out via
    // user_buffer_info.mmapStarts and freed at +0x2fc in
    // startCaptureImageError 0x21f4cc (munmap per element, then 0).
    void *m_mmapStarts;             // +0x2fc (was m_field2fc)
    // Capture thread handle at +0x300: ctor zeroes it 0x21ed30,
    // stopCameraThreadAndWait 0x221754 tests it and pthread_joins
    // [this+0x300] via 0x314c4, clearing it after the D2 wait.
    pthread_t m_thread;             // +0x300 (was m_field300)
    CameraClientInfo *m_clientInfo; // +0x304
    pthread_mutex_t m_snapMutex;    // +0x308 (24B -> 0x320)
    pthread_mutex_t m_openMutex;    // +0x320 (24B -> 0x338)
    bool m_snapShot;                // +0x338
    bool m_cameraOpenStatus;        // +0x339
    uint8_t pad33a[2];
    // std::string is 4B (single _M_dataplus ptr, pre-C++11 ABI):
    // m_snapDir@0x33c (add.w #0x33c in setSnapshotDir 0x21dfc8),
    // m_snapFileName@0x340 (add.w #0x340 in setSnapShotFileName
    // 0x21dcfc). Size 4 verified; total tail unchanged.
    std::string m_snapDir;          // +0x33c
    std::string m_snapFileName;     // +0x340
    int m_cameraCaptureWaitTime;    // +0x344
    // Tail reconciled with camera_ui.cpp's InputCamera (same
    // offsets; transforImageError touches it, the rest do not):
    // getTransforImageError 0x21df14 ldrb [this,#0x348] under
    // m_errorMutex@+0x354; D2 0x221f02 str.w 0 @+0x34c;
    // sendFrame 0x21e8c8 tests m_streamFlag/m_canSendFrame;
    // getCameraRunning 0x21df4c / getCameraThreadExited
    // 0x21df88 prove +0x36c/+0x370 and +0x388/+0x38c.
    bool m_transforImageError;      // +0x348
    uint8_t pad349[3];              // +0x349..+0x34b alignment to m_streamFlag (was pad348)
    int m_streamFlag;               // +0x34c
    bool m_canSendFrame;            // +0x350
    uint8_t pad351[3];              // +0x351..+0x353 alignment to m_errorMutex (was pad350)
    ffsdk::Mutex m_errorMutex;      // +0x354 (24B -> 0x36c)
    bool m_cameraRunning;           // +0x36c
    uint8_t pad36d[3];              // +0x36d..+0x36f alignment to m_runningMutex (was pad36c)
    ffsdk::Mutex m_runningMutex;    // +0x370 (24B -> 0x388)
    bool m_cameraThreadExited;      // +0x388
    uint8_t pad389[3];              // +0x389..+0x38b alignment to m_exitMutex (was pad388)
    ffsdk::Mutex m_exitMutex;       // +0x38c (24B -> 0x3a4)

    int setSnapShotFileName(const std::string &name);
    int setSnapshotDir(const std::string &dir);
    int getSnapShotFilePathName(std::string &out);
    void getUserBufferInfo(user_buffer_info &info);
    void stopCameraThread();
    void transforImageError(bool error);
    int getCameraCaptureFps();
    int startCaptureImageError();
    int setCameraFrameFormat();
    int getCameraFrameFormat();
    int closeCameraDevice();
};

// ADDRESS: FIRMWAREEXE 0x0021dcfc
// SYMBOL: _ZN11InputCamera19setSnapShotFileNameERKSs
int InputCamera::setSnapShotFileName(const std::string &name)
{
    m_snapFileName = name;
    if (m_snapFileName == "") {
        m_snapFileName = std::string("camera.jpg");
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021dda0
// SYMBOL: _ZN11InputCamera23getSnapShotFilePathNameERSs
int InputCamera::getSnapShotFilePathName(std::string &out)
{
    out = m_snapDir + "/" + m_snapFileName;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021dfc8
// SYMBOL: _ZN11InputCamera14setSnapshotDirERKSs
int InputCamera::setSnapshotDir(const std::string &dir)
{
    m_snapDir = dir;
    if (m_snapDir == "") {
        m_snapDir = std::string("/data/camera");
    }
    if (access(m_snapDir.c_str(), F_OK) < 0) {
        if (mkdir(m_snapDir.c_str(), 0775) < 0) {
            qCritical() << "../source/videoStreamer/InputCamera.cpp" << "setSnapshotDir" << "mkdir error.";
            return -1;
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0021e0d0
// SYMBOL: _ZN11InputCamera17getUserBufferInfoER16user_buffer_info
void InputCamera::getUserBufferInfo(user_buffer_info &info)
{
    qCritical() << "../source/videoStreamer/InputCamera.cpp" << __func__;
    info.fd = m_fd;
    info.clientInfo = m_clientInfo;
    info.mmapStarts = m_mmapStarts;
    info.mmap = &m_v4l2Buffer;
}

// ADDRESS: FIRMWAREEXE 0x0021e274
// SYMBOL: _ZN11InputCamera16stopCameraThreadEv
void InputCamera::stopCameraThread()
{
    m_runningMutex.lock();
    m_cameraRunning = false;
    m_runningMutex.unlock();
    qDebug() << "../source/videoStreamer/InputCamera.cpp" << __func__ << "camera thread stop flag set!";
}

// ADDRESS: FIRMWAREEXE 0x0021e46c
// SYMBOL: _ZN11InputCamera18transforImageErrorEb
void InputCamera::transforImageError(bool error)
{
    qDebug() << "../source/videoStreamer/InputCamera.cpp" << __func__ << "m_isTranforError:" << error;
    m_errorMutex.lock();
    m_transforImageError = error;
    m_errorMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x0021f274
// SYMBOL: _ZN11InputCamera19getCameraCaptureFpsEv
int InputCamera::getCameraCaptureFps()
{
    int ret = ioctl(m_fd, 0xc0cc5615, &m_streamParm);
    if (ret != -1) {
        ret = 0;
        std::cout << "fps:\t\t" << (m_streamParm.denominator / m_streamParm.numerator);
    } else {
        qCritical() << "../source/videoStreamer/InputCamera.cpp" << __func__ << "Unable to get fps.";
        ret = -1;
    }
    return ret;
}
