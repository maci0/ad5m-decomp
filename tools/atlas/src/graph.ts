import { callEdges } from "./calls";
import type { FirmwareData, Graph } from "./contract";
import type { Fn } from "./firmware";
import type { Machine } from "./schema";

/** Functions a machine cites: by address, or by name when only one function has it. */
export function citedFunctions(machines: readonly Machine[], fns: readonly Fn[]): Map<string, number[]> {
  const byVa = new Map(fns.map((f, i) => [f.va, i]));
  const byName = new Map<string, number[]>();
  fns.forEach((f, i) => {
    const name = f.name.split("(")[0];
    byName.set(name, [...(byName.get(name) ?? []), i]);
  });
  const out = new Map<string, number[]>();
  for (const m of machines) {
    const found = new Set<number>();
    for (const s of m.sources) {
      if (!s.file?.startsWith("lab/firmwareexe-rebrew/")) continue;
      const named = byName.get(s.function.split("(")[0]) ?? [];
      const hit = (s.va ? byVa.get(Number(s.va)) : undefined) ?? (named.length === 1 ? named[0] : undefined);
      if (hit !== undefined) found.add(hit);
    }
    out.set(m.id, [...found].sort((a, b) => a - b));
  }
  return out;
}

export function buildGraph(machines: readonly Machine[], fns: readonly Fn[], data: FirmwareData): Graph {
  const links: Graph["links"] = [];
  const nodes: Graph["nodes"] = machines.map((m) => ({ id: `m:${m.id}`, label: m.title, slice: m.subsystem, kind: m.kind, level: m.level }));
  const machineAt = new Map(machines.map((m, i) => [m.id, i]));
  const functionAt = new Map<number, number>();
  const functionNode = (i: number): number => {
    let at = functionAt.get(i);
    if (at === undefined) {
      at = nodes.length;
      functionAt.set(i, at);
      nodes.push({ id: `f:${i}`, label: fns[i].name.split("(")[0], slice: data.modules[data.module[i]].id, kind: "function" });
    }
    return at;
  };
  const cited = citedFunctions(machines, fns);
  machines.forEach((m, from) => {
    const parent = m.parent ? machineAt.get(m.parent) : undefined;
    if (parent !== undefined) links.push({ from: parent, to: from, kind: "parent" });
    for (const id of new Set(m.states.flatMap((s) => (s.machine ? [s.machine] : [])))) {
      const to = machineAt.get(id);
      if (to !== undefined && to !== from) links.push({ from, to, kind: "state" });
    }
    for (const i of cited.get(m.id) ?? []) links.push({ from, to: functionNode(i), kind: "models" });
  });
  const calls = callEdges(fns);
  for (const [a, b] of calls) links.push({ from: functionNode(a), to: functionNode(b), kind: "calls" });
  const unverified = calls.filter(([a]) => fns[a].status !== 0).length;
  const note = `Calls are read from the reconstructed sources. Matching does not compare the call targets of RELOC functions, so the targets of ${unverified} of the ${calls.length} calls are not verified against the original program.`;
  return { note, nodes, links };
}
