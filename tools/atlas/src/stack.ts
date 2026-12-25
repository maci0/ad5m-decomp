import { readFileSync } from "node:fs";
import { join } from "node:path";
import type { Component, FirmwareData, Library, ModuleGroup } from "./contract";
import { ROOT } from "./load";

const read = (path: string): string => readFileSync(join(ROOT, path), "utf8");
export const DEPENDENCIES = "lab/firmwareexe-rebrew/DEPENDENCIES.md";
export const TRACKER = "docs/board-notes/full-firmware-rebuild-tracker.md";

// What firmwareExe uses each shared library for. Versions and licenses come from DEPENDENCIES.md.
const LIBRARY_USE: Record<string, [label: string, group: ModuleGroup, doc: string]> = {
  "libQtCore.so.4": ["QtCore", "ui", "Objects, signals, strings, threads and timers of the Qt framework."],
  "libQtGui.so.4": ["QtGui", "ui", "Windows, widgets and drawing of the touchscreen interface."],
  "libQtNetwork.so.4": ["QtNetwork", "network", "Sockets and HTTP requests made through Qt."],
  "libts.so.0": ["tslib", "ui", "Touchscreen input."],
  "libssl.so.1.0.0": ["OpenSSL ssl", "network", "TLS for cloud and web connections."],
  "libcrypto.so.1.0.0": ["OpenSSL crypto", "network", "Ciphers and hashes behind TLS and request signing."],
  "libcurl.so.4": ["cURL", "network", "HTTP and HTTPS transfers."],
  "libboost_random.so.1.58.0": ["Boost.Random", "system", "Random number generators."],
  "libboost_system.so.1.58.0": ["Boost.System", "system", "Error codes used by other Boost libraries."],
  "libboost_date_time.so.1.58.0": ["Boost.Date_Time", "system", "Date and time types."],
  "libavutil.so.56": ["FFmpeg avutil", "media", "Shared helpers of the FFmpeg libraries."],
  "libavformat.so.58": ["FFmpeg avformat", "media", "Reads and writes video containers and streams."],
  "libavcodec.so.58": ["FFmpeg avcodec", "media", "Decodes and encodes video."],
  "libavdevice.so.58": ["FFmpeg avdevice", "media", "Opens capture devices such as the camera."],
  "libavfilter.so.7": ["FFmpeg avfilter", "media", "Video filters."],
  "libpostproc.so.55": ["FFmpeg postproc", "media", "Video post-processing."],
  "libswresample.so.3": ["FFmpeg swresample", "media", "Audio sample conversion."],
  "libswscale.so.5": ["FFmpeg swscale", "media", "Image scaling and pixel format conversion."],
  "libx264.so.148": ["x264", "media", "H.264 video encoder."],
  "libssioclient_arm.so.1": ["socket.io client", "cloud", "Message channel of the Polar Cloud client."],
  "libnim.so": ["NetEase IM", "cloud", "Closed-source instant messaging client used for remote commands."],
  "libnim_chatroom.so": ["NetEase chat room", "cloud", "Closed-source chat room part of the messaging client."],
  "ld-linux.so.3": ["Dynamic loader", "system", "Loads the program and its shared libraries."],
  "libc.so.6": ["C library", "system", "System calls, files, memory and strings."],
  "libm.so.6": ["Math library", "system", "Floating-point functions."],
  "libpthread.so.0": ["POSIX threads", "system", "Threads, mutexes and condition variables."],
  "libdl.so.2": ["Dynamic linking library", "system", "Opens shared libraries at run time."],
  "libstdc++.so.6": ["C++ standard library", "system", "C++ runtime and standard library."],
  "libgcc_s.so.1": ["GCC runtime", "system", "Stack unwinding and compiler support routines."],
};

const plain = (s: string): string =>
  s
    .replace(/\[([^\]]*)\]\([^)]*\)/g, "$1")
    .replace(/[`*]/g, "")
    .replace(/\s+/g, " ")
    .trim();

/** The shared libraries of DEPENDENCIES.md, in the DT_NEEDED order of toolchain-fingerprint.json. */
export function loadLibraries(): Library[] {
  const section = read(DEPENDENCIES).split("## 4.")[1] ?? "";
  const out: Library[] = [];
  let head: string[] = [];
  for (const line of section.split("\n")) {
    if (!line.startsWith("|") || /^\|[-|: ]+\|$/.test(line)) continue;
    const cells = line.split("|").slice(1, -1).map(plain);
    if (cells[0].startsWith("SONAME")) {
      head = cells;
      continue;
    }
    const license = head.indexOf("License");
    for (const soname of cells[0].split(/, ?/)) {
      const use = LIBRARY_USE[soname];
      if (!use) throw new Error(`${DEPENDENCIES}: no description for ${soname}`);
      out.push({
        soname,
        label: use[0],
        version: cells[1],
        license: license >= 0 ? cells[license] : /closed-source/i.test(cells.join(" ")) ? "Proprietary" : "Not stated",
        doc: use[2],
        group: use[1],
      });
    }
  }
  const needed = (JSON.parse(read("lab/firmwareexe-rebrew/toolchain-fingerprint.json")) as { libraries: { dynamic_needed: string[] } }).libraries.dynamic_needed;
  if (needed.length !== out.length || out.some((l) => !needed.includes(l.soname))) throw new Error(`${DEPENDENCIES} and toolchain-fingerprint.json list different libraries`);
  return out.sort((a, b) => needed.indexOf(a.soname) - needed.indexOf(b.soname));
}

type Row = Omit<Component, "matchedBytes" | "proof"> & Partial<Pick<Component, "matchedBytes" | "proof">>;

// Layers follow docs/assets/stack-architecture.svg. A test looks up every size in the rebuild tracker, the README
// files or the bring-up gap list.
const L0 = "L0 Reserved area and SPL";
const L1 = "L1 Secure world and bootloader";
const L2 = "L2 Kernel, boot partitions and DSP";
const L3 = "L3 Userspace";
const L4 = "L4 Microcontrollers";
const LINARO5 = "Linaro GCC 5.3.1 (arm-linux-gnueabi)";
const LINARO7 = "Linaro GCC 7.2.1 (arm-linux-gnueabi)";
const LINARO4 = "Linaro GCC 4.9.4 (4.9-2017.01)";

const COMPONENTS: Row[] = [
  { id: "reserved-gpt", name: "Reserved area and partition table", layer: L0, file: "reserved-gpt.bin", bytes: 37_748_736, used: true, doc: "The first 36 MiB of the eMMC: partition table, storage settings and the raw copies of the bootloaders.", toolchain: "Python", link: "tools/build/build-stock-reserved-gpt.py" },
  { id: "boot0", name: "boot0", layer: L0, file: "boot0", bytes: 49_152, used: true, doc: "First code loaded from the eMMC. It starts the DRAM and loads the next package. Stored twice.", toolchain: `${LINARO7}, Linaro GCC 4.6.3`, link: "tools/build/build-stock-boot0.sh" },
  { id: "toc1", name: "Boot packages", layer: L1, file: "sunxi-package.bin", bytes: 1_343_488, used: true, doc: "Primary and backup package that hold U-Boot, OP-TEE and the device trees.", toolchain: "Python", link: "tools/build/pack-stock-toc1.py" },
  { id: "u-boot", name: "U-Boot (primary, 2023)", layer: L1, file: "u-boot.bin", bytes: 966_656, used: true, doc: "Bootloader that reads the environment and starts the Linux kernel.", toolchain: LINARO7, link: "tools/build/build-stock-uboot.sh" },
  { id: "u-boot-backup", name: "U-Boot (backup, 2025)", layer: L1, file: "u-boot.bin", bytes: 966_656, used: true, doc: "Newer U-Boot build stored in the backup boot package.", toolchain: LINARO7, link: "tools/build/patches/stock-uboot-2025-backup.patch" },
  { id: "device-trees", name: "Device trees", layer: L1, file: "*.dtb", bytes: 59_392, used: true, doc: "Four hardware descriptions: kernel, primary package, backup package and U-Boot control tree. The size is the one in the boot package.", toolchain: "dtc", link: TRACKER },
  { id: "op-tee", name: "OP-TEE", layer: L1, file: "optee.bin", bytes: 300_248, used: true, doc: "Secure operating system. The stock system needs it to start the second CPU core and to reboot.", toolchain: LINARO5, link: "lab/optee-rebrew/README.md" },
  { id: "op-tee-standby", name: "OP-TEE standby program", layer: L1, file: "standby.bin", bytes: 8_400, used: false, doc: "Small program that runs from SRAM during deep sleep. The printer never sleeps that way.", toolchain: LINARO5, link: "lab/optee-rebrew/README.md" },
  { id: "linux", name: "Linux 5.4.61", layer: L2, file: "uImage", bytes: 5_195_072, used: true, doc: "Vendor kernel. Every byte matches, but the build ID is passed to the linker because its natural value needs vendor sources that are not public.", toolchain: `${LINARO5}, GNU ld 2.25`, link: "tools/build/build-bsp-kernel-stock.sh" },
  { id: "wifi-module", name: "Wi-Fi driver", layer: L2, file: "8821cu.ko", bytes: 2_441_368, used: true, doc: "Kernel module for the Realtek RTL8821CU radio.", toolchain: LINARO5, link: "tools/build/build-bsp-kernel-stock.sh" },
  { id: "boot-resource", name: "Boot resource partition", layer: L2, file: "boot-resource.part (p1)", bytes: 35_264_512, matchedBytes: 34_088_649, proof: "partial", used: true, doc: "FAT16 partition with the kernel, device tree and boot images. All live files match; the other 1,175,863 bytes are remains of deleted files and stale memory.", toolchain: "Python", link: "tools/build/build-stock-boot-resource.py" },
  { id: "env", name: "U-Boot environment", layer: L2, file: "env, env-redund (p2, p3)", bytes: 1_048_576, used: true, doc: "Boot settings, stored in two partitions with a checksum each.", toolchain: "mkenvimage, Python", link: "tools/build/build-stock-board-data.py" },
  { id: "android-boot", name: "Android boot image", layer: L2, file: "boot.img (p4)", bytes: 36_044_800, proof: "source-built", used: false, doc: "Unused boot image. U-Boot loads the kernel from p1 instead.", toolchain: "Python", link: "tools/build/build-stock-boot-img.py" },
  { id: "dsp", name: "HiFi4 DSP firmware", layer: L2, file: "dsp0.elf", bytes: 261_240, used: false, doc: "FreeRTOS image for the audio processor. Nothing on the printer uses it.", toolchain: "Cadence Xtensa XCC 14.04 (RI-2020.4)", link: "lab/dsp-rebrew/README.md" },
  { id: "dsp-partition", name: "DSP partition", layer: L2, file: "dsp0.part (p5)", bytes: 1_048_576, used: false, doc: "The 1 MiB partition that carries the DSP image in checked blocks.", toolchain: "Python", link: "lab/dsp-rebrew/rebuild-dsp.py" },
  { id: "rootfs", name: "Root file system", layer: L3, file: "rootfs.ext4 (p6)", bytes: 1_342_177_280, proof: "source-built", used: true, doc: "Linux userspace with BusyBox, Klipper 0.11 and the stock start-up scripts.", toolchain: `Buildroot 2026.08.2, ${LINARO5}`, link: "tools/build/build-stock-rootfs.sh" },
  { id: "udisk", name: "User data partition", layer: L3, file: "udisk.ext4 (p7)", bytes: 6_363_784_704, proof: "source-built", used: true, doc: "Print files, logs and settings, mounted at /data. The rebuild holds the factory skeleton.", toolchain: "Python, mke2fs", link: "tools/build/build-stock-ext4-parts.py" },
  { id: "disk-image", name: "Whole eMMC image", layer: L3, file: "ad5m-stock.img", bytes: 7_818_182_656, proof: "source-built", used: true, doc: "All partitions assembled into one sparse image with the backup partition table.", toolchain: "Python", link: "tools/build/build-stock-disk-image.py" },
  { id: "firmware-exe", name: "firmwareExe", layer: L3, file: "/opt/PROGRAM/firmwareExe", bytes: 0, proof: "partial", used: true, doc: "The touchscreen application. It drives the printer boards, the cloud services, the network and the camera. Bytes count machine code only. In most matched functions the instructions are the same but addresses are not compared.", toolchain: `${LINARO4}, Qt 4.8.6`, link: "lab/firmwareexe-rebrew/README.md" },
  { id: "play", name: "play", layer: L3, file: "play", bytes: 7_592, functions: { total: 106, matched: 106 }, used: true, doc: "Buzzer player. Bytes count machine code only.", toolchain: LINARO4, link: "lab/tools-rebrew/play" },
  { id: "serial-test", name: "serial-test", layer: L3, file: "serial-test", bytes: 5_216, functions: { total: 24, matched: 24 }, used: true, doc: "Serial port diagnostic tool. Bytes count machine code only.", toolchain: LINARO4, link: "lab/tools-rebrew/serial-test" },
  { id: "nationscommand", name: "NationsCommand", layer: L3, file: "NationsCommand", bytes: 15_432, functions: { total: 78, matched: 78 }, used: true, doc: "Writes mainboard firmware through the chip's built-in ROM loader. Bytes count machine code only.", toolchain: LINARO4, link: "lab/tools-rebrew/nationscommand" },
  { id: "iapcommand", name: "IAPCommand", layer: L3, file: "IAPCommand", bytes: 3_584, functions: { total: 26, matched: 26 }, used: true, doc: "Writes extruder board firmware through its bootloader. Bytes count machine code only.", toolchain: LINARO4, link: "lab/tools-rebrew/iapcommand" },
  { id: "ffstartup", name: "ffstartup-arm", layer: L3, file: "ffstartup-arm", bytes: 2_781_568, functions: { total: 37, matched: 37 }, proof: "partial", matchedBytes: 0, used: true, doc: "Go program that starts and supervises the application. Its 37 functions match; the rebuilt file is 53 bytes larger because of a path in its debug data.", toolchain: "Go 1.10.4 (GOARM=5)", link: "lab/tools-rebrew/ffstartup-arm" },
  { id: "opt-libraries", name: "Shared libraries and tools", layer: L3, file: "/opt (33 files)", bytes: 0, proof: "source-built", used: true, doc: "15 open-source packages, among them Qt, OpenSSL, cURL, Boost and FFmpeg. The rebuilt files were checked for the same binary interface.", toolchain: LINARO4, link: "tools/build/README-stock-opt-libs.md" },
  { id: "mcu-mainboard", name: "Mainboard firmware", layer: L4, file: "Mainboard-20230831.bin", bytes: 38_812, functions: { total: 334, matched: 334 }, used: true, doc: "Klipper 0.11 on the N32G455 that drives the motors, bed and sensors.", toolchain: "gcc-arm-none-eabi 10.3-2021.10", link: "lab/mcu-rebrew/README.md" },
  { id: "mcu-eboard", name: "Extruder board firmware", layer: L4, file: "Eboard-20231012.hex", bytes: 33_608, functions: { total: 300, matched: 300 }, used: true, doc: "Klipper 0.11 on the N32G455 that drives the print head.", toolchain: "gcc-arm-none-eabi 10.3-2021.10", link: "lab/mcu-rebrew/README.md" },
  { id: "eboard-iap", name: "Extruder board bootloader", layer: L4, file: "ad5mpro_eboard_bootloader.elf", bytes: 9_356, functions: { total: 79, matched: 79 }, used: true, doc: "Checks for an update request at power on, receives new firmware over the serial port and starts it.", toolchain: "ARMCC 5.06u6", link: "lab/eboard-iap-rebrew/README.md" },
];

export function loadStack(firmware: FirmwareData): Component[] {
  return COMPONENTS.map((c): Component => {
    if (c.id === "firmware-exe") {
      const { functions, matched, bytes, matchedBytes } = firmware.total;
      return { ...c, bytes, matchedBytes, proof: "partial", functions: { total: functions, matched } };
    }
    const proof = c.proof ?? "identical";
    return { ...c, proof, matchedBytes: c.matchedBytes ?? (proof === "identical" ? c.bytes : 0) };
  });
}
