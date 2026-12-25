import { afterAll, expect, test } from "bun:test";
import { mkdirSync, mkdtempSync, rmSync, writeFileSync } from "node:fs";
import { dirname, join, resolve } from "node:path";
import { Repo, citationErrors, loadAtlas } from "../src/load";
import type { Machine } from "../src/schema";
import { Sim } from "../src/sim";
import { door, root } from "./fixture";

const repo = new Repo();
const scratch = mkdtempSync(join(resolve(import.meta.dir, "../node_modules"), ".atlas-test-"));
afterAll(() => rmSync(scratch, { recursive: true, force: true }));

let made = 0;
function atlasOf(files: Record<string, unknown>): string {
  const dir = join(scratch, String(made++));
  for (const [path, value] of Object.entries(files)) {
    mkdirSync(dirname(join(dir, path)), { recursive: true });
    writeFileSync(join(dir, path), typeof value === "string" ? value : JSON.stringify(value));
  }
  return dir;
}

test("the loader reads machines, curiosities and the glossary", () => {
  const curiosity = { title: "Squeaky hinge", category: "odd", machine: "door", text: "It squeaks.", evidence: ["Makefile:1", "0x3b0ed"], basis: "source" };
  const got = loadAtlas(
    repo,
    atlasOf({ "data/root/ad5m.json": root, "data/ui/door.json": door, "curiosities/ui.json": [curiosity], "glossary/ui.json": [{ term: "Hinge", meaning: "Holds the door." }] }),
  );
  expect(got.errors).toEqual([]);
  expect(got.machines.map((m) => m.id)).toEqual(["ad5m", "door"]);
  expect([got.curiosities.length, got.glossary.length, got.broken.size]).toEqual([1, 1, 0]);
});

test("the loader reports broken files, names, parents, levels and links", () => {
  const got = loadAtlas(
    repo,
    atlasOf({
      "data/root/ad5m.json": { ...root, states: root.states.map((s) => (s.id === "open" ? { ...s, machine: "gate" } : s)) },
      "data/ui/door.json": { ...door, parent: "porch" },
      "data/ui/flat.json": { ...door, id: "flat", level: 0 },
      "data/ui/window.json": { ...door, id: "windows" },
      "data/ui/empty.json": { ...door, id: "empty", states: [] },
      "data/mcu/hatch.json": { ...door, id: "hatch" },
      "data/ui/syntax.json": "{",
      "glossary/ui.json": [{ term: "Hinge", meaning: " " }],
      "curiosities/ui.json": [{ title: "Lost", category: "odd", machine: "cellar", text: "Nobody knows.", evidence: ["Makefile:99999"], basis: "source" }],
    }),
  );
  const errors = got.errors.join("\n");
  for (const text of [
    "state open links to missing machine gate",
    "door.json: parent porch does not exist",
    "flat.json: parent ad5m must have a lower level",
    "id windows must equal the file name",
    "empty.json: at least two states required",
    "subsystem ui must equal the directory mcu",
    "data/ui/syntax.json: ",
    "term and meaning are required",
    "machine cellar does not exist",
    "blank or missing line: Makefile:99999",
  ])
    expect(errors).toContain(text);
  expect([...got.broken].sort()).toEqual(["empty", "hatch", "windows"]);
});

test("citations must name tracked files, existing lines and functions", () => {
  expect(citationErrors(door, repo)).toEqual([]);
  const m = structuredClone(door);
  m.sources.push({ function: "Door::creak", file: "Makefile", basis: "source" }, { function: "f", file: "original/firmwareExe", basis: "source" }, { function: "Door::creak", file: "Makefile", basis: "doc" });
  const refs = ["Makefile:0", "Makefile:3", "Makefile", "../Makefile:1", "tools/atlas/dist/index.html:1"];
  refs.forEach((src, i) => {
    m.transitions[i].src = src;
  });
  delete m.transitions[5].src;
  expect(citationErrors(m, repo)).toEqual([
    "Door::creak not found in Makefile",
    "source is not a tracked file: original/firmwareExe",
    "transition closed -> locked: reference must be path:line: Makefile:0",
    "transition closed -> open: blank or missing line: Makefile:3",
    "transition open -> check: reference must be path:line: Makefile",
    "transition check -> jammed: not a tracked file: ../Makefile",
    "transition check -> closed: not a tracked file: tools/atlas/dist/index.html",
    "transition locked -> closed: needs a source reference",
  ]);
  expect(citationErrors({ ...door, notes: ["One\u2014two"] }, repo)).toEqual(["text contains an em dash"]);
});

// Deterministic 32-bit generator, so a failure names the same step on every run.
function rng(seed: number): (n: number) => number {
  let x = seed | 1;
  return (n) => {
    x ^= x << 13;
    x ^= x >>> 17;
    x ^= x << 5;
    return (x >>> 0) % n;
  };
}

/** Random events and inputs. A guard must evaluate, and a choice state must always find an exit. */
function walk(m: Machine, runs: number, steps: number): string[] {
  const problems = new Set<string>();
  const rand = rng(m.id.length * 7919 + m.states.length);
  const constants = [...new Set(m.transitions.flatMap((t) => (t.guard?.match(/\b(0x[0-9a-fA-F]+|\d+)\b/g) ?? []).map(Number)))];
  const kinds = new Map(m.states.map((s) => [s.id, s.kind]));
  for (let r = 0; r < runs; r++) {
    const sim = new Sim(m);
    for (let i = 0; i < steps && !sim.isFinal(); i++) {
      for (const v of m.variables) {
        if (v.role !== "input" || rand(3) === 0) continue;
        const lo = v.min ?? 0;
        const hi = v.max ?? (v.type === "bool" ? 1 : Math.max(v.init, 8));
        const pick = v.type === "int" && constants.length && rand(2) ? constants[rand(constants.length)] + rand(3) - 1 : lo + rand(hi - lo + 1);
        sim.env[v.name] = Math.min(Math.max(pick, lo), v.max ?? Math.max(pick, lo));
      }
      const events: (string | undefined)[] = sim.availableEvents().flatMap((e) => (e.enabled ? [e.id] : []));
      if (sim.enabled(undefined) >= 0) events.push(undefined);
      for (const t of m.transitions) {
        if (t.from !== sim.state && t.from !== "*") continue;
        try {
          sim.guardHolds(t);
        } catch (err) {
          problems.add(`${m.id}: guard "${t.guard}": ${(err as Error).message}`);
        }
      }
      if (!events.length) continue;
      const result = sim.fire(events[rand(events.length)]);
      if (result.error) problems.add(`${m.id}: in ${sim.state}: ${result.error}`);
      if (kinds.get(sim.state) === "choice" && sim.enabled(undefined) < 0) problems.add(`${m.id}: choice state ${sim.state} has no exit for ${JSON.stringify(sim.env)}`);
    }
  }
  return [...problems];
}

test("the walk finds a choice without an exit", () => {
  const m = structuredClone(door);
  m.transitions[4].guard = "key";
  expect(walk(door, 6, 40)).toEqual([]);
  expect(walk(m, 6, 40).join()).toContain("choice state check has no exit");
});

test("every machine of the atlas runs without getting stuck in a choice", () => {
  const atlas = loadAtlas(repo);
  expect(atlas.machines.length).toBeGreaterThan(0);
  expect(atlas.machines.filter((m) => !atlas.broken.has(m.id)).flatMap((m) => walk(m, 6, 40).slice(0, 1))).toEqual([]);
}, 60_000);
