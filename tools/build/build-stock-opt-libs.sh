#!/usr/bin/env bash
# Reproducible Linaro GCC 4.9.4 cross-build script for stock AD5M / 5M Pro
# /opt/ runtime libraries (Track 2 of docs/board-notes/stock-p6-rootfs-manifest.md).
#
# Target libraries & stock OTA userspace binaries (exact stock versions & staging paths):
#   1. tslib         1.12       -> /opt/tslib-1.12/lib/libts.so.0
#   2. openssl       1.0.2d     -> /opt/openssl-1.0.2d/lib/{libssl.so.1.0.0,libcrypto.so.1.0.0}
#   3. curl          7.55.1     -> /opt/cloud/curl-7.55.1-https/lib/libcurl.so.4
#   4. boost         1.58.0     -> /opt/cloud/boost/lib/libboost_{random,system,date_time}.so.1.58.0
#   5. socketio      1.6.1      -> /opt/cloud/socketio/lib/libssioclient_arm.so.1
#   6. x264          API 148    -> /opt/x264/lib/libx264.so.148
#   7. ffmpeg        4.0.2      -> /opt/ffmpeg-4.0.2/lib/lib{avutil.so.56,avformat.so.58,avcodec.so.58,avdevice.so.58,avfilter.so.7,postproc.so.55,swresample.so.3,swscale.so.5}
#   8. qt            4.8.6 QWS  -> /opt/qt-4.8.6/lib/libQt{Core,Gui,Network}.so.4 (from third_party/qt, out-of-tree)
#   9. ntpclient     v2015_PRE  -> /opt/ntpclient
#  10. mjpg-streamer v2.0       -> /opt/mjpg-streamer/{mjpg_streamer,input_uvc.so,output_http.so,input_file.so,output_file.so}
#  11. nim-stubs     clean-room -> /opt/nim/lib/{libnim.so,libnim_chatroom.so}
#  12. zip           3.0        -> /bin/zip
#  13. iwlist        wt.29      -> /sbin/iwlist
#  14. hostapd       2.7        -> /opt/PROGRAM/software/5.2.0/network/hostapd
#  15. mencoder      1.2.1      -> /opt/mencoder (static)

set -euo pipefail

abs_path() {
    python3 -c 'import os,sys,re; p=os.path.normpath(sys.argv[1] if os.path.isabs(sys.argv[1]) else os.path.join(os.getcwd(), sys.argv[1])); print(re.sub(r"^/{2,}", "/", p))' "$1"
}

SCRIPT_PATH="$0"
if [[ "$SCRIPT_PATH" != */* ]]; then
    SCRIPT_PATH="$(command -v -- "$SCRIPT_PATH" || true)"
    [[ -n "$SCRIPT_PATH" ]] || { echo "ERROR: cannot locate script '$0' on PATH" >&2; exit 2; }
fi
SCRIPT_PATH="$(python3 -c 'import os,sys; print(os.path.realpath(sys.argv[1]))' "$SCRIPT_PATH")"
REPO_ROOT="$(abs_path "${SCRIPT_PATH%/*}/../..")"

# Default toolchain: Linaro GCC 4.9.4-2017.01 arm-linux-gnueabi (soft-float)
TOOLCHAIN_PREFIX="${TOOLCHAIN_PREFIX:-$REPO_ROOT/build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-}"
WORK_DIR="${WORK_DIR:-$REPO_ROOT/build/stock-opt-libs}"
STAGE_DIR=""
JOBS="${JOBS:-$(nproc 2>/dev/null || echo 2)}"
FIRMWARE_EXE_REF="${FIRMWARE_EXE_REF:-$REPO_ROOT/original/firmwareexe-rebrew/firmwareExe}"

# Exact stock ARMv7-A Cortex-A9 soft-float Thumb flags
STOCK_ARCH_FLAGS="-march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb"
STOCK_CFLAGS="-O2 ${STOCK_ARCH_FLAGS}"
STOCK_CXXFLAGS="-O2 ${STOCK_ARCH_FLAGS}"

# Upstream source pins
TSLIB_VER="1.12"
TSLIB_TARBALL="tslib-1.12.tar.xz"
TSLIB_URL="https://github.com/libts/tslib/releases/download/1.12/tslib-1.12.tar.xz"

OPENSSL_VER="1.0.2d"
OPENSSL_TARBALL="openssl-1.0.2d.tar.gz"
OPENSSL_URL="https://www.openssl.org/source/old/1.0.2/openssl-1.0.2d.tar.gz"

CURL_VER="7.55.1"
CURL_TARBALL="curl-7.55.1.tar.gz"
CURL_URL="https://curl.se/download/curl-7.55.1.tar.gz"

BOOST_VER="1.58.0"
BOOST_TARBALL="boost_1_58_0.tar.bz2"
BOOST_URL="https://archives.boost.io/release/1.58.0/source/boost_1_58_0.tar.bz2"

SOCKETIO_VER="1.6.1"
SOCKETIO_TARBALL="socket.io-client-cpp-1.6.1.tar.gz"
SOCKETIO_URL="https://github.com/socketio/socket.io-client-cpp/archive/refs/tags/1.6.1.tar.gz"
RAPIDJSON_COMMIT="a36110e11874bcf35af854940e0ce910c19a8b49"
RAPIDJSON_TARBALL="rapidjson-${RAPIDJSON_COMMIT:0:12}.tar.gz"
RAPIDJSON_URL="https://github.com/Tencent/rapidjson/archive/${RAPIDJSON_COMMIT}.tar.gz"
WEBSOCKETPP_COMMIT="ac5d7ea5af9734de965688b54a7860259887b537"
WEBSOCKETPP_TARBALL="websocketpp-${WEBSOCKETPP_COMMIT:0:12}.tar.gz"
WEBSOCKETPP_URL="https://github.com/zaphoyd/websocketpp/archive/${WEBSOCKETPP_COMMIT}.tar.gz"

X264_VER="snapshot-20170101-2245-stable"
X264_TARBALL="x264-snapshot-20170101-2245-stable.tar.bz2"
X264_URL="https://download.videolan.org/pub/videolan/x264/snapshots/x264-snapshot-20170101-2245-stable.tar.bz2"

FFMPEG_VER="4.0.2"
FFMPEG_TARBALL="ffmpeg-4.0.2.tar.xz"
FFMPEG_URL="https://ffmpeg.org/releases/ffmpeg-4.0.2.tar.xz"

NTPCLIENT_VER="2015_365"
NTPCLIENT_TARBALL="ntpclient_2015_365.tar.gz"
NTPCLIENT_URL="http://doolittle.icarus.com/ntpclient/ntpclient_2015_365.tar.gz"

MJPG_STREAMER_COMMIT="310b29f4a94c46652b20c4b7b6e5cf24e532af39"
MJPG_STREAMER_VER="2.0-${MJPG_STREAMER_COMMIT:0:8}"
MJPG_STREAMER_TARBALL="mjpg-streamer-${MJPG_STREAMER_COMMIT:0:12}.tar.gz"
MJPG_STREAMER_URL="https://github.com/jacksonliam/mjpg-streamer/archive/${MJPG_STREAMER_COMMIT}.tar.gz"

NIM_STUBS_VER="clean-room-abi"

ZIP_VER="3.0"
ZIP_TARBALL="zip30.tar.gz"
ZIP_URL="https://downloads.sourceforge.net/project/infozip/Zip%203.x%20%28latest%29/3.0/zip30.tar.gz"

WIRELESS_TOOLS_VER="29"
WIRELESS_TOOLS_TARBALL="wireless_tools.29.tar.gz"
WIRELESS_TOOLS_URL="https://hewlettpackard.github.io/wireless-tools/wireless_tools.29.tar.gz"

LIBNL_VER="3.2.25"
LIBNL_TARBALL="libnl-3.2.25.tar.gz"
LIBNL_URL="https://github.com/thom311/libnl/releases/download/libnl3_2_25/libnl-3.2.25.tar.gz"

HOSTAPD_VER="2.7"
HOSTAPD_TARBALL="hostapd-2.7.tar.gz"
HOSTAPD_URL="https://w1.fi/releases/hostapd-2.7.tar.gz"

MENCODER_VER="1.2.1"
MENCODER_TARBALL="MPlayer-1.2.1.tar.xz"
MENCODER_URL="https://mplayerhq.hu/MPlayer/releases/MPlayer-1.2.1.tar.xz"

QT_SRC_DIR="$REPO_ROOT/third_party/qt"
ZLIB_SRC_DIR="$REPO_ROOT/third_party/zlib"

ALL_LIBS=(tslib openssl curl boost socketio x264 ffmpeg qt ntpclient mjpg-streamer nim-stubs zip iwlist hostapd mencoder)

DO_ALL=0
DO_VERIFY=0
DO_LIST=0
DO_CLEAN=0
ONLY_LIST=""

usage() {
    cat >&2 <<EOF
usage: $0 [OPTIONS]

Cross-compile and verify stock AD5M / 5M Pro /opt/ runtime libraries and stock
OTA userspace binaries using Linaro GCC 4.9.4 (${STOCK_ARCH_FLAGS}).

Options:
  --all                       Build all ${#ALL_LIBS[@]} packages in dependency order
  --only LIB1,LIB2,...        Build specific packages (comma-separated)
                              Valid: ${ALL_LIBS[*]}
  --verify                    Verify ELF ABI (0x5000202), /lib/ld-linux.so.3,
                              exact DT_SONAME matching firmwareExe DT_NEEDED, and
                              full 29/29 firmwareExe DT_NEEDED library resolution
  --list                      List supported packages, versions, and target paths
  --clean                     Clean build directories for selected packages before building
  --work-dir DIR              Work/downloads/build directory (default: build/stock-opt-libs)
  --stage-dir DIR             Staging rootfs directory (default: <work-dir>/rootfs)
  --toolchain-prefix PREFIX   Cross-compiler prefix (default: Linaro GCC 4.9.4)
  -j, --jobs N                Parallel build jobs (default: ${JOBS})
  -h, --help                  Show this help message
EOF
}

list_libs() {
    cat <<EOF
Package        Version         Target Path(s)
-------------  --------------  -------------------------------------------------------------------------
tslib          1.12            /opt/tslib-1.12/lib/libts.so.0
openssl        1.0.2d          /opt/openssl-1.0.2d/lib/{libssl.so.1.0.0,libcrypto.so.1.0.0}, bin/openssl
curl           7.55.1          /opt/cloud/curl-7.55.1-https/lib/libcurl.so.4
boost          1.58.0          /opt/cloud/boost/lib/libboost_{random,system,date_time}.so.1.58.0
socketio       1.6.1           /opt/cloud/socketio/lib/libssioclient_arm.so.1
x264           API 148         /opt/x264/lib/libx264.so.148
ffmpeg         4.0.2           /opt/ffmpeg-4.0.2/lib/lib{avutil.so.56,avformat.so.58,avcodec.so.58,
                                 avdevice.so.58,avfilter.so.7,postproc.so.55,swresample.so.3,swscale.so.5}
qt             4.8.6 QWS       /opt/qt-4.8.6/lib/libQt{Core,Gui,Network}.so.4
ntpclient      v2015_PRE       /opt/ntpclient
mjpg-streamer  ${MJPG_STREAMER_VER}    /opt/mjpg-streamer/{mjpg_streamer,input_uvc.so,output_http.so,
                                 input_file.so,output_file.so}
nim-stubs      ${NIM_STUBS_VER}  /opt/nim/lib/{libnim.so,libnim_chatroom.so}
zip            ${ZIP_VER}             /bin/zip
iwlist         wt.${WIRELESS_TOOLS_VER}           /sbin/iwlist
hostapd        ${HOSTAPD_VER}             /opt/PROGRAM/software/5.2.0/network/hostapd
mencoder       ${MENCODER_VER}           /opt/mencoder (static)
EOF
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        --all) DO_ALL=1; shift ;;
        --only)
            [[ $# -ge 2 ]] || { echo "ERROR: --only requires an argument" >&2; exit 2; }
            ONLY_LIST="$2"; shift 2 ;;
        --only=*) ONLY_LIST="${1#*=}"; shift ;;
        --verify) DO_VERIFY=1; shift ;;
        --list) DO_LIST=1; shift ;;
        --clean) DO_CLEAN=1; shift ;;
        --work-dir)
            [[ $# -ge 2 ]] || { echo "ERROR: --work-dir requires an argument" >&2; exit 2; }
            WORK_DIR="$(abs_path "$2")"; shift 2 ;;
        --stage-dir)
            [[ $# -ge 2 ]] || { echo "ERROR: --stage-dir requires an argument" >&2; exit 2; }
            STAGE_DIR="$(abs_path "$2")"; shift 2 ;;
        --toolchain-prefix)
            [[ $# -ge 2 ]] || { echo "ERROR: --toolchain-prefix requires an argument" >&2; exit 2; }
            TOOLCHAIN_PREFIX="$2"; shift 2 ;;
        -j|--jobs)
            [[ $# -ge 2 ]] || { echo "ERROR: --jobs requires an argument" >&2; exit 2; }
            JOBS="$2"; shift 2 ;;
        -h|--help) usage; exit 0 ;;
        *) echo "ERROR: unknown option: $1" >&2; usage; exit 2 ;;
    esac
done

if [[ "$DO_LIST" -eq 1 ]]; then
    list_libs
    exit 0
fi

if [[ "$DO_ALL" -eq 0 && -z "$ONLY_LIST" && "$DO_VERIFY" -eq 0 ]]; then
    usage
    exit 2
fi

if [[ -z "$STAGE_DIR" ]]; then
    STAGE_DIR="$WORK_DIR/rootfs"
fi

DL_DIR="$WORK_DIR/downloads"
SRC_DIR="$WORK_DIR/src"
BLD_DIR="$WORK_DIR/build"
LOG_DIR="$WORK_DIR/logs"

SELECTED_LIBS=()
if [[ "$DO_ALL" -eq 1 ]]; then
    SELECTED_LIBS=("${ALL_LIBS[@]}")
elif [[ -n "$ONLY_LIST" ]]; then
    IFS=',' read -r -a raw_libs <<< "$ONLY_LIST"
    for item in "${raw_libs[@]}"; do
        item="${item// /}"
        [[ -n "$item" ]] || continue
        valid=0
        for known in "${ALL_LIBS[@]}"; do
            if [[ "$item" == "$known" ]]; then
                valid=1
                break
            fi
        done
        if [[ "$valid" -eq 0 ]]; then
            echo "ERROR: unknown library '$item' (valid: ${ALL_LIBS[*]})" >&2
            exit 2
        fi
        SELECTED_LIBS+=("$item")
    done
fi

DO_BUILD=0
if [[ "$DO_ALL" -eq 1 || -n "$ONLY_LIST" ]]; then
    DO_BUILD=1
fi

log() {
    echo "[$(date -u +%H:%M:%S)] $*"
}

check_toolchain() {
    local cc="${TOOLCHAIN_PREFIX}gcc"
    local cxx="${TOOLCHAIN_PREFIX}g++"
    if [[ ! -x "$cc" || ! -x "$cxx" ]]; then
        echo "ERROR: Linaro GCC 4.9.4 cross-compiler not found at: ${TOOLCHAIN_PREFIX}gcc" >&2
        exit 1
    fi
    local ver
    ver="$("$cc" --version | head -n 1)"
    log "Toolchain: $ver"
    if [[ "$ver" != *"4.9.4"* ]]; then
        log "WARNING: expected Linaro GCC 4.9.4, got: $ver"
    fi
}

download_file() {
    local url="$1"
    local dest="$DL_DIR/$2"
    mkdir -p "$DL_DIR"
    if [[ -f "$dest" && -s "$dest" ]]; then
        log "Using cached tarball: $dest"
        return 0
    fi
    log "Downloading $url -> $dest"
    local tmp="${dest}.part"
    rm -f "$tmp"
    curl -fSL --retry 3 --retry-delay 2 -o "$tmp" "$url"
    mv "$tmp" "$dest"
}

extract_tarball() {
    local tarball="$DL_DIR/$1"
    local target_dir="$2"
    if [[ "$DO_CLEAN" -eq 1 ]]; then
        rm -rf "$target_dir"
    fi
    if [[ -d "$target_dir" ]]; then
        rm -rf "$target_dir"
    fi
    mkdir -p "$target_dir"
    case "$tarball" in
        *.tar.xz)  tar -xJf "$tarball" -C "$target_dir" --strip-components=1 ;;
        *.tar.bz2) tar -xjf "$tarball" -C "$target_dir" --strip-components=1 ;;
        *.tar.gz|*.tgz) tar -xzf "$tarball" -C "$target_dir" --strip-components=1 ;;
        *) echo "ERROR: unsupported archive format: $tarball" >&2; return 1 ;;
    esac
}

# =============================================================================
# 1. tslib 1.12 -> /opt/tslib-1.12/lib/libts.so.0
# =============================================================================
build_tslib() {
    log "=== Building tslib ${TSLIB_VER} ==="
    download_file "$TSLIB_URL" "$TSLIB_TARBALL"
    local bdir="$BLD_DIR/tslib-${TSLIB_VER}"
    extract_tarball "$TSLIB_TARBALL" "$bdir"
    (
        cd "$bdir"
        CC="${TOOLCHAIN_PREFIX}gcc" \
        CXX="${TOOLCHAIN_PREFIX}g++" \
        AR="${TOOLCHAIN_PREFIX}ar" \
        RANLIB="${TOOLCHAIN_PREFIX}ranlib" \
        STRIP="${TOOLCHAIN_PREFIX}strip" \
        CFLAGS="$STOCK_CFLAGS" \
        ac_cv_func_malloc_0_nonnull=yes \
        ac_cv_func_realloc_0_nonnull=yes \
        ./configure \
            --host=arm-linux-gnueabi \
            --prefix=/opt/tslib-1.12 \
            --enable-shared \
            --disable-static
        make -j"$JOBS"
        make DESTDIR="$STAGE_DIR" install
    )
    log "Installed tslib ${TSLIB_VER} -> $STAGE_DIR/opt/tslib-1.12"
}

# =============================================================================
# 2. OpenSSL 1.0.2d -> /opt/openssl-1.0.2d/lib/{libssl.so.1.0.0,libcrypto.so.1.0.0}
# =============================================================================
build_openssl() {
    log "=== Building OpenSSL ${OPENSSL_VER} ==="
    download_file "$OPENSSL_URL" "$OPENSSL_TARBALL"
    local bdir="$BLD_DIR/openssl-${OPENSSL_VER}"
    extract_tarball "$OPENSSL_TARBALL" "$bdir"
    (
        cd "$bdir"
        # OpenSSL 1.0.2d uses CC + CROSS_COMPILE or explicit CC; set CROSS_COMPILE=""
        # and pass full CC/AR/RANLIB with stock ARMv7 soft-float flags.
        # no-asm avoids ARM/Thumb-2 inline assembly mismatch under -mthumb.
        CC="${TOOLCHAIN_PREFIX}gcc" \
        AR="${TOOLCHAIN_PREFIX}ar r" \
        RANLIB="${TOOLCHAIN_PREFIX}ranlib" \
        NM="${TOOLCHAIN_PREFIX}nm" \
        perl ./Configure linux-armv4 \
            shared \
            no-asm \
            --prefix=/opt/openssl-1.0.2d \
            --openssldir=/opt/openssl-1.0.2d/ssl \
            $STOCK_CFLAGS
        # OpenSSL 1.0.2d Makefile is not parallel-safe
        make -j1 \
            CC="${TOOLCHAIN_PREFIX}gcc" \
            AR="${TOOLCHAIN_PREFIX}ar r" \
            RANLIB="${TOOLCHAIN_PREFIX}ranlib"
        make -j1 INSTALL_PREFIX="$STAGE_DIR" install_sw
    )
    log "Installed OpenSSL ${OPENSSL_VER} -> $STAGE_DIR/opt/openssl-1.0.2d"
}

# =============================================================================
# 3. cURL 7.55.1 -> /opt/cloud/curl-7.55.1-https/lib/libcurl.so.4
# =============================================================================
build_curl() {
    log "=== Building cURL ${CURL_VER} ==="
    local ssl_dir="$STAGE_DIR/opt/openssl-1.0.2d"
    if [[ ! -f "$ssl_dir/lib/libssl.so.1.0.0" ]]; then
        log "OpenSSL 1.0.2d not staged yet; building openssl first..."
        build_openssl
    fi
    download_file "$CURL_URL" "$CURL_TARBALL"
    local sdir="$SRC_DIR/curl-${CURL_VER}"
    local bdir="$BLD_DIR/curl-${CURL_VER}"
    extract_tarball "$CURL_TARBALL" "$sdir"
    rm -rf "$bdir" && mkdir -p "$bdir"
    (
        cd "$bdir"
        CC="${TOOLCHAIN_PREFIX}gcc" \
        AR="${TOOLCHAIN_PREFIX}ar" \
        RANLIB="${TOOLCHAIN_PREFIX}ranlib" \
        STRIP="${TOOLCHAIN_PREFIX}strip" \
        CFLAGS="$STOCK_CFLAGS" \
        CPPFLAGS="-I${ssl_dir}/include" \
        LDFLAGS="-L${ssl_dir}/lib -Wl,-rpath-link,${ssl_dir}/lib" \
        LIBS="-ldl" \
        PKG_CONFIG_LIBDIR="${ssl_dir}/lib/pkgconfig" \
        "$sdir/configure" \
            --host=arm-linux-gnueabi \
            --prefix=/opt/cloud/curl-7.55.1-https \
            --with-ssl="$ssl_dir" \
            --enable-shared \
            --disable-static \
            --disable-manual \
            --disable-ldap \
            --disable-ldaps \
            --without-zlib \
            --without-librtmp \
            --without-libidn2 \
            --without-nghttp2
        make -j"$JOBS"
        make DESTDIR="$STAGE_DIR" install
    )
    log "Installed cURL ${CURL_VER} -> $STAGE_DIR/opt/cloud/curl-7.55.1-https"
}

# =============================================================================
# 4. Boost 1.58.0 -> /opt/cloud/boost/lib/libboost_{random,system,date_time}.so.1.58.0
# =============================================================================
build_boost() {
    log "=== Building Boost ${BOOST_VER} (random, system, date_time) ==="
    download_file "$BOOST_URL" "$BOOST_TARBALL"
    local bdir="$BLD_DIR/boost_${BOOST_VER//./_}"
    extract_tarball "$BOOST_TARBALL" "$bdir"
    (
        cd "$bdir"
        ./bootstrap.sh --with-libraries=random,system,date_time
        cat > user-config.jam <<EOF
using gcc : arm : ${TOOLCHAIN_PREFIX}g++ : <compileflags>"${STOCK_CXXFLAGS}" <linkflags>"${STOCK_ARCH_FLAGS}" ;
EOF
        ./b2 -j"$JOBS" \
            --user-config="$bdir/user-config.jam" \
            toolset=gcc-arm \
            target-os=linux \
            architecture=arm \
            address-model=32 \
            variant=release \
            link=shared \
            threading=multi \
            runtime-link=shared \
            --with-random \
            --with-system \
            --with-date_time \
            --prefix="$STAGE_DIR/opt/cloud/boost" \
            install
    )
    log "Installed Boost ${BOOST_VER} -> $STAGE_DIR/opt/cloud/boost"
}

# =============================================================================
# 5. socket.io-client-cpp 1.6.1 -> /opt/cloud/socketio/lib/libssioclient_arm.so.1
# =============================================================================
build_socketio() {
    log "=== Building socket.io-client-cpp ${SOCKETIO_VER} (libssioclient_arm.so.1) ==="
    local boost_dir="$STAGE_DIR/opt/cloud/boost"
    local ssl_dir="$STAGE_DIR/opt/openssl-1.0.2d"
    if [[ ! -f "$boost_dir/lib/libboost_system.so.1.58.0" || ! -f "$boost_dir/lib/libboost_random.so.1.58.0" || ! -f "$boost_dir/lib/libboost_date_time.so.1.58.0" ]]; then
        log "Boost 1.58.0 not staged yet; building boost first..."
        build_boost
    fi
    if [[ ! -f "$ssl_dir/lib/libssl.so.1.0.0" || ! -f "$ssl_dir/lib/libcrypto.so.1.0.0" ]]; then
        log "OpenSSL 1.0.2d not staged yet; building openssl first..."
        build_openssl
    fi

    download_file "$SOCKETIO_URL" "$SOCKETIO_TARBALL"
    download_file "$RAPIDJSON_URL" "$RAPIDJSON_TARBALL"
    download_file "$WEBSOCKETPP_URL" "$WEBSOCKETPP_TARBALL"

    local sdir="$SRC_DIR/socketio-${SOCKETIO_VER}"
    local bdir="$BLD_DIR/socketio-${SOCKETIO_VER}"
    extract_tarball "$SOCKETIO_TARBALL" "$sdir"
    extract_tarball "$RAPIDJSON_TARBALL" "$sdir/lib/rapidjson"
    extract_tarball "$WEBSOCKETPP_TARBALL" "$sdir/lib/websocketpp"

    rm -rf "$bdir" && mkdir -p "$bdir"
    cp -r "$sdir/src" "$bdir/src"

    # FlashForge stock firmwareExe ABI parity:
    # Stock libssioclient_arm.so.1 renames `namespace sio` -> `namespace ssio` and
    # `socket::emit` -> `socket::io_emit` (to avoid Qt4 `#define emit` collisions).
    python3 - "$bdir/src" <<'PY'
import os, re, sys
root = sys.argv[1]
for dirpath, _, filenames in os.walk(root):
    for fn in filenames:
        if not fn.endswith(('.h', '.cpp')):
            continue
        p = os.path.join(dirpath, fn)
        with open(p, 'r') as f:
            s = f.read()
        s = re.sub(r'\bnamespace\s+sio\b', 'namespace ssio', s)
        s = re.sub(r'\bsio::', 'ssio::', s)
        if fn in ('sio_socket.h', 'sio_socket.cpp'):
            s = re.sub(r'\bemit\b', 'io_emit', s)
        with open(p, 'w') as f:
            f.write(s)
PY

    (
        cd "$bdir"
        local cxx="${TOOLCHAIN_PREFIX}g++"
        local common_flags=(
            $STOCK_CXXFLAGS
            -std=c++11
            -fPIC
            -DSIO_TLS
            -DBOOST_DATE_TIME_NO_LIB
            -DBOOST_REGEX_NO_LIB
            -I"$bdir/src"
            -I"$sdir/lib/websocketpp"
            -I"$sdir/lib/rapidjson/include"
            -I"${boost_dir}/include"
            -I"${ssl_dir}/include"
        )
        "$cxx" "${common_flags[@]}" -c "$bdir/src/sio_client.cpp" -o "$bdir/sio_client.o"
        "$cxx" "${common_flags[@]}" -c "$bdir/src/sio_socket.cpp" -o "$bdir/sio_socket.o"
        "$cxx" "${common_flags[@]}" -c "$bdir/src/internal/sio_client_impl.cpp" -o "$bdir/sio_client_impl.o"
        "$cxx" "${common_flags[@]}" -c "$bdir/src/internal/sio_packet.cpp" -o "$bdir/sio_packet.o"
        "$cxx" $STOCK_ARCH_FLAGS -shared \
            -Wl,-soname,libssioclient_arm.so.1 \
            "$bdir/sio_client.o" \
            "$bdir/sio_socket.o" \
            "$bdir/sio_client_impl.o" \
            "$bdir/sio_packet.o" \
            -L"${boost_dir}/lib" \
            -L"${ssl_dir}/lib" \
            -Wl,-rpath-link,"${boost_dir}/lib" \
            -Wl,-rpath-link,"${ssl_dir}/lib" \
            -lboost_system -lboost_date_time -lboost_random \
            -lssl -lcrypto -lpthread \
            -o "$bdir/libssioclient_arm.so.1"

        mkdir -p "$STAGE_DIR/opt/cloud/socketio/lib" "$STAGE_DIR/opt/cloud/socketio/include"
        install -m 0755 "$bdir/libssioclient_arm.so.1" "$STAGE_DIR/opt/cloud/socketio/lib/libssioclient_arm.so.1"
        ln -sf libssioclient_arm.so.1 "$STAGE_DIR/opt/cloud/socketio/lib/libssioclient_arm.so"
        install -m 0644 "$bdir/src/sio_client.h" "$bdir/src/sio_message.h" "$bdir/src/sio_socket.h" \
            "$STAGE_DIR/opt/cloud/socketio/include/"
    )
    log "Installed socket.io-client-cpp ${SOCKETIO_VER} -> $STAGE_DIR/opt/cloud/socketio/lib/libssioclient_arm.so.1"
}

# =============================================================================
# 6. x264 (API 148) -> /opt/x264/lib/libx264.so.148
# =============================================================================
build_x264() {
    log "=== Building x264 (${X264_VER}, API 148) ==="
    download_file "$X264_URL" "$X264_TARBALL"
    local bdir="$BLD_DIR/x264-${X264_VER}"
    extract_tarball "$X264_TARBALL" "$bdir"
    (
        cd "$bdir"
        # --disable-asm ensures clean ARMv7 soft-float Thumb compilation without NEON/ARM-mode asm conflicts
        ./configure \
            --host=arm-linux-gnueabi \
            --cross-prefix="$TOOLCHAIN_PREFIX" \
            --prefix=/opt/x264 \
            --enable-shared \
            --enable-pic \
            --disable-cli \
            --disable-asm \
            --extra-cflags="$STOCK_CFLAGS" \
            --extra-ldflags="$STOCK_ARCH_FLAGS"
        make -j"$JOBS"
        make DESTDIR="$STAGE_DIR" install
    )
    log "Installed x264 (API 148) -> $STAGE_DIR/opt/x264"
}

# =============================================================================
# 6. FFmpeg 4.0.2 -> /opt/ffmpeg-4.0.2/lib/lib{avutil,avformat,avcodec,avdevice,avfilter,postproc,swresample,swscale}
# =============================================================================
build_ffmpeg() {
    log "=== Building FFmpeg ${FFMPEG_VER} ==="
    local x264_dir="$STAGE_DIR/opt/x264"
    if [[ ! -f "$x264_dir/lib/libx264.so.148" ]]; then
        log "x264 (API 148) not staged yet; building x264 first..."
        build_x264
    fi
    download_file "$FFMPEG_URL" "$FFMPEG_TARBALL"
    local sdir="$SRC_DIR/ffmpeg-${FFMPEG_VER}"
    local bdir="$BLD_DIR/ffmpeg-${FFMPEG_VER}"
    extract_tarball "$FFMPEG_TARBALL" "$sdir"
    rm -rf "$bdir" && mkdir -p "$bdir"
    (
        cd "$bdir"
        PKG_CONFIG_LIBDIR="${x264_dir}/lib/pkgconfig" \
        "$sdir/configure" \
            --enable-cross-compile \
            --cross-prefix="$TOOLCHAIN_PREFIX" \
            --arch=arm \
            --cpu=cortex-a9 \
            --target-os=linux \
            --prefix=/opt/ffmpeg-4.0.2 \
            --enable-shared \
            --disable-static \
            --enable-gpl \
            --enable-libx264 \
            --enable-avutil \
            --enable-avformat \
            --enable-avcodec \
            --enable-avdevice \
            --enable-avfilter \
            --enable-postproc \
            --enable-swresample \
            --enable-swscale \
            --enable-thumb \
            --disable-neon \
            --disable-vfp \
            --disable-doc \
            --disable-programs \
            --disable-debug \
            --extra-cflags="${STOCK_CFLAGS} -I${x264_dir}/include" \
            --extra-ldflags="${STOCK_ARCH_FLAGS} -L${x264_dir}/lib -Wl,-rpath-link,${x264_dir}/lib"
        make -j"$JOBS"
        make DESTDIR="$STAGE_DIR" install
    )
    log "Installed FFmpeg ${FFMPEG_VER} -> $STAGE_DIR/opt/ffmpeg-4.0.2"
}

# =============================================================================
# 7. Qt 4.8.6 QWS (from third_party/qt, out-of-tree) -> /opt/qt-4.8.6/lib/libQt{Core,Gui,Network}.so.4
# =============================================================================
build_qt() {
    log "=== Building Qt 4.8.6 QWS (out-of-tree from third_party/qt) ==="
    if [[ ! -x "$QT_SRC_DIR/configure" ]]; then
        echo "ERROR: Qt 4.8.6 source not found at $QT_SRC_DIR (run git submodule update --init third_party/qt)" >&2
        exit 1
    fi

    local bdir="$BLD_DIR/qt-4.8.6"
    local wdir="$WORK_DIR/qt-wrappers/bin"
    if [[ "$DO_CLEAN" -eq 1 ]]; then
        rm -rf "$bdir"
    fi
    rm -rf "$wdir"
    mkdir -p "$bdir" "$wdir"

    # Create target toolchain wrappers matching Qt's qws/linux-arm-gnueabi-g++ mkspec
    # (which invokes arm-none-linux-gnueabi-*) without modifying third_party/qt.
    cat > "$wdir/arm-none-linux-gnueabi-gcc" <<EOF
#!/usr/bin/env bash
exec "${TOOLCHAIN_PREFIX}gcc" ${STOCK_ARCH_FLAGS} "\$@"
EOF
    cat > "$wdir/arm-none-linux-gnueabi-g++" <<EOF
#!/usr/bin/env bash
exec "${TOOLCHAIN_PREFIX}g++" ${STOCK_ARCH_FLAGS} "\$@"
EOF
    chmod +x "$wdir/arm-none-linux-gnueabi-gcc" "$wdir/arm-none-linux-gnueabi-g++"
    for tool in ar objcopy strip ranlib ld nm; do
        ln -sf "${TOOLCHAIN_PREFIX}${tool}" "$wdir/arm-none-linux-gnueabi-${tool}"
    done

    # Host g++/gcc wrappers: Qt 4.8.6 host tools (qmake/moc/rcc/uic) require C++98 on modern GCC 13+
    local host_gcc host_gxx
    host_gcc="$(command -v gcc)"
    host_gxx="$(command -v g++)"
    cat > "$wdir/g++" <<EOF
#!/usr/bin/env bash
exec "${host_gxx}" -std=gnu++98 -Wno-narrowing -Wno-deprecated-declarations "\$@"
EOF
    cat > "$wdir/gcc" <<EOF
#!/usr/bin/env bash
exec "${host_gcc}" -Wno-deprecated-declarations "\$@"
EOF
    chmod +x "$wdir/g++" "$wdir/gcc"

    local tslib_opts=()
    local tslib_dir="$STAGE_DIR/opt/tslib-1.12"
    if [[ -f "$tslib_dir/lib/libts.so.0" ]]; then
        tslib_opts=(-qt-mouse-tslib "-I${tslib_dir}/include" "-L${tslib_dir}/lib")
        log "Qt 4.8.6: enabling tslib support from $tslib_dir"
    else
        log "Qt 4.8.6: tslib not staged; building without tslib mouse plugin (build tslib first for -qt-mouse-tslib)"
    fi

    (
        export PATH="$wdir:$PATH"
        cd "$bdir"
        if [[ ! -f "$bdir/Makefile" ]]; then
            "$QT_SRC_DIR/configure" \
                -prefix /opt/qt-4.8.6 \
                -opensource \
                -confirm-license \
                -release \
                -shared \
                -embedded arm \
                -little-endian \
                -xplatform qws/linux-arm-gnueabi-g++ \
                -depths 16,24,32 \
                -qt-zlib \
                -qt-libpng \
                -qt-libjpeg \
                -qt-freetype \
                -qt-gfx-linuxfb \
                -qt-kbd-linuxinput \
                -qt-mouse-linuxinput \
                "${tslib_opts[@]}" \
                -no-webkit \
                -no-script \
                -no-scripttools \
                -no-declarative \
                -no-qt3support \
                -no-phonon \
                -no-multimedia \
                -no-audio-backend \
                -no-svg \
                -no-xmlpatterns \
                -no-opengl \
                -no-dbus \
                -no-sql-sqlite \
                -no-nis \
                -no-cups \
                -no-pch \
                -no-glib \
                -no-gtkstyle \
                -no-openssl \
                -nomake examples \
                -nomake demos \
                -nomake docs \
                -nomake tools \
                -nomake translations
        fi

        # Out-of-tree fix for host GCC 9+ (does not touch third_party/qt or target GCC 4.9.4):
        # Qt 4.8.6's Q_FOREACH uses `break` inside a GNU statement-expression in the inner for-loop's
        # increment clause; on GCC 9+, `continue` inside foreach exits after the first element (breaking uic).
        if [[ -f "$bdir/include/QtCore/qglobal.h" ]] && ! grep -q "QT4_GCC9_FOREACH_FIX" "$bdir/include/QtCore/qglobal.h"; then
            cat >> "$bdir/include/QtCore/qglobal.h" <<'QGLOBAL_EOF'

/* QT4_GCC9_FOREACH_FIX: host GCC >= 9 safe Q_FOREACH (target GCC 4.9.4 unaffected) */
#if defined(__GNUC__) && (__GNUC__ >= 9) && defined(Q_FOREACH)
#undef Q_FOREACH
#define Q_FOREACH(variable, container) \
for (QForeachContainer<__typeof__(container)> _container_(container); \
     !_container_.brk && _container_.i != _container_.e; \
     __extension__ ({ ++_container_.brk; ++_container_.i; })) \
    for (variable = *_container_.i; !_container_.brk; --_container_.brk)
#endif
QGLOBAL_EOF
        fi

        make -j"$JOBS" sub-tools-bootstrap
        make -j"$JOBS" sub-moc sub-rcc sub-uic
        make -j"$JOBS" sub-corelib
        make -j"$JOBS" sub-network
        make -j"$JOBS" sub-gui
        make INSTALL_ROOT="$STAGE_DIR" \
            sub-corelib-install_subtargets \
            sub-network-install_subtargets \
            sub-gui-install_subtargets
    )
    log "Installed Qt 4.8.6 QWS (Core, Gui, Network) -> $STAGE_DIR/opt/qt-4.8.6"
}

# =============================================================================
# 8. ntpclient v2015_PRE -> /opt/ntpclient
# =============================================================================
build_ntpclient() {
    log "=== Building ntpclient (${NTPCLIENT_VER} / v2015_PRE) ==="
    download_file "$NTPCLIENT_URL" "$NTPCLIENT_TARBALL"
    local bdir="$BLD_DIR/ntpclient-${NTPCLIENT_VER}"
    extract_tarball "$NTPCLIENT_TARBALL" "$bdir"
    (
        cd "$bdir"
        make clean >/dev/null 2>&1 || true
        make -j"$JOBS" \
            CC="${TOOLCHAIN_PREFIX}gcc" \
            CFLAGS="${STOCK_CFLAGS} -std=c89 -W -Wall -D_POSIX_C_SOURCE=199309 -D_BSD_SOURCE -DPRECISION_SIOCGSTAMP -DENABLE_DEBUG -DENABLE_REPLAY" \
            LDFLAGS="$STOCK_ARCH_FLAGS" \
            ntpclient
        mkdir -p "$STAGE_DIR/opt"
        install -m 0755 ntpclient "$STAGE_DIR/opt/ntpclient"
    )
    log "Installed ntpclient -> $STAGE_DIR/opt/ntpclient"
}

# =============================================================================
# 10. mjpg-streamer (jacksonliam/mjpg-streamer) -> /opt/mjpg-streamer/
# =============================================================================
build_mjpg_streamer() {
    log "=== Building mjpg-streamer (${MJPG_STREAMER_VER}) ==="
    download_file "$MJPG_STREAMER_URL" "$MJPG_STREAMER_TARBALL"
    local sdir="$SRC_DIR/mjpg-streamer-${MJPG_STREAMER_VER}"
    local bdir="$BLD_DIR/mjpg-streamer-${MJPG_STREAMER_VER}"
    extract_tarball "$MJPG_STREAMER_TARBALL" "$sdir"
    rm -rf "$bdir" && mkdir -p "$bdir"

    local exp="$sdir/mjpg-streamer-experimental"
    local cc="${TOOLCHAIN_PREFIX}gcc"
    (
        cd "$bdir"
        # Core mjpg_streamer binary (RUNPATH -> /opt/mjpg-streamer for dlopen plugins)
        "$cc" $STOCK_CFLAGS -Wall -DLINUX -D_GNU_SOURCE \
            -DGIT_HASH="\"${MJPG_STREAMER_COMMIT}\"" \
            -I"$exp" \
            "$exp/mjpg_streamer.c" \
            "$exp/utils.c" \
            -Wl,--enable-new-dtags -Wl,-rpath,/opt/mjpg-streamer \
            -lpthread -ldl \
            -o "$bdir/mjpg_streamer"

        # input_uvc.so: native UVC MJPEG passthrough (-DNO_LIBJPEG omits jpeg_utils.c,
        # avoiding external libjpeg runtime dependency on stock AD5M rootfs)
        "$cc" $STOCK_CFLAGS -Wall -fPIC -shared -DLINUX -D_GNU_SOURCE -DNO_LIBJPEG \
            -I"$exp" \
            -Wl,-soname,input_uvc.so \
            "$exp/plugins/input_uvc/dynctrl.c" \
            "$exp/plugins/input_uvc/input_uvc.c" \
            "$exp/plugins/input_uvc/v4l2uvc.c" \
            -o "$bdir/input_uvc.so"

        # output_http.so: HTTP MJPEG / snapshot streamer
        "$cc" $STOCK_CFLAGS -Wall -fPIC -shared -DLINUX -D_GNU_SOURCE \
            -I"$exp" \
            -Wl,-soname,output_http.so \
            "$exp/plugins/output_http/httpd.c" \
            "$exp/plugins/output_http/output_http.c" \
            -o "$bdir/output_http.so"

        # input_file.so: standard file-input plugin
        "$cc" $STOCK_CFLAGS -Wall -fPIC -shared -DLINUX -D_GNU_SOURCE \
            -I"$exp" \
            -Wl,-soname,input_file.so \
            "$exp/plugins/input_file/input_file.c" \
            -o "$bdir/input_file.so"

        # output_file.so: file-output snapshot plugin (used by stock firmwareExe)
        "$cc" $STOCK_CFLAGS -Wall -fPIC -shared -DLINUX -D_GNU_SOURCE \
            -I"$exp" \
            -Wl,-soname,output_file.so \
            "$exp/plugins/output_file/output_file.c" \
            -o "$bdir/output_file.so"

        local dst="$STAGE_DIR/opt/mjpg-streamer"
        mkdir -p "$dst/bin" "$dst/www"
        install -m 0755 "$bdir/mjpg_streamer" "$dst/mjpg_streamer"
        ln -sf ../mjpg_streamer "$dst/bin/mjpg_streamer"
        install -m 0755 "$bdir/input_uvc.so" "$dst/input_uvc.so"
        install -m 0755 "$bdir/output_http.so" "$dst/output_http.so"
        install -m 0755 "$bdir/input_file.so" "$dst/input_file.so"
        install -m 0755 "$bdir/output_file.so" "$dst/output_file.so"
        cp -a "$exp/www/." "$dst/www/"
    )
    log "Installed mjpg-streamer (${MJPG_STREAMER_VER}) -> $STAGE_DIR/opt/mjpg-streamer"
}

# =============================================================================
# 11. nim-stubs (clean-room ABI stubs) -> /opt/nim/lib/{libnim.so,libnim_chatroom.so}
# =============================================================================
build_nim_stubs() {
    log "=== Building nim-stubs (${NIM_STUBS_VER}) ==="
    local bdir="$BLD_DIR/nim-stubs"
    rm -rf "$bdir" && mkdir -p "$bdir"

    cat > "$bdir/libnim_stub.c" <<'EOF'
/* Clean-room no-op ABI stubs for NetEase Yunxin NIM SDK (libnim.so).
 * Exports all 15 nim_* symbols imported (UND) by stock AD5M firmwareExe so it
 * links and starts cleanly without closed-source NetEase binaries.
 */
#include <stdbool.h>
#include <stddef.h>

bool nim_client_init(const char *app_data_dir, const char *app_install_dir, const char *json_extension) {
    (void)app_data_dir; (void)app_install_dir; (void)json_extension;
    return false;
}

void nim_client_cleanup(const char *json_extension) {
    (void)json_extension;
}

void nim_client_login(const char *app_key, const char *account, const char *token,
                      const char *json_extension, void (*cb)(const char *, const void *),
                      const void *user_data) {
    (void)app_key; (void)account; (void)token; (void)json_extension; (void)cb; (void)user_data;
}

void nim_client_logout(int logout_type, const char *json_extension,
                       void (*cb)(const char *, const void *), const void *user_data) {
    (void)logout_type; (void)json_extension; (void)cb; (void)user_data;
}

void nim_client_reg_auto_relogin_cb(const char *json_extension,
                                    void (*cb)(const char *, const void *), const void *user_data) {
    (void)json_extension; (void)cb; (void)user_data;
}

void nim_client_reg_disconnect_cb(const char *json_extension,
                                  void (*cb)(const char *, const void *), const void *user_data) {
    (void)json_extension; (void)cb; (void)user_data;
}

void nim_client_reg_kickout_cb(const char *json_extension,
                               void (*cb)(const char *, const void *), const void *user_data) {
    (void)json_extension; (void)cb; (void)user_data;
}

void nim_client_reg_multispot_login_notify_cb(const char *json_extension,
                                              void (*cb)(const char *, const void *),
                                              const void *user_data) {
    (void)json_extension; (void)cb; (void)user_data;
}

void nim_data_sync_reg_complete_cb(void (*cb)(int, int, const char *, const void *),
                                   const void *user_data) {
    (void)cb; (void)user_data;
}

void nim_subscribe_event(int event_type, long long ttl, int sync_event,
                         const char *accid_list_json, const char *json_extension,
                         void (*cb)(int, int, const char *, const char *, const void *),
                         const void *user_data) {
    (void)event_type; (void)ttl; (void)sync_event; (void)accid_list_json;
    (void)json_extension; (void)cb; (void)user_data;
}

void nim_subscribe_event_reg_batch_push_event_cb(const char *json_extension,
                                                 void (*cb)(int, const char *, const char *, const void *),
                                                 const void *user_data) {
    (void)json_extension; (void)cb; (void)user_data;
}

void nim_subscribe_event_reg_push_event_cb(const char *json_extension,
                                           void (*cb)(int, const char *, const char *, const void *),
                                           const void *user_data) {
    (void)json_extension; (void)cb; (void)user_data;
}

void nim_talk_reg_ack_cb(const char *json_extension,
                         void (*cb)(const char *, const void *), const void *user_data) {
    (void)json_extension; (void)cb; (void)user_data;
}

void nim_talk_reg_receive_cb(const char *json_extension,
                             void (*cb)(const char *, const char *, const void *),
                             const void *user_data) {
    (void)json_extension; (void)cb; (void)user_data;
}

void nim_talk_send_msg(const char *json_msg, const char *json_extension,
                       void (*cb)(long long, long long, const char *, const void *),
                       const void *user_data) {
    (void)json_msg; (void)json_extension; (void)cb; (void)user_data;
}
EOF

    cat > "$bdir/libnim_chatroom_stub.c" <<'EOF'
/* Clean-room no-op ABI stub for NetEase Yunxin NIM Chatroom SDK (libnim_chatroom.so).
 * Stock AD5M firmwareExe carries DT_NEEDED: libnim_chatroom.so with 0 UND chatroom
 * symbols; provide safe baseline entry points and exact DT_SONAME.
 */
#include <stdbool.h>
#include <stddef.h>

bool nim_chatroom_init(const char *json_extension) {
    (void)json_extension;
    return false;
}

void nim_chatroom_cleanup(const char *json_extension) {
    (void)json_extension;
}
EOF

    local cc="${TOOLCHAIN_PREFIX}gcc"
    (
        cd "$bdir"
        "$cc" $STOCK_CFLAGS -Wall -Wextra -fPIC -shared \
            -Wl,-soname,libnim.so \
            "$bdir/libnim_stub.c" \
            -o "$bdir/libnim.so"
        "$cc" $STOCK_CFLAGS -Wall -Wextra -fPIC -shared \
            -Wl,-soname,libnim_chatroom.so \
            "$bdir/libnim_chatroom_stub.c" \
            -o "$bdir/libnim_chatroom.so"

        mkdir -p "$STAGE_DIR/opt/nim/lib"
        install -m 0755 "$bdir/libnim.so" "$STAGE_DIR/opt/nim/lib/libnim.so"
        install -m 0755 "$bdir/libnim_chatroom.so" "$STAGE_DIR/opt/nim/lib/libnim_chatroom.so"
    )
    log "Installed nim-stubs -> $STAGE_DIR/opt/nim/lib/{libnim.so,libnim_chatroom.so}"
}

# =============================================================================
# 12. Info-ZIP Zip 3.0 -> /bin/zip
# =============================================================================
build_zip() {
    log "=== Building Info-ZIP Zip ${ZIP_VER} ==="
    download_file "$ZIP_URL" "$ZIP_TARBALL"
    local bdir="$BLD_DIR/zip-${ZIP_VER}"
    extract_tarball "$ZIP_TARBALL" "$bdir"
    (
        cd "$bdir"
        # Cross-compile Info-ZIP 3.0 directly without running host-executed unix/configure tests
        make -j"$JOBS" -f unix/Makefile \
            CC="${TOOLCHAIN_PREFIX}gcc" \
            CPP="${TOOLCHAIN_PREFIX}gcc -E" \
            AS="${TOOLCHAIN_PREFIX}gcc -c" \
            CFLAGS_NOOPT="-I. -DUNIX ${STOCK_CFLAGS}" \
            CFLAGS="-I. -DUNIX ${STOCK_CFLAGS} -DNO_BZIP2_SUPPORT -DLARGE_FILE_SUPPORT -DUNICODE_SUPPORT -DHAVE_DIRENT_H -DHAVE_TERMIOS_H" \
            LFLAGS1="${STOCK_ARCH_FLAGS}" \
            LFLAGS2="${STOCK_ARCH_FLAGS}" \
            zip
        mkdir -p "$STAGE_DIR/bin"
        install -m 0755 "$bdir/zip" "$STAGE_DIR/bin/zip"
    )
    log "Installed Info-ZIP Zip ${ZIP_VER} -> $STAGE_DIR/bin/zip"
}

# =============================================================================
# 13. wireless_tools.29 (iwlist) -> /sbin/iwlist
# =============================================================================
build_iwlist() {
    log "=== Building iwlist (wireless_tools.${WIRELESS_TOOLS_VER}) ==="
    download_file "$WIRELESS_TOOLS_URL" "$WIRELESS_TOOLS_TARBALL"
    local bdir="$BLD_DIR/wireless_tools.${WIRELESS_TOOLS_VER}"
    extract_tarball "$WIRELESS_TOOLS_TARBALL" "$bdir"

    # Stock iwlist was built with Linaro GCC 5.3.1; use it if installed in build/toolchains/,
    # otherwise fall back to the configured Linaro GCC 4.9.4 toolchain (both produce 0x5000202).
    local iw_prefix="$TOOLCHAIN_PREFIX"
    local tc531
    tc531="$(find "$REPO_ROOT/build/toolchains" -maxdepth 3 -path '*/gcc-linaro-5.3.1*/bin/arm-linux-gnueabi-gcc' 2>/dev/null | head -n 1 || true)"
    if [[ -n "$tc531" && -x "$tc531" ]]; then
        iw_prefix="${tc531%gcc}"
        log "iwlist: using Linaro GCC 5.3.1 toolchain (${iw_prefix}gcc)"
    else
        log "iwlist: Linaro GCC 5.3.1 not in build/toolchains/; using ${iw_prefix}gcc"
    fi

    (
        cd "$bdir"
        make -j"$JOBS" \
            CC="${iw_prefix}gcc" \
            AR="${iw_prefix}ar" \
            RANLIB="${iw_prefix}ranlib" \
            BUILD_STATIC=y \
            CFLAGS="${STOCK_CFLAGS} -Wall -Wstrict-prototypes" \
            iwlist
        mkdir -p "$STAGE_DIR/sbin"
        install -m 0755 "$bdir/iwlist" "$STAGE_DIR/sbin/iwlist"
    )
    log "Installed iwlist (wireless_tools.${WIRELESS_TOOLS_VER}) -> $STAGE_DIR/sbin/iwlist"
}

# =============================================================================
# 14. hostapd 2.7 -> /opt/PROGRAM/software/5.2.0/network/hostapd
# =============================================================================
build_hostapd() {
    log "=== Building hostapd ${HOSTAPD_VER} ==="
    local ssl_dir="$STAGE_DIR/opt/openssl-1.0.2d"
    if [[ ! -f "$ssl_dir/lib/libssl.so.1.0.0" || ! -f "$ssl_dir/lib/libcrypto.so.1.0.0" ]]; then
        log "OpenSSL 1.0.2d not staged yet; building openssl first..."
        build_openssl
    fi

    # Build static libnl-3.2.25 for CONFIG_DRIVER_NL80211=y without adding runtime .so deps
    local libnl_prefix="$BLD_DIR/libnl-${LIBNL_VER}-install"
    if [[ ! -f "$libnl_prefix/lib/libnl-genl-3.a" || "$DO_CLEAN" -eq 1 ]]; then
        log "Building static libnl ${LIBNL_VER} for hostapd nl80211 driver..."
        download_file "$LIBNL_URL" "$LIBNL_TARBALL"
        local nl_bdir="$BLD_DIR/libnl-${LIBNL_VER}"
        extract_tarball "$LIBNL_TARBALL" "$nl_bdir"
        rm -rf "$libnl_prefix"
        (
            cd "$nl_bdir"
            CC="${TOOLCHAIN_PREFIX}gcc" \
            AR="${TOOLCHAIN_PREFIX}ar" \
            RANLIB="${TOOLCHAIN_PREFIX}ranlib" \
            STRIP="${TOOLCHAIN_PREFIX}strip" \
            CFLAGS="$STOCK_CFLAGS" \
            LDFLAGS="$STOCK_ARCH_FLAGS" \
            ./configure \
                --host=arm-linux-gnueabi \
                --prefix="$libnl_prefix" \
                --enable-static \
                --disable-shared \
                --disable-cli \
                --disable-pthreads
            make -j"$JOBS"
            make install
        )
    fi

    download_file "$HOSTAPD_URL" "$HOSTAPD_TARBALL"
    local bdir="$BLD_DIR/hostapd-${HOSTAPD_VER}"
    extract_tarball "$HOSTAPD_TARBALL" "$bdir"
    (
        cd "$bdir/hostapd"
        cat > .config <<EOF
CONFIG_DRIVER_HOSTAP=y
CONFIG_DRIVER_NL80211=y
CONFIG_LIBNL32=y
CONFIG_DRIVER_NONE=y
CONFIG_RSN_PREAUTH=y
CONFIG_IEEE80211N=y
CONFIG_IEEE80211AC=y
CONFIG_IEEE80211W=y
CONFIG_TLS=openssl
CONFIG_INTERNAL_LIBTOMMATH=y
CFLAGS += -I${libnl_prefix}/include/libnl3 -I${ssl_dir}/include
LIBS += -L${libnl_prefix}/lib -L${ssl_dir}/lib -Wl,-rpath-link,${ssl_dir}/lib -lnl-genl-3 -lnl-3 -lm -ldl
EOF
        PKG_CONFIG_LIBDIR="${libnl_prefix}/lib/pkgconfig:${ssl_dir}/lib/pkgconfig" \
        make -j"$JOBS" \
            CC="${TOOLCHAIN_PREFIX}gcc" \
            EXTRA_CFLAGS="$STOCK_CFLAGS" \
            LDFLAGS="$STOCK_ARCH_FLAGS" \
            hostapd
        mkdir -p "$STAGE_DIR/opt/PROGRAM/software/5.2.0/network"
        install -m 0755 "$bdir/hostapd/hostapd" "$STAGE_DIR/opt/PROGRAM/software/5.2.0/network/hostapd"
    )
    log "Installed hostapd ${HOSTAPD_VER} -> $STAGE_DIR/opt/PROGRAM/software/5.2.0/network/hostapd"
}

# =============================================================================
# 15. MPlayer/MEncoder 1.2.1 (static) -> /opt/mencoder
# =============================================================================
build_mencoder() {
    log "=== Building MPlayer/MEncoder ${MENCODER_VER} (static) ==="
    if [[ ! -f "$ZLIB_SRC_DIR/zlib.h" ]]; then
        echo "ERROR: zlib source not found at $ZLIB_SRC_DIR" >&2
        exit 1
    fi

    # Build static libz.a out-of-tree from third_party/zlib (leaves third_party/zlib untouched)
    local zlib_prefix="$BLD_DIR/zlib-mencoder-install"
    if [[ ! -f "$zlib_prefix/lib/libz.a" || "$DO_CLEAN" -eq 1 ]]; then
        log "Building static zlib from third_party/zlib for mencoder..."
        local z_bdir="$BLD_DIR/zlib-mencoder"
        rm -rf "$z_bdir" "$zlib_prefix"
        cp -a "$ZLIB_SRC_DIR" "$z_bdir"
        (
            cd "$z_bdir"
            CC="${TOOLCHAIN_PREFIX}gcc" \
            AR="${TOOLCHAIN_PREFIX}ar" \
            RANLIB="${TOOLCHAIN_PREFIX}ranlib" \
            CFLAGS="$STOCK_CFLAGS" \
            ./configure --static --prefix="$zlib_prefix"
            make -j"$JOBS" libz.a
            make install
        )
    fi

    download_file "$MENCODER_URL" "$MENCODER_TARBALL"
    local bdir="$BLD_DIR/MPlayer-${MENCODER_VER}"
    extract_tarball "$MENCODER_TARBALL" "$bdir"
    (
        cd "$bdir"
        # Match stock OTA 5.2.0 /opt/mencoder configure flags (MPlayer 1.2.1, static ARMv7 soft-float,
        # internal FFmpeg lavc/lavf + mf:// timelapse + static zlib, mencoder-only).
        ./configure \
            --enable-cross-compile \
            --host-cc=gcc \
            --cc="${TOOLCHAIN_PREFIX}gcc" \
            --as="${TOOLCHAIN_PREFIX}as" \
            --ar="${TOOLCHAIN_PREFIX}ar" \
            --ranlib="${TOOLCHAIN_PREFIX}ranlib" \
            --target=arm-linux-gnueabi \
            --extra-cflags="${STOCK_CFLAGS} -I${zlib_prefix}/include" \
            --extra-ldflags="${STOCK_ARCH_FLAGS} -L${zlib_prefix}/lib" \
            --enable-static \
            --disable-mplayer \
            --enable-mencoder \
            --disable-dvdread \
            --disable-win32dll \
            --enable-fbdev \
            --disable-live \
            --disable-mp3lame \
            --disable-armv5te \
            --disable-ivtv \
            --disable-libdirac-lavc \
            --disable-libschroedinger-lavc \
            --disable-mpg123 \
            --disable-liba52 \
            --disable-sortsub \
            --disable-w32threads \
            --disable-os2threads \
            --disable-gnutls \
            --disable-tga \
            --disable-pnm \
            --disable-md5sum \
            --disable-x11 \
            --disable-xv \
            --disable-gl \
            --disable-alsa \
            --disable-pulse \
            --disable-sdl \
            --disable-freetype \
            --disable-fontconfig
        make -j"$JOBS" mencoder
        mkdir -p "$STAGE_DIR/opt"
        install -m 0755 "$bdir/mencoder" "$STAGE_DIR/opt/mencoder"
    )
    log "Installed MEncoder ${MENCODER_VER} (static) -> $STAGE_DIR/opt/mencoder"
}

# =============================================================================
# Verification: ELF ABI 0x5000202, /lib/ld-linux.so.3, exact DT_SONAME vs firmwareExe DT_NEEDED
# =============================================================================
verify_artifacts() {
    local libs_to_verify=("$@")
    if [[ ${#libs_to_verify[@]} -eq 0 ]]; then
        libs_to_verify=("${ALL_LIBS[@]}")
    fi

    log "=== Verifying staged /opt/ & userspace artifacts in $STAGE_DIR ==="

    local fw_needed=""
    if [[ -f "$FIRMWARE_EXE_REF" ]]; then
        fw_needed="$(readelf -d "$FIRMWARE_EXE_REF" | awk '/\(NEEDED\)/ { gsub(/^\[|\]$/, "", $NF); print $NF }')"
        log "Cross-checking DT_SONAME against stock firmwareExe DT_NEEDED: $FIRMWARE_EXE_REF"
    else
        log "NOTE: stock firmwareExe not found at $FIRMWARE_EXE_REF; verifying against built-in manifest"
    fi

    local fail=0
    local checked=0

    check_elf() {
        local relpath="$1"
        local kind="$2"          # "so" (firmwareExe DT_NEEDED), "plugin" (dlopen .so), "exec", or "static-exec"
        local expected_soname="$3"
        local fullpath="$STAGE_DIR/$relpath"

        checked=$((checked + 1))
        if [[ ! -e "$fullpath" ]]; then
            echo "  [FAIL] MISSING: $relpath"
            fail=$((fail + 1))
            return
        fi

        local realp
        realp="$(python3 -c 'import os,sys; print(os.path.realpath(sys.argv[1]))' "$fullpath")"
        local hdr
        hdr="$(readelf -h "$realp" 2>/dev/null || true)"
        local machine flags elf_class elf_type
        elf_class="$(echo "$hdr" | awk -F: '/Class:/ { gsub(/^[ \t]+/, "", $2); print $2 }')"
        elf_type="$(echo "$hdr" | awk -F: '/Type:/ { gsub(/^[ \t]+/, "", $2); print $2 }')"
        machine="$(echo "$hdr" | awk -F: '/Machine:/ { gsub(/^[ \t]+/, "", $2); print $2 }')"
        flags="$(echo "$hdr" | awk -F: '/Flags:/ { gsub(/^[ \t]+/, "", $2); print $2 }')"

        local errs=()
        if [[ "$elf_class" != "ELF32" ]]; then
            errs+=("class=$elf_class (expected ELF32)")
        fi
        if [[ "$machine" != "ARM" ]]; then
            errs+=("machine=$machine (expected ARM)")
        fi
        if [[ "$flags" != 0x5000202* ]]; then
            errs+=("flags='$flags' (expected 0x5000202 soft-float EABI5)")
        fi

        if [[ "$kind" == "exec" ]]; then
            local interp
            interp="$(readelf -l "$realp" 2>/dev/null | sed -n 's/.*Requesting program interpreter: \([^]]*\).*/\1/p' | head -n 1)"
            if [[ "$interp" != "/lib/ld-linux.so.3" ]]; then
                errs+=("interp='$interp' (expected /lib/ld-linux.so.3)")
            fi
        elif [[ "$kind" == "static-exec" ]]; then
            if [[ "$elf_type" != EXEC* ]]; then
                errs+=("type='$elf_type' (expected EXEC)")
            fi
            local phdrs
            phdrs="$(readelf -l "$realp" 2>/dev/null || true)"
            if grep -qE '^[[:space:]]+(INTERP|DYNAMIC)[[:space:]]' <<< "$phdrs"; then
                errs+=("not statically linked (found PT_INTERP or PT_DYNAMIC)")
            fi
        else
            local soname
            soname="$(readelf -d "$realp" 2>/dev/null | awk '/\(SONAME\)/ { gsub(/^\[|\]$/, "", $NF); print $NF }' | head -n 1)"
            if [[ "$soname" != "$expected_soname" ]]; then
                errs+=("DT_SONAME='$soname' (expected '$expected_soname')")
            fi
            if [[ "$kind" == "so" && -n "$fw_needed" ]]; then
                if ! grep -qxF "$expected_soname" <<< "$fw_needed"; then
                    errs+=("'$expected_soname' not in firmwareExe DT_NEEDED")
                fi
            fi
        fi

        if [[ ${#errs[@]} -eq 0 ]]; then
            if [[ "$kind" == "exec" ]]; then
                echo "  [PASS] $relpath (ELF32 ARM, flags=0x5000202, interp=/lib/ld-linux.so.3)"
            elif [[ "$kind" == "static-exec" ]]; then
                echo "  [PASS] $relpath (ELF32 ARM, flags=0x5000202, static executable)"
            else
                echo "  [PASS] $relpath (ELF32 ARM, flags=0x5000202, DT_SONAME=$expected_soname)"
            fi
        else
            echo "  [FAIL] $relpath: ${errs[*]}"
            fail=$((fail + 1))
        fi
    }

    for lib in "${libs_to_verify[@]}"; do
        case "$lib" in
            tslib)
                check_elf "opt/tslib-1.12/lib/libts.so.0" "so" "libts.so.0"
                ;;
            openssl)
                check_elf "opt/openssl-1.0.2d/lib/libssl.so.1.0.0" "so" "libssl.so.1.0.0"
                check_elf "opt/openssl-1.0.2d/lib/libcrypto.so.1.0.0" "so" "libcrypto.so.1.0.0"
                check_elf "opt/openssl-1.0.2d/bin/openssl" "exec" ""
                ;;
            curl)
                check_elf "opt/cloud/curl-7.55.1-https/lib/libcurl.so.4" "so" "libcurl.so.4"
                ;;
            boost)
                check_elf "opt/cloud/boost/lib/libboost_random.so.1.58.0" "so" "libboost_random.so.1.58.0"
                check_elf "opt/cloud/boost/lib/libboost_system.so.1.58.0" "so" "libboost_system.so.1.58.0"
                check_elf "opt/cloud/boost/lib/libboost_date_time.so.1.58.0" "so" "libboost_date_time.so.1.58.0"
                ;;
            socketio)
                check_elf "opt/cloud/socketio/lib/libssioclient_arm.so.1" "so" "libssioclient_arm.so.1"
                ;;
            x264)
                check_elf "opt/x264/lib/libx264.so.148" "so" "libx264.so.148"
                ;;
            ffmpeg)
                check_elf "opt/ffmpeg-4.0.2/lib/libavutil.so.56" "so" "libavutil.so.56"
                check_elf "opt/ffmpeg-4.0.2/lib/libavformat.so.58" "so" "libavformat.so.58"
                check_elf "opt/ffmpeg-4.0.2/lib/libavcodec.so.58" "so" "libavcodec.so.58"
                check_elf "opt/ffmpeg-4.0.2/lib/libavdevice.so.58" "so" "libavdevice.so.58"
                check_elf "opt/ffmpeg-4.0.2/lib/libavfilter.so.7" "so" "libavfilter.so.7"
                check_elf "opt/ffmpeg-4.0.2/lib/libpostproc.so.55" "so" "libpostproc.so.55"
                check_elf "opt/ffmpeg-4.0.2/lib/libswresample.so.3" "so" "libswresample.so.3"
                check_elf "opt/ffmpeg-4.0.2/lib/libswscale.so.5" "so" "libswscale.so.5"
                ;;
            qt)
                check_elf "opt/qt-4.8.6/lib/libQtCore.so.4" "so" "libQtCore.so.4"
                check_elf "opt/qt-4.8.6/lib/libQtGui.so.4" "so" "libQtGui.so.4"
                check_elf "opt/qt-4.8.6/lib/libQtNetwork.so.4" "so" "libQtNetwork.so.4"
                ;;
            ntpclient)
                check_elf "opt/ntpclient" "exec" ""
                ;;
            mjpg-streamer)
                check_elf "opt/mjpg-streamer/mjpg_streamer" "exec" ""
                check_elf "opt/mjpg-streamer/input_uvc.so" "plugin" "input_uvc.so"
                check_elf "opt/mjpg-streamer/output_http.so" "plugin" "output_http.so"
                check_elf "opt/mjpg-streamer/input_file.so" "plugin" "input_file.so"
                check_elf "opt/mjpg-streamer/output_file.so" "plugin" "output_file.so"
                ;;
            nim-stubs)
                check_elf "opt/nim/lib/libnim.so" "so" "libnim.so"
                check_elf "opt/nim/lib/libnim_chatroom.so" "so" "libnim_chatroom.so"
                if [[ -f "$FIRMWARE_EXE_REF" && -f "$STAGE_DIR/opt/nim/lib/libnim.so" ]]; then
                    local nim_syms nim_exp nim_missing=0 nim_total=0
                    nim_syms="$(readelf -Ws --wide "$FIRMWARE_EXE_REF" | awk '$7 == "UND" && $8 ~ /^nim_/ { print $8 }' | sort -u)"
                    nim_exp="$(readelf -Ws --wide "$STAGE_DIR/opt/nim/lib/libnim.so" | awk '$7 != "UND" && $5 == "GLOBAL" { print $8 }' | sort -u)"
                    while IFS= read -r sym; do
                        [[ -n "$sym" ]] || continue
                        nim_total=$((nim_total + 1))
                        if ! grep -qxF "$sym" <<< "$nim_exp"; then
                            echo "  [FAIL] libnim.so missing firmwareExe UND symbol: $sym"
                            nim_missing=$((nim_missing + 1))
                        fi
                    done <<< "$nim_syms"
                    if [[ "$nim_missing" -eq 0 ]]; then
                        echo "  [PASS] opt/nim/lib/libnim.so exports ${nim_total}/${nim_total} firmwareExe nim_* UND symbols"
                    else
                        fail=$((fail + 1))
                    fi
                fi
                ;;
            zip)
                check_elf "bin/zip" "exec" ""
                ;;
            iwlist)
                check_elf "sbin/iwlist" "exec" ""
                ;;
            hostapd)
                check_elf "opt/PROGRAM/software/5.2.0/network/hostapd" "exec" ""
                ;;
            mencoder)
                check_elf "opt/mencoder" "static-exec" ""
                ;;
        esac
    done

    # Full firmwareExe DT_NEEDED resolution check across staged rootfs + Linaro GCC 4.9.4 sysroot (/lib/)
    if [[ -n "$fw_needed" && "${#libs_to_verify[@]}" -eq "${#ALL_LIBS[@]}" ]]; then
        local sysroot_lib=""
        if [[ -x "${TOOLCHAIN_PREFIX}gcc" ]]; then
            local sr
            sr="$("${TOOLCHAIN_PREFIX}gcc" -print-sysroot 2>/dev/null || true)"
            if [[ -n "$sr" && -d "$sr/lib" ]]; then
                sysroot_lib="$sr/lib"
            fi
        fi

        local needed_total=0
        local needed_ok=0
        local missing_libs=()
        while IFS= read -r libname; do
            [[ -n "$libname" ]] || continue
            needed_total=$((needed_total + 1))
            local found_staged=""
            found_staged="$(find "$STAGE_DIR" -name "$libname" 2>/dev/null | head -n 1 || true)"
            if [[ -n "$found_staged" && -e "$found_staged" ]]; then
                needed_ok=$((needed_ok + 1))
            elif [[ -n "$sysroot_lib" && -e "$sysroot_lib/$libname" ]]; then
                needed_ok=$((needed_ok + 1))
            else
                missing_libs+=("$libname")
            fi
        done <<< "$fw_needed"

        if [[ ${#missing_libs[@]} -eq 0 ]]; then
            echo "  [PASS] firmwareExe DT_NEEDED resolution: ${needed_ok}/${needed_total} libraries satisfied"
        else
            echo "  [FAIL] firmwareExe DT_NEEDED resolution: ${needed_ok}/${needed_total} satisfied; missing: ${missing_libs[*]}"
            fail=$((fail + 1))
        fi
    fi

    echo "Verification summary: $((checked - fail))/$checked passed, $fail failed"
    [[ "$fail" -eq 0 ]]
}

if [[ "$DO_BUILD" -eq 1 ]]; then
    check_toolchain
    mkdir -p "$DL_DIR" "$SRC_DIR" "$BLD_DIR" "$STAGE_DIR" "$LOG_DIR"
    for lib in "${SELECTED_LIBS[@]}"; do
        case "$lib" in
            tslib)         build_tslib ;;
            openssl)       build_openssl ;;
            curl)          build_curl ;;
            boost)         build_boost ;;
            socketio)      build_socketio ;;
            x264)          build_x264 ;;
            ffmpeg)        build_ffmpeg ;;
            qt)            build_qt ;;
            ntpclient)     build_ntpclient ;;
            mjpg-streamer) build_mjpg_streamer ;;
            nim-stubs)     build_nim_stubs ;;
            zip)           build_zip ;;
            iwlist)        build_iwlist ;;
            hostapd)       build_hostapd ;;
            mencoder)      build_mencoder ;;
        esac
    done
fi

if [[ "$DO_VERIFY" -eq 1 ]]; then
    if [[ ${#SELECTED_LIBS[@]} -gt 0 ]]; then
        verify_artifacts "${SELECTED_LIBS[@]}"
    else
        verify_artifacts "${ALL_LIBS[@]}"
    fi
fi
