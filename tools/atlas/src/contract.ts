import type { Curiosity, Machine } from "./schema";

// Files the build writes under dist/data/ and the site reads. Addresses are integers.

/**
 * firmware.json's shape on disk: `names` holds every distinct function name once, sorted and front-coded
 * (`[bytes shared with the previous name, the rest]`), and `nameIdx` gives each function's index into the
 * decoded list. Fetch the file, then call `decodeFirmware` to get a `FirmwareData` with plain `name` strings.
 */
export type FirmwareWire = Omit<FirmwareData, "name"> & { names: [shared: number, rest: string][]; nameIdx: number[] };

export function decodeFirmware(wire: FirmwareWire): FirmwareData {
  const { names, nameIdx, ...rest } = wire;
  const plain: string[] = [];
  let prev = "";
  for (const [shared, suffix] of names) {
    prev = prev.slice(0, shared) + suffix;
    plain.push(prev);
  }
  return { ...rest, name: nameIdx.map((i) => plain[i]) };
}

export function encodeFirmware(data: FirmwareData): FirmwareWire {
  const { name, ...rest } = data;
  const sorted = [...new Set(name)].sort();
  const index = new Map(sorted.map((n, i) => [n, i]));
  const names: [number, string][] = [];
  let prev = "";
  for (const n of sorted) {
    let shared = 0;
    const max = Math.min(prev.length, n.length);
    while (shared < max && prev.charCodeAt(shared) === n.charCodeAt(shared)) shared++;
    names.push([shared, n.slice(shared)]);
    prev = n;
  }
  return { ...rest, names, nameIdx: name.map((n) => index.get(n) as number) };
}

/** firmware.json: one row per function of firmwareExe, as columns sorted by address. */
export type FirmwareData = {
  /**
   * `bytes` is the size of `.text`; `functionBytes` is the sum of the function sizes, without alignment padding.
   * `matched` counts `exact` and `reloc` functions, `exact` only the ones whose every byte is identical.
   */
  total: { functions: number; matched: number; exact: number; bytes: number; matchedBytes: number; exactBytes: number; functionBytes: number };
  va: number[];
  size: number[];
  /** Demangled names. */
  name: string[];
  /** Index into STATUSES. */
  status: number[];
  /** Index into `modules`. */
  module: number[];
  /** Index into `units`, or -1. */
  unit: number[];
  /** Index into `classes`, or -1. */
  cls: number[];
  /** Index into `files`, or -1 when no source is matched. */
  file: number[];
  modules: { id: string; label: string; group: ModuleGroup; doc: string }[];
  /** Original translation units from the symbol table. */
  units: string[];
  classes: string[];
  /** Repository paths of reconstructed sources. */
  files: string[];
};
/**
 * `exact`: every byte is identical. `reloc`: same instructions, addresses not compared, so a call target or text can
 * still differ. `stub`: a placeholder. `unmatched`: no matching source.
 */
export const STATUSES = ["exact", "reloc", "stub", "unmatched"] as const;
export type ModuleGroup = "ui" | "printer" | "cloud" | "network" | "media" | "system" | "library";

/** classes.json */
export type ClassInfo = {
  name: string;
  va: number;
  bases: { name: string; offset: number; virtual: boolean }[];
  vtable: { va: number; slots: { target: number; name: string }[] } | null;
  signals: string[];
  slots: string[];
  functions: number;
  matched: number;
  module: string;
};

/** libraries.json: the shared libraries firmwareExe links (bond pads), in DT_NEEDED order. */
export type Library = { soname: string; label: string; version: string; license: string; doc: string; group: ModuleGroup };

/** How a component's rebuild was checked: every byte compared, built from source without a byte comparison, or unfinished. */
export type Proof = "identical" | "source-built" | "partial";

/** stack.json: every firmware component from boot ROM to microcontroller. */
export type Component = {
  id: string;
  name: string;
  layer: string;
  file: string;
  /** Size of one copy. 0 when no single size is recorded. */
  bytes: number;
  /**
   * Bytes proven identical. In firmwareExe, bytes of matched functions, whose addresses are not compared (see STATUSES).
   * 0 for `source-built` components, so show `proof` instead of a percentage there.
   */
  matchedBytes: number;
  proof: Proof;
  functions?: { total: number; matched: number };
  used: boolean;
  doc: string;
  toolchain: string;
  link: string;
};

/** storage.json: the eMMC layout and the memory map. `size` is 0 when the sources give only a base address. */
export type Region = { name: string; start: number; size: number; kind: string; used: boolean; doc: string; tier?: string };
export type Storage = { emmc: Region[]; host: Region[]; mcu: Region[] };

/**
 * graph.json: node ids are `m:<machine>` and `f:<function index>`, and links hold node positions. The `slice` of a
 * function node is its module id and its `kind` is `function`. `parent` runs from parent to child, `state` from a
 * machine to the machine one of its states opens, `models` from a machine to a function it cites, `calls` from
 * caller to callee. Calls are read from the reconstructed sources, so the target of a call is verified only when
 * the caller's status is `exact`; `note` says so in a sentence for readers.
 */
export type Graph = {
  note: string;
  nodes: { id: string; label: string; slice: string; kind: string; level?: number }[];
  links: { from: number; to: number; kind: "parent" | "state" | "models" | "calls" }[];
};

/** index.json */
export type Index = {
  revision: string;
  machines: (Pick<Machine, "id" | "title" | "level" | "parent" | "subsystem" | "kind" | "summary"> & { states?: number })[];
  counts: { machines: number; states: number; transitions: number };
};

// machines/<id>.json is a Machine. svg/<id>.svg is its drawing: states carry data-state (state id) and data-child
// (machine id), transitions data-edge (index into transitions).
export type CuriosityFile = Curiosity[];
export type GlossaryFile = { term: string; meaning: string }[];
