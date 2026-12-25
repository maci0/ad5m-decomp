import { execFileSync } from "node:child_process";
import { existsSync, readFileSync, readdirSync } from "node:fs";
import { join, resolve } from "node:path";
import { type Curiosity, type Machine, validateCuriosities, validateMachine } from "./schema";

export const ROOT = resolve(import.meta.dir, "../../..");
export const ATLAS = join(ROOT, "docs/atlas");
export const SLICES = ["boot", "mcu", "printer", "ui", "cloud", "network"] as const;
export const ROOT_ID = "ad5m";

export type Term = { term: string; meaning: string };
export type Atlas = {
  machines: Machine[];
  curiosities: Curiosity[];
  glossary: Term[];
  errors: string[];
  /** Machines whose definition does not follow the schema, so nothing can be drawn from it. */
  broken: Set<string>;
};

const SRC = /^(.+):([1-9]\d*)$/;

/** Reads tracked text files of the repository once each. */
export class Repo {
  private readonly tracked: Set<string>;
  private readonly cache = new Map<string, string[]>();
  constructor(readonly root: string = ROOT) {
    const out = execFileSync("git", ["ls-files", "-z"], { cwd: root, encoding: "utf8", maxBuffer: 1 << 26, timeout: 60_000 });
    this.tracked = new Set(out.split("\0"));
  }
  lines(file: string): string[] | undefined {
    if (!this.tracked.has(file)) return undefined;
    let got = this.cache.get(file);
    if (!got) {
      got = readFileSync(join(this.root, file), "utf8").split(/\r?\n/);
      this.cache.set(file, got);
    }
    return got;
  }
  /** Why a `path:line` reference is wrong, or undefined when it points at text. */
  refError(ref: string): string | undefined {
    const m = SRC.exec(ref);
    if (!m) return `reference must be path:line: ${ref}`;
    const lines = this.lines(m[1]);
    if (!lines) return `not a tracked file: ${m[1]}`;
    if (!lines[Number(m[2]) - 1]?.trim()) return `blank or missing line: ${ref}`;
    return undefined;
  }
}

export function citationErrors(m: Machine, repo: Repo): string[] {
  const errors: string[] = [];
  for (const s of m.sources) {
    const lines = repo.lines(s.file as string);
    if (!lines) {
      errors.push(`source is not a tracked file: ${s.file}`);
      continue;
    }
    const name = s.function.split("(")[0].split("::").pop() as string;
    if (s.basis === "source" && !lines.some((l) => l.includes(name))) errors.push(`${s.function} not found in ${s.file}`);
  }
  for (const t of m.transitions) {
    const why = t.src === undefined ? "needs a source reference" : repo.refError(t.src);
    if (why) errors.push(`transition ${t.from} -> ${t.to}: ${why}`);
  }
  if (JSON.stringify(m).includes("\u2014")) errors.push("text contains an em dash");
  return errors;
}

function jsonFiles(dir: string): string[] {
  return existsSync(dir)
    ? readdirSync(dir)
        .filter((f) => f.endsWith(".json"))
        .sort()
    : [];
}

export function loadAtlas(repo = new Repo(), dir = ATLAS): Atlas {
  const machines: Machine[] = [];
  const curiosities: Curiosity[] = [];
  const glossary: Term[] = [];
  const errors: string[] = [];
  const broken = new Set<string>();
  const read = <T>(path: string, use: (value: T) => void) => {
    try {
      use(JSON.parse(readFileSync(join(dir, path), "utf8")) as T);
    } catch (err) {
      errors.push(`${path}: ${(err as Error).message}`);
    }
  };
  for (const slice of ["root", ...SLICES]) {
    for (const f of jsonFiles(join(dir, "data", slice))) {
      read<Machine>(`data/${slice}/${f}`, (m) => {
        const found = validateMachine(m);
        if (m.id !== f.slice(0, -5)) found.push(`id ${m.id} must equal the file name`);
        if (m.subsystem !== slice) found.push(`subsystem ${m.subsystem} must equal the directory ${slice}`);
        if (found.length) broken.add(m.id);
        else found.push(...citationErrors(m, repo));
        errors.push(...found.map((e) => `data/${slice}/${f}: ${e}`));
        machines.push(m);
      });
    }
  }
  const ids = new Map(machines.map((m) => [m.id, m]));
  if (ids.size !== machines.length) errors.push("duplicate machine id");
  for (const m of machines) {
    const at = `data/${m.subsystem}/${m.id}.json`;
    const parent = m.parent ? ids.get(m.parent) : undefined;
    if (m.id === ROOT_ID ? m.level !== 0 || m.parent !== null : !parent) errors.push(`${at}: parent ${m.parent} does not exist`);
    else if (parent && parent.level >= m.level) errors.push(`${at}: parent ${m.parent} must have a lower level`);
    for (const s of m.states ?? []) {
      if (s.machine && !ids.has(s.machine)) errors.push(`${at}: state ${s.id} links to missing machine ${s.machine}`);
    }
  }
  for (const slice of SLICES) {
    const path = `curiosities/${slice}.json`;
    if (existsSync(join(dir, path)))
      read<Curiosity[]>(path, (list) => {
        errors.push(...validateCuriosities(list, new Set(ids.keys())).map((e) => `${path}: ${e}`));
        for (const c of list)
          for (const ref of c.evidence ?? []) {
            const why = ref.startsWith("0x") ? undefined : repo.refError(ref);
            if (why) errors.push(`${path}: ${c.title}: ${why}`);
          }
        curiosities.push(...list);
      });
    const terms = `glossary/${slice}.json`;
    if (existsSync(join(dir, terms)))
      read<Term[]>(terms, (list) => {
        for (const t of list) if (!t.term?.trim() || !t.meaning?.trim()) errors.push(`${terms}: term and meaning are required`);
        glossary.push(...list);
      });
  }
  return { machines, curiosities, glossary, errors, broken };
}
