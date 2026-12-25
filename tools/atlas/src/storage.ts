import { readFileSync } from "node:fs";
import { join } from "node:path";
import type { Region, Storage } from "./contract";
import { ROOT } from "./load";

export const PARTITION_MAP = "docs/board-notes/partition-map.md";
const SECTOR = 512;

const EMMC_DOC: Record<string, { doc: string; used: boolean; kind: string }> = {
  "boot-resource": { kind: "boot", used: true, doc: "FAT partition with the kernel, device tree and boot images. Damage here can stop the printer from starting." },
  env: { kind: "boot", used: true, doc: "U-Boot settings. An invalid copy can leave the bootloader without a way to start Linux." },
  "env-redund": { kind: "boot", used: true, doc: "Second copy of the U-Boot settings." },
  boot: { kind: "boot", used: false, doc: "Android boot image. The recorded boot settings load the kernel from p1 instead." },
  dsp0: { kind: "firmware", used: false, doc: "Firmware for the HiFi4 audio processor. The main processor starts without it." },
  rootfs: { kind: "filesystem", used: true, doc: "Linux system with Klipper, the touchscreen application and the start-up scripts." },
  UDISK: { kind: "filesystem", used: true, doc: "User data mounted at /data: print files, logs and settings." },
};

const integer = (s: string): number => Number(s.replace(/[\s,\u00a0\u2009\u202f]/g, ""));

function loadEmmc(): Region[] {
  const text = readFileSync(join(ROOT, PARTITION_MAP), "utf8");
  const rows = text.split("\n").filter((l) => /^\| \*\*p\d\*\*/.test(l));
  const parts = rows.map((line): Region => {
    const c = line.split("|").slice(1, -1).map((s) => s.trim());
    const name = c[1].replaceAll("`", "");
    const known = EMMC_DOC[name];
    const tier = /\*\*([^*]+)\*\*/.exec(c[9])?.[1];
    if (!known || !tier) throw new Error(`${PARTITION_MAP}: unknown partition ${name}`);
    return { name: `${c[0].replaceAll("*", "")} ${name}`, start: integer(c[2]) * SECTOR, size: integer(c[3]) * SECTOR, ...known, tier: tier.toLowerCase() };
  });
  const sectors = /final 33 sectors \(of ([\d ]+)\)/.exec(text);
  if (parts.length !== 7 || !sectors) throw new Error(`${PARTITION_MAP}: table format changed`);
  const total = integer(sectors[1]) * SECTOR;
  const backup = 33 * SECTOR;
  return [
    { name: "reserved area", start: 0, size: parts[0].start, kind: "boot", used: true, doc: "Partition table, boot0 and the boot packages, before the first partition.", tier: "hard-brick tier" },
    ...parts,
    { name: "backup partition table", start: total - backup, size: backup, kind: "table", used: true, doc: "Second copy of the partition table in the last 33 sectors." },
  ];
}

const r = (start: number, size: number, name: string, kind: string, doc: string, used = true): Region => ({ name, start, size, kind, used, doc });

// Addresses of docs/assets/memory-mmio-map.svg. Sizes of host blocks come from
// br-external/board/ad5m/stock/kernel.dts where a node states one.
const HOST: Region[] = [
  r(0x00000000, 0, "Boot ROM", "rom", "First code after power on. Falls back to USB download mode."),
  r(0x00020000, 0, "SRAM A1", "sram", "Holds boot0, and the OP-TEE standby program."),
  r(0x00045000, 0, "USB download scratch area", "sram", "Working memory of the boot ROM in USB download mode.", false),
  r(0x00400000, 0, "DSP local memory", "sram", "Instruction and data memory of the HiFi4 processor, idle on the printer.", false),
  r(0x02000000, 0x500, "GPIO", "peripheral", "Pin functions and pin levels."),
  r(0x02000c00, 0x400, "PWM", "peripheral", "Buzzer tone and CPU voltage control."),
  r(0x02001000, 0x1000, "Clock control", "peripheral", "Clocks and resets of the other blocks."),
  r(0x02500400, 0x400, "UART1 (ttyS1)", "peripheral", "Serial link to the extruder board at 230400 baud."),
  r(0x02500c00, 0x400, "UART3 (ttyS3)", "peripheral", "System console on pins PG8 and PG9."),
  r(0x02501400, 0x400, "UART5 (ttyS5)", "peripheral", "Serial link to the mainboard at 230400 baud."),
  r(0x03006000, 0x1000, "Chip ID and fuses", "peripheral", "Factory chip number and key fuses."),
  r(0x03021000, 0x1000, "Interrupt controller", "peripheral", "Distributor of the GIC-400. Its other register banks follow."),
  r(0x03040000, 0, "Crypto engine", "peripheral", "Hardware ciphers, with a second register bank at offset 0x800."),
  r(0x04022000, 0x1000, "eMMC controller", "peripheral", "SMHC2, the link to the eMMC chip."),
  r(0x04100000, 0, "USB0", "peripheral", "USB port used for download mode and USB device mode."),
  r(0x05000000, 0x3fffff, "Display engine", "peripheral", "Composes the picture and feeds the LCD timing block."),
  r(0x40008000, 0, "Linux kernel", "dram", "Load address and entry point of the kernel."),
  r(0x41000000, 0, "Ramdisk address", "dram", "Load address named in the Android boot image. The printer boots without a ramdisk.", false),
  r(0x41900000, 0x200000, "OP-TEE shared memory", "dram", "Reserved for calls into the secure world. The kernel has no client for it.", false),
  r(0x41b00000, 0x100000, "OP-TEE memory", "dram", "The secure operating system. Needed to start the second core and to reboot."),
  r(0x41c00000, 0x400000, "OP-TEE application memory", "dram", "Reserved for trusted applications. The stock system loads none.", false),
  r(0x42000000, 0x110000, "DSP memory", "dram", "Reserved for the HiFi4 processor and its shared buffers.", false),
  r(0x43000000, 0, "U-Boot load area", "dram", "U-Boot reads the kernel and the DSP image to this address."),
  r(0x44864e70, 0, "Device tree", "dram", "Hardware description that U-Boot passes to the kernel."),
  r(0x48000000, 0x8000000, "Second 128 MB", "dram", "Present only after a swap to the 256 MB T113-S4 chip.", false),
];

const MCU: Region[] = [
  r(0x08000000, 38_812, "Mainboard firmware", "flash", "Mainboard: Klipper starts directly from the first flash address."),
  r(0x08000000, 0x10000, "Extruder board bootloader", "flash", "Extruder board: 64 KiB bootloader in front of the firmware."),
  r(0x08010000, 33_608, "Extruder board firmware", "flash", "Extruder board: Klipper, started by the bootloader."),
  r(0x20000000, 0x20000, "SRAM", "sram", "Variables, buffers and heap. The stack starts at 0x20020000 and grows down."),
  r(0x40000000, 0, "TIM2, TIM3, TIM4", "peripheral", "PWM and step timers."),
  r(0x40003000, 0, "Watchdog", "peripheral", "Resets the chip when the firmware stops responding."),
  r(0x40003800, 0, "SPI2, SPI3", "peripheral", "Sensor and driver buses."),
  r(0x40004c00, 0, "UART4, UART5", "peripheral", "Serial links on the board."),
  r(0x40005400, 0, "I2C1, I2C2, power control", "peripheral", "Sensor bus and power control. Power control sits at offset 0x1c00."),
  r(0x40010000, 0, "Pin remap and external interrupts", "peripheral", "AFIO, with EXTI at offset 0x400."),
  r(0x40010800, 0, "GPIO ports A to E", "peripheral", "Five port banks, 0x400 apart."),
  r(0x40012c00, 0, "TIM1, SPI1", "peripheral", "Advanced PWM timer, with SPI1 at offset 0x400."),
  r(0x40013800, 0, "USART1", "peripheral", "Serial link to the host."),
  r(0x40020000, 0, "DMA1, DMA2", "peripheral", "Moves serial and analog data without the CPU."),
  r(0x40020800, 0, "ADC1, ADC2", "peripheral", "Reads thermistors and the load cell."),
  r(0x40021000, 0, "Reset and clock control", "peripheral", "Clocks and resets of the other blocks."),
  r(0x40022000, 0, "Flash controller", "peripheral", "Erase and write access to flash, and wait states."),
  r(0xe0001000, 0, "DWT", "core", "Cycle counter that Klipper uses as its clock."),
  r(0xe000e010, 0, "SysTick", "core", "24-bit system timer."),
  r(0xe000e100, 0, "NVIC", "core", "Interrupt controller of the Cortex-M4."),
  r(0xe000ed00, 0, "SCB", "core", "System control and the vector table address."),
  r(0xe000ed88, 0, "CPACR", "core", "Switches on the floating-point unit."),
];

export const loadStorage = (): Storage => ({ emmc: loadEmmc(), host: HOST, mcu: MCU });
