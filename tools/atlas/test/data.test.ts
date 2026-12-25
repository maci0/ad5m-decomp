import { expect, test } from "bun:test";
import { existsSync, readFileSync } from "node:fs";
import { join } from "node:path";
import { loadFirmware } from "../src/firmware";
import { ROOT } from "../src/load";
import { TRACKER, loadLibraries, loadStack } from "../src/stack";
import { PARTITION_MAP, loadStorage } from "../src/storage";

const read = (path: string): string => readFileSync(join(ROOT, path), "utf8");
const digits = (text: string): string => text.replace(/(\d)[, \u00a0\u2009\u202f](?=\d{3})/g, "$1");
const stack = loadStack(loadFirmware().data);

test("the libraries are the 29 that firmwareExe needs", () => {
  const list = loadLibraries();
  const { libraries } = JSON.parse(read("lab/firmwareexe-rebrew/toolchain-fingerprint.json")) as { libraries: { dynamic_needed: string[] } };
  expect(list.map((l) => l.soname)).toEqual(libraries.dynamic_needed);
  expect(list.length).toBe(29);
  for (const l of list) for (const text of [l.label, l.version, l.license, l.doc]) if (!text.trim() || /[`*[\]]/.test(text)) throw new Error(`${l.soname}: "${text}"`);
});

test("every stack component cites a file and a recorded size", () => {
  const sources = digits(["README.md", TRACKER, "docs/board-notes/byte-identical-bringup-gaps.md", "tools/build/README.md", "lab/tools-rebrew/README.md", "lab/mcu-rebrew/README.md", "lab/eboard-iap-rebrew/README.md", "lab/optee-rebrew/README.md", "lab/dsp-rebrew/README.md"].filter((f) => existsSync(join(ROOT, f))).map(read).join("\n"));
  const unknown = stack.filter((c) => c.bytes > 0 && !new RegExp(`(?<!\\d)${c.bytes}(?!\\d)`).test(sources)).map((c) => `${c.id} ${c.bytes}`);
  expect(unknown).toEqual([]);
  for (const c of stack) if (!existsSync(join(ROOT, c.link))) throw new Error(`${c.id}: no file ${c.link}`);
  expect(new Set(stack.map((c) => c.id)).size).toBe(stack.length);
});

test("proof and matched bytes agree", () => {
  for (const c of stack) {
    if (c.proof === "identical") expect(c.matchedBytes).toBe(c.bytes);
    else if (c.proof === "source-built") expect(c.matchedBytes).toBe(0);
    else expect(c.matchedBytes).toBeLessThan(c.bytes);
    if (c.functions) expect(c.functions.matched).toBeLessThanOrEqual(c.functions.total);
  }
});

test("eMMC regions come from the partition map and do not overlap", () => {
  const { emmc } = loadStorage();
  const map = digits(read(PARTITION_MAP));
  const inOrder = [...emmc].sort((a, b) => a.start - b.start);
  for (let i = 1; i < inOrder.length; i++) if (inOrder[i].start < inOrder[i - 1].start + inOrder[i - 1].size) throw new Error(`${inOrder[i].name} overlaps ${inOrder[i - 1].name}`);
  for (const p of emmc.filter((e) => /^p\d/.test(e.name))) expect(map).toContain(String(p.start / 512));
});

test("memory addresses are the ones of the memory map drawing", () => {
  const { host, mcu } = loadStorage();
  const drawing = read("docs/assets/memory-mmio-map.svg").toLowerCase();
  const missing = [...host, ...mcu].filter((r) => !drawing.includes(`0x${r.start.toString(16).padStart(8, "0")}`));
  expect(missing.map((r) => `${r.name} 0x${r.start.toString(16)}`)).toEqual([]);
});
