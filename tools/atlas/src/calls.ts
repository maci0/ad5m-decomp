import { readFileSync } from "node:fs";
import { join } from "node:path";
import type { Fn } from "./firmware";
import { LAB } from "./firmware";
import { ROOT } from "./load";

const ANNOTATION = /^\s*\/\/ ADDRESS:\s*(?:FIRMWAREEXE\s+)?0x([0-9a-f]+)/i;

/** Source text with comments, strings and preprocessor lines blanked out, at the same offsets. */
export function blankLiterals(code: string): string {
  return code.replace(/\/\*[\s\S]*?\*\/|\/\/[^\n]*|"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*'|^[ \t]*#(?:[^\n\\]|\\[\s\S])*/gm, (s) => s.replace(/[^\n]/g, " "));
}

/** Bodies of the annotated functions of one file: the first brace block after each address, before the next one. */
export function annotatedBodies(text: string): Map<number, string> {
  const code = blankLiterals(text);
  const marks: { va: number; at: number }[] = [];
  let offset = 0;
  for (const line of text.split("\n")) {
    const m = ANNOTATION.exec(line);
    if (m) marks.push({ va: Number.parseInt(m[1], 16), at: offset });
    offset += line.length + 1;
  }
  const out = new Map<number, string>();
  marks.forEach(({ va, at }, i) => {
    const limit = marks[i + 1]?.at ?? code.length;
    const open = code.indexOf("{", at);
    // A declaration or an anchor without a body ends before any brace.
    const head = code.slice(at, open);
    if (open < 0 || open >= limit || head.includes(";") || !head.includes(")")) return;
    let depth = 0;
    for (let k = open; k < limit; k++) {
      if (code[k] === "{") depth++;
      else if (code[k] === "}" && --depth === 0) {
        out.set(va, code.slice(open, k + 1));
        return;
      }
    }
  });
  return out;
}

const qualified = (name: string): string | undefined => /^((?:\w+::)*~?\w+)(?:\(|$)/.exec(name)?.[1];

/**
 * Calls between functions of firmwareExe, read from matched reconstructed sources. A call counts only when the
 * source names its target without doubt: `Class::method(...)`, a method of the caller's own class, a free function, a method called on
 * a class's own `instClass` pointer, or a method of the shared `Config` object. Overloaded names are left out.
 * The edges show what the sources call: RELOC matching ignores call targets, so the original can call something else.
 */
export function callEdges(fns: readonly Fn[]): [from: number, to: number][] {
  const byName = new Map<string, number[]>();
  fns.forEach((f, i) => {
    const name = qualified(f.name);
    if (name) byName.set(name, [...(byName.get(name) ?? []), i]);
  });
  const only = (name: string): number | undefined => {
    const all = byName.get(name);
    return all?.length === 1 ? all[0] : undefined;
  };
  const indexOf = new Map(fns.map((f, i) => [f.va, i]));
  const edges: [number, number][] = [];
  for (const file of [...new Set(fns.flatMap((f) => (f.file ? [f.file] : [])))].sort()) {
    for (const [va, text] of annotatedBodies(readFileSync(join(ROOT, LAB, file), "utf8"))) {
      const from = indexOf.get(va);
      if (from === undefined || fns[from].status > 1 || fns[from].file !== file) continue;
      const owner = qualified(fns[from].name)?.split("::").slice(0, -1).join("::");
      const targets = new Set<number | undefined>();
      // SIGNAL(x()) and SLOT(x()) name a function for connect() without calling it.
      const body = text.replace(/\b(?:SIGNAL|SLOT)\s*\(\s*\w+\s*\([^()]*\)\s*\)/g, "");
      for (const m of body.matchAll(/(->|\.|::)?\s*\b([A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)\s*\(/g)) {
        const [, before, name] = m;
        const own = owner ? only(`${owner}::${name}`) : undefined;
        if (before === "->" || before === ".") {
          const head = body.slice(0, m.index).trimEnd();
          const inst = /\b(\w+)::inst\1$/.exec(head)?.[1];
          if (inst) targets.add(only(`${inst}::${name}`));
          else if (/\bconfigFile\s*\(\s*\)$/.test(head)) targets.add(only(`Config::${name}`));
          else if (/\bthis$/.test(head)) targets.add(own);
        } else if (before === "::") targets.add(only(name));
        else targets.add(own ?? (owner && byName.has(`${owner}::${name}`) ? undefined : only(name)));
      }
      targets.delete(undefined);
      targets.delete(from);
      for (const to of targets) edges.push([from, to as number]);
    }
  }
  const seen = new Set<string>();
  return edges.filter(([a, b]) => !seen.has(`${a} ${b}`) && seen.add(`${a} ${b}`)).sort((x, y) => x[0] - y[0] || x[1] - y[1]);
}
