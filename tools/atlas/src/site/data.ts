import { type ClassInfo, type Component, type CuriosityFile, type FirmwareData, type FirmwareWire, type GlossaryFile, type Graph, type Index, type Library, type ModuleGroup, type Storage, decodeFirmware } from "../contract";
import type { Machine } from "../schema";

export type LoadError = Error & { url: string };

/** Hash of everything under data/, set by the build. New code never meets old data, and the preload in index.html is reused. */
declare const DATA_VERSION: string;

const cache = new Map<string, Promise<unknown>>();

/** Fetches once; a failed request is forgotten so that a retry can succeed. */
function load<T>(url: string, read: (r: Response) => Promise<T> = (r) => r.json() as Promise<T>): Promise<T> {
  let got = cache.get(url) as Promise<T> | undefined;
  if (!got) {
    got = fetch(`${url}?v=${DATA_VERSION}`).then((r) => {
      if (!r.ok) throw Object.assign(new Error(`The server answered ${r.status} for ${url}.`), { url });
      return read(r);
    });
    got.catch(() => cache.delete(url));
    cache.set(url, got);
  }
  return got;
}

/** firmware.json with the lookups every view needs. */
export type Firmware = FirmwareData & {
  count: number;
  /** Lower-case names for search. */
  lower: string[];
  byVa: Map<number, number>;
  /** Function indexes per class name. */
  byClass: Map<string, number[]>;
};

let firmware: Promise<Firmware> | undefined;
export function loadFirmware(): Promise<Firmware> {
  firmware ??= load<FirmwareWire>("data/firmware.json").then((wire) => {
    const d = decodeFirmware(wire);
    const byClass = new Map<string, number[]>();
    const byVa = new Map<number, number>();
    for (let i = 0; i < d.va.length; i++) {
      byVa.set(d.va[i], i);
      const c = d.cls[i];
      if (c < 0) continue;
      const list = byClass.get(d.classes[c]);
      if (list) list.push(i);
      else byClass.set(d.classes[c], [i]);
    }
    return { ...d, count: d.va.length, lower: d.name.map((n) => n.toLowerCase()), byVa, byClass };
  });
  firmware.catch(() => {
    firmware = undefined;
  });
  return firmware;
}

export const loadLibraries = (): Promise<Library[]> => load("data/libraries.json");
export const loadClasses = (): Promise<ClassInfo[]> => load("data/classes.json");
export const loadStack = (): Promise<Component[]> => load("data/stack.json");
export const loadStorage = (): Promise<Storage> => load("data/storage.json");
export const loadGraph = (): Promise<Graph> => load("data/graph.json");
export const loadIndex = (): Promise<Index> => load("data/index.json");
export const loadCuriosities = (): Promise<CuriosityFile> => load("data/curiosities.json");
export const loadGlossary = (): Promise<GlossaryFile> => load("data/glossary.json");
export const loadMachine = (id: string): Promise<Machine> => load(`data/machines/${encodeURIComponent(id)}.json`);
export const loadDrawing = (id: string): Promise<string> => load(`data/svg/${encodeURIComponent(id)}.svg`, (r) => r.text());

export type MachineEntry = Index["machines"][number];

export const STATUS_TEXT = ["Exact", "Relocated", "Stub", "Unmatched"] as const;
export const STATUS_DOC = [
  "Every byte is identical.",
  "Same instructions. Addresses are not compared, so a call target or text can still differ.",
  "Only a placeholder so far. No matching source yet.",
  "No matching source yet.",
] as const;
export const isMatched = (status: number): boolean => status < 2;

export const GROUP_COLOR: Record<ModuleGroup, string> = {
  ui: "#f0689e",
  printer: "#f58a4c",
  cloud: "#5fb4f0",
  network: "#5fb4f0",
  media: "#b795f5",
  system: "#c3d95a",
  library: "#ab8f9a",
};
/** Legend entries. Cloud and network share a color, so they share an entry. */
export const LEGEND: [label: string, groups: ModuleGroup[]][] = [
  ["Touchscreen UI", ["ui"]],
  ["Printer control", ["printer"]],
  ["Camera and media", ["media"]],
  ["System and storage", ["system"]],
  ["Cloud and network", ["cloud", "network"]],
  ["Third-party code", ["library"]],
];
export const GROUP_LABEL: Record<ModuleGroup, string> = {
  ui: "Touchscreen UI",
  printer: "Printer control",
  cloud: "Cloud",
  network: "Local network",
  media: "Camera and media",
  system: "System and storage",
  library: "Third-party code",
};
export const SLICE_COLOR: Record<string, string> = {
  root: "#f2bd4b",
  boot: "#c98f52",
  mcu: "#c98f52",
  printer: GROUP_COLOR.printer,
  ui: GROUP_COLOR.ui,
  cloud: GROUP_COLOR.cloud,
  network: GROUP_COLOR.network,
};
export const SLICE_LABEL: Record<string, string> = {
  root: "Whole printer",
  boot: "Boot and operating system",
  mcu: "Motion controllers",
  printer: "Printer control",
  ui: "Touchscreen UI",
  cloud: "Cloud clients",
  network: "Local network",
};

/** Name without template arguments, parameters and return type: `ns::Class::method`. */
export function bareName(name: string): string {
  let depth = 0;
  let out = "";
  const text = name.replace(/operator(<<=?|>>=?|<=|>=|->\*?|<|>|\(\))/g, (_, op: string) => `operator${op.replace(/</g, "\u2039").replace(/>/g, "\u203a").replace("()", "\u2040")}`);
  for (const ch of text) {
    if (ch === "<") depth++;
    else if (ch === ">") depth--;
    else if (ch === "(" && depth === 0 && out && !out.endsWith("::")) break;
    else if (depth === 0) out += ch;
  }
  out = out.replace(/\u2039/g, "<").replace(/\u203a/g, ">").replace("\u2040", "()").trim();
  const cut = /operator/.test(out) ? out.lastIndexOf(" ", out.indexOf("operator") - 1) : out.lastIndexOf(" ");
  return out.slice(cut + 1) || name;
}
/** Last part of a bare name, for labels in small cells. */
export function shortName(name: string): string {
  const b = bareName(name);
  const at = b.indexOf("operator") > 0 ? b.indexOf("operator") : b.lastIndexOf("::") + 2;
  return at > 1 ? b.slice(at) : b;
}
