import { execFileSync } from "node:child_process";
import { readFileSync, readdirSync } from "node:fs";
import { join } from "node:path";
import type { ClassInfo, FirmwareData } from "./contract";
import { ROOT } from "./load";
import { MODULES, moduleOf, scopeOf } from "./modules";

export const LAB = "lab/firmwareexe-rebrew";
const at = (path: string): string => join(ROOT, LAB, path);

type LedgerRow = { size?: number; file?: string; name?: string; symbol?: string; note?: string; status?: string };
export type Fn = {
  va: number;
  size: number;
  symbol: string;
  name: string;
  status: number;
  unit: string | null;
  note: string;
  file: string | null;
};

/** Function rows of a `rebrew-functions.toml`, by address. */
export function readLedger(path: string): Map<number, LedgerRow> {
  const out = new Map<number, LedgerRow>();
  for (const [key, row] of Object.entries(Bun.TOML.parse(readFileSync(path, "utf8")) as Record<string, unknown>)) {
    const m = /^[A-Z0-9_]+\.0x([0-9a-f]+)$/.exec(key);
    if (m) out.set(Number.parseInt(m[1], 16), row as LedgerRow);
  }
  return out;
}

export type Annotation = { va: number; symbol: string; size?: number; file: string };

// Skeleton entries come as `// ADDRESS: 0x..` or, for functions without an anchor, `// VA 0x.. (..)`.
const SKELETON = /^\s*\/\/ (?:ADDRESS:|VA)\s+(?:FIRMWAREEXE\s+)?0x([0-9a-f]+)[^\n]*\n\s*\/\/ S(?:YMBOL:|ymbol)\s+(\S+)(?:\n\s*\/\/ D(?:EMANGLED:|emangled)\s+[^\n]*?\((\d+) B\)\s*$)?/gm;
const SOURCE = /^\s*\/\/ (UNPROMOTED|ADDRESS):\s*(?:FIRMWAREEXE\s+)?0x([0-9a-f]+)[^\n]*\n\s*\/\/ (?:UNPROMOTED_)?SYMBOL:\s*(\S+)/gim;

function readSkeletons(): Annotation[] {
  const out: Annotation[] = [];
  for (const f of readdirSync(at("skeletons")).sort()) {
    const text = readFileSync(at(`skeletons/${f}`), "utf8");
    for (const m of text.matchAll(SKELETON)) out.push({ va: Number.parseInt(m[1], 16), symbol: m[2], size: m[3] ? Number(m[3]) : undefined, file: f });
  }
  return out;
}

function readSources(): Annotation[] {
  const out: Annotation[] = [];
  for (const f of readdirSync(at("src/firmwareexe")).sort()) {
    const text = readFileSync(at(`src/firmwareexe/${f}`), "utf8");
    for (const m of text.matchAll(SOURCE)) out.push({ va: Number.parseInt(m[2], 16), symbol: m[3], file: `src/firmwareexe/${f}` });
  }
  return out;
}

type RttiClass = {
  name: string;
  rtti_va: number | null;
  bases: { name: string; offset: number; is_virtual: boolean }[];
  vtable_va: number | null;
  vtable_slots: { target_va: number; symbol: string; demangled: string }[];
  methods: [number, number, string, string][];
};
type QtClass = { class_name: string; methods: { kind: string; signature: string }[] };

function cxxfilt(symbols: readonly string[]): string[] {
  const text = execFileSync("c++filt", [], { input: `${symbols.join("\n")}\n`, encoding: "utf8", maxBuffer: 1 << 27, timeout: 60_000 });
  const names = text.split("\n").slice(0, symbols.length);
  if (names.length !== symbols.length) throw new Error("c++filt returned a different number of names");
  return names;
}

/**
 * Itanium symbols to C++ names, through binutils. GCC 4.9 opens a list of variadic template arguments with `I` in
 * its default ABI; c++filt wants the later `J`. The spelling is retried at each `I`, and used when one place fits.
 */
export function demangle(symbols: readonly string[]): string[] {
  const names = cxxfilt(symbols);
  const retry = names.flatMap((n, at) => (n.startsWith("_Z") ? [...n.matchAll(/I/g)].map((m) => ({ at, symbol: `${n.slice(0, m.index)}J${n.slice(m.index + 1)}` })) : []));
  const found = new Map<number, string[]>();
  cxxfilt(retry.map((r) => r.symbol)).forEach((name, i) => {
    if (!name.startsWith("_Z")) found.set(retry[i].at, [...(found.get(retry[i].at) ?? []), name]);
  });
  for (const [at, fits] of found) if (fits.length === 1) names[at] = fits[0];
  return names;
}

const ALLOCATOR = "std::allocator<";
function dropAllocators(s: string): string {
  let out = s;
  for (let from = out.indexOf(`, ${ALLOCATOR}`); from >= 0; from = out.indexOf(`, ${ALLOCATOR}`, from)) {
    let depth = 1;
    let i = from + 2 + ALLOCATOR.length;
    while (i < out.length && depth) {
      if (out[i] === "<") depth++;
      else if (out[i] === ">" && out[i - 1] !== "-") depth--;
      i++;
    }
    if (out[i] === " " && out[i + 1] === ">") i++;
    out = out.slice(0, from) + out.slice(i);
  }
  return out;
}

/** Shorter spelling of a demangled name: std::string for its expansion, no default allocators, no `> >`. */
export function shortName(name: string): string {
  const s = name.replaceAll("std::basic_string<char, std::char_traits<char>, std::allocator<char> >", "std::string");
  return dropAllocators(s).replace(/> (?=>)/g, ">").replace(/\[clone (\.[^\]]+)\]/g, "[$1]");
}

export type Firmware = { fns: Fn[]; data: FirmwareData; classes: ClassInfo[] };

export function loadFirmware(): Firmware {
  const ledger = readLedger(at("rebrew-functions.toml"));
  const skeletons = readSkeletons();
  const sources = readSources();
  const rtti = JSON.parse(readFileSync(at("metadata/classes-rtti.json"), "utf8")) as RttiClass[];
  const qt = new Map((JSON.parse(readFileSync(at("metadata/qt4-metaobjects.json"), "utf8")) as QtClass[]).map((c) => [c.class_name, c]));

  type Draft = { size?: number; symbol?: string; anchors: Set<string>; file?: string };
  const drafts = new Map<number, Draft>();
  const draft = (va: number): Draft => {
    const known = drafts.get(va);
    if (known) return known;
    const d: Draft = { anchors: new Set() };
    drafts.set(va, d);
    return d;
  };
  for (const [va, row] of ledger) {
    const d = draft(va);
    d.size = row.size;
    d.file = row.file;
  }
  // The symbol table wins over names typed into the ledger, so the metadata goes first.
  for (const c of rtti)
    for (const [va, size, symbol] of c.methods) {
      const d = draft(va);
      d.size ??= size;
      d.symbol ??= symbol;
    }
  for (const s of skeletons) {
    // Bit 0 marks Thumb code; it is not part of the address.
    const d = draft(s.va & ~1);
    d.size ??= s.size;
    d.symbol ??= s.symbol;
    d.anchors.add(s.file);
  }
  for (const s of sources) {
    const d = draft(s.va);
    d.symbol ??= s.symbol;
    if (ledger.get(s.va)?.status) d.file ??= s.file;
  }
  for (const [va, row] of ledger) draft(va).symbol ??= row.symbol ?? row.name;

  const vas = [...drafts.keys()].sort((a, b) => a - b);
  const names = demangle(vas.map((va) => drafts.get(va)?.symbol ?? "")).map(shortName);
  const fns: Fn[] = vas.map((va, i) => {
    const d = drafts.get(va) as Draft;
    const row = ledger.get(va);
    const status = row?.status === "EXACT" ? 0 : row?.status === "RELOC" ? 1 : row?.status === "STUB" ? 2 : 3;
    return { va, size: d.size ?? 0, symbol: d.symbol ?? "", name: names[i], status, unit: d.anchors.size === 1 ? [...d.anchors][0] : null, note: row?.note ?? "", file: status < 2 ? (d.file ?? null) : null };
  });
  fixSizes(fns);
  assignUnits(fns);

  // libstdc++'s own RTTI support types are not application or library classes to browse.
  // Entries without an RTTI address are imported standard-library types, not classes defined in the binary.
  const realRtti = rtti.filter((c) => c.rtti_va);
  const classNames = realRtti.map((c) => c.name).sort();
  const classOf = new Map<number, string>();
  for (const c of [...realRtti].sort((a, b) => (a.name < b.name ? -1 : 1))) for (const [va] of c.methods) if (!classOf.has(va)) classOf.set(va, c.name);

  const homes = fns.map(moduleOf);
  const modules = MODULES.filter((m) => homes.includes(m.id)).map(({ id, label, group, doc }) => ({ id, label, group, doc }));
  const moduleIndex = new Map(modules.map((m, i) => [m.id, i]));
  const units = [...new Set(fns.flatMap((f) => (f.unit ? [f.unit] : [])))].sort();
  const files = [...new Set(fns.flatMap((f) => (f.file ? [`${LAB}/${f.file}`] : [])))].sort();
  const unitIndex = new Map(units.map((u, i) => [u, i]));
  const fileIndex = new Map(files.map((u, i) => [u, i]));
  const classIndex = new Map(classNames.map((u, i) => [u, i]));
  const matched = fns.filter((f) => f.status < 2);
  const exact = fns.filter((f) => f.status === 0);
  const sum = (list: Fn[]): number => list.reduce((n, f) => n + f.size, 0);
  const last = fns[fns.length - 1];
  const data: FirmwareData = {
    total: {
      functions: fns.length,
      matched: matched.length,
      exact: exact.length,
      // `.text` runs from the first function to the word after the last one.
      bytes: ((last.va + last.size + 3) & ~3) - fns[0].va,
      matchedBytes: sum(matched),
      exactBytes: sum(exact),
      functionBytes: sum(fns),
    },
    va: fns.map((f) => f.va),
    size: fns.map((f) => f.size),
    name: fns.map((f) => f.name),
    status: fns.map((f) => f.status),
    module: homes.map((id) => moduleIndex.get(id) as number),
    unit: fns.map((f) => (f.unit ? (unitIndex.get(f.unit) as number) : -1)),
    cls: fns.map((f) => classIndex.get(classOf.get(f.va) ?? "") ?? -1),
    file: fns.map((f) => (f.file ? (fileIndex.get(`${LAB}/${f.file}`) as number) : -1)),
    modules,
    units,
    classes: classNames,
    files,
  };

  const byVa = new Map(fns.map((f, i) => [f.va, i]));
  const classes: ClassInfo[] = [...realRtti]
    .sort((a, b) => (a.name < b.name ? -1 : 1))
    .map((c) => {
      const own = [...new Set(c.methods.map(([va]) => byVa.get(va)).filter((i): i is number => i !== undefined))];
      const signature = (kind: string): string[] => (qt.get(c.name)?.methods ?? []).filter((m) => m.kind === kind).map((m) => m.signature);
      const votes = new Map<number, number>();
      for (const i of own) votes.set(data.module[i], (votes.get(data.module[i]) ?? 0) + 1);
      const top = [...votes].sort((a, b) => b[1] - a[1] || a[0] - b[0])[0]?.[0];
      return {
        name: c.name,
        va: c.rtti_va ?? c.vtable_va ?? 0,
        bases: c.bases.map((b) => ({ name: b.name, offset: b.offset, virtual: b.is_virtual })),
        vtable: c.vtable_va === null ? null : { va: c.vtable_va, slots: c.vtable_slots.map((s) => ({ target: s.target_va, name: shortName(s.demangled) })) },
        signals: signature("signal"),
        slots: signature("slot"),
        functions: own.length,
        matched: own.filter((i) => fns[i].status < 2).length,
        module: top === undefined ? moduleOf({ symbol: `_ZN${c.name.split(/::|</)[0].length}${c.name}`, unit: null, note: "" }) : modules[top].id,
      };
    });
  return { fns, data, classes };
}

// Two functions have no recorded size. Each runs up to the next function, so its size is the distance.
function fixSizes(fns: Fn[]): void {
  fns.forEach((f, i) => {
    if (!f.size && i + 1 < fns.length) f.size = fns[i + 1].va - f.va;
  });
}

/** Function and byte totals per translation unit, from the unit table made from the symbol table. */
export function readUnitTotals(): Map<string, { functions: number; bytes: number }> {
  const out = new Map<string, { functions: number; bytes: number }>();
  for (const line of readFileSync(at("metadata/tu-coverage.txt"), "utf8").split("\n")) {
    const m = /^\s*\d+\/(\d+)\s+[\d,]+\s+([\d,]+)\s+(\S+)$/.exec(line);
    if (m) out.set(m[3], { functions: Number(m[1]), bytes: Number(m[2].replaceAll(",", "")) });
  }
  return out;
}

// `.text.unlikely` and `.text.startup` come before the main part of `.text`.
export const TEXT_START = 0x3b068;
const MOC = /(?:10metaObjectEv|11qt_metacastEPKc|11qt_metacallEN11QMetaObject4CallEiPPv|18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv)$/;

/**
 * Names the translation unit of each function. Skeletons and ledger notes name some directly; an address that two
 * skeletons claim is left to its neighbors. The linker lays
 * out one object file after another, so everything between two functions of a unit belongs to it. Next to such a
 * run, methods of the class the unit is named after extend it. What stays between two units keeps no name.
 */
function assignUnits(fns: Fn[]): void {
  const totals = readUnitTotals();
  const byStem = new Map([...totals.keys()].map((u) => [u.replace(/\.\w+$/, "").toLowerCase(), u]));
  const ownerUnit = (f: Fn): string | undefined => {
    const owner = scopeOf(f.symbol).parts[0]?.replace(/^Ui_/, "").toLowerCase();
    return byStem.get(MOC.test(f.symbol) ? `moc_${owner}` : (owner ?? ""));
  };
  const main = fns.filter((f) => f.va >= TEXT_START);
  for (const f of main) {
    const noted = /\((\S+\.c)\)$/.exec(f.note)?.[1];
    f.unit ??= MOC.test(f.symbol) ? (ownerUnit(f) ?? null) : noted && totals.has(noted) ? noted : null;
  }
  const named = new Set(fns.filter((f) => f.unit));
  const fill = (from: number, to: number, unit: string): void => {
    for (let k = from; k <= to; k++) main[k].unit = unit;
  };
  const runs: { unit: string; first: number; last: number }[] = [];
  main.forEach((f, i) => {
    if (!f.unit) return;
    const run = runs[runs.length - 1];
    if (run?.unit === f.unit) run.last = i;
    else runs.push({ unit: f.unit, first: i, last: i });
  });
  runs.forEach((run, r) => {
    fill(run.first, run.last, run.unit);
    const next = runs[r + 1]?.first ?? main.length;
    let left = run.last;
    for (let k = run.last + 1; k < next; k++) if (ownerUnit(main[k]) === run.unit) left = k;
    let right = next;
    const after = runs[r + 1]?.unit;
    for (let k = next - 1; k > left; k--) if (after && ownerUnit(main[k]) === after) right = k;
    fill(run.last + 1, left, run.unit);
    if (after) fill(right, next - 1, after);
  });
  settleEdges(fns, main, totals);
  // A unit that ended up larger than its recorded total was guessed wrong: keep only its named functions.
  for (const [unit, got] of unitTotals(fns)) {
    const total = totals.get(unit);
    if (total && got.functions <= total.functions && got.bytes <= total.bytes) continue;
    for (const f of fns) if (f.unit === unit && !named.has(f)) f.unit = null;
  }
}

export function unitTotals(fns: readonly Fn[]): Map<string, { functions: number; bytes: number }> {
  const out = new Map<string, { functions: number; bytes: number }>();
  for (const f of fns) {
    if (!f.unit) continue;
    const t = out.get(f.unit) ?? { functions: 0, bytes: 0 };
    t.functions++;
    t.bytes += f.size;
    out.set(f.unit, t);
  }
  return out;
}

// A unit that lacks some functions takes them from the unnamed neighbors of its run, if exactly one choice gives
// both the recorded number of functions and the recorded number of bytes.
function settleEdges(fns: Fn[], main: Fn[], totals: ReturnType<typeof readUnitTotals>): void {
  for (let changed = true; changed; ) {
    changed = false;
    const have = unitTotals(fns);
    for (const [unit, got] of have) {
      const total = totals.get(unit);
      const missing = total ? total.functions - got.functions : 0;
      if (!total || missing <= 0) continue;
      const first = main.findIndex((f) => f.unit === unit);
      let last = first;
      while (last + 1 < main.length && main[last + 1].unit === unit) last++;
      if (first < 0) continue;
      const fits: [number, number][] = [];
      for (let before = 0; before <= missing; before++) {
        const from = first - before;
        const to = last + (missing - before);
        const extra = [...main.slice(Math.max(from, 0), first), ...main.slice(last + 1, to + 1)];
        if (from < 0 || extra.length !== missing || extra.some((f) => f.unit)) continue;
        if (extra.reduce((n, f) => n + f.size, 0) === total.bytes - got.bytes) fits.push([from, to]);
      }
      if (fits.length !== 1) continue;
      for (let k = fits[0][0]; k <= fits[0][1]; k++) main[k].unit = unit;
      changed = true;
    }
  }
}
