import { expect, test } from "bun:test";
import { evalNode, parseAction, parseExpr, runAction } from "../src/expr";
import { mermaidOf } from "../src/mermaid";
import { validateMachine } from "../src/schema";
import { Sim } from "../src/sim";
import { door } from "./fixture";

const ev = (src: string, env: Record<string, number> = {}): number => evalNode(parseExpr(src), env);

test("expressions follow C precedence and 32-bit arithmetic", () => {
  expect(ev("1 + 2 * 3")).toBe(7);
  expect(ev("(xb0 ? 0 : 0x20) | 9", { xb0: 0 })).toBe(0x29);
  expect(ev("a & 0x400 && !b", { a: 0x400, b: 0 })).toBe(1);
  expect(ev("1 << 31")).toBe(-2147483648);
  expect(ev("0x7fffffff + 1")).toBe(-2147483648);
  expect(ev("-7 / 2")).toBe(-3);
  expect(ev("min(3, max(1, 9)) + abs(-2)")).toBe(5);
  expect(ev("a == 1 || b / 0", { a: 1, b: 1 })).toBe(1);
});

test("expression errors are reported, not evaluated", () => {
  expect(() => parseExpr("alert(1)")).toThrow("unknown function");
  expect(() => parseExpr("a = 1")).toThrow();
  expect(() => parseExpr("1 +")).toThrow();
  expect(() => ev("x")).toThrow("undefined variable");
  expect(() => ev("1 / 0")).toThrow("division by zero");
  expect(() => parseAction("1 = 2")).toThrow();
});

test("actions assign and compound-assign", () => {
  const env = { n: 3, f: 0 };
  runAction(parseAction("n += 2"), env);
  runAction(parseAction("f |= 0x10"), env);
  runAction(parseAction("n++"), env);
  runAction(parseAction("f = n > 5 ? 1 : f"), env);
  expect(env).toEqual({ n: 6, f: 1 });
});

test("the example machine is valid", () => {
  expect(validateMachine(door)).toEqual([]);
});

test("validation rejects missing meaning, bad guards and unreachable states", () => {
  const bad = structuredClone(door);
  bad.states[0].doc = undefined;
  bad.transitions[0].guard = "nokey";
  bad.states.push({ id: "island", label: "Island", doc: "Nothing leads here." });
  const errs = validateMachine(bad).join("\n");
  expect(errs).toContain("doc must say what the state means");
  expect(errs).toContain("undeclared nokey");
  expect(errs).toContain("island is unreachable");
});

test("simulation takes the first enabled transition and follows automatic ones", () => {
  const sim = new Sim(door);
  expect(sim.enabled("lock")).toBe(-1);
  expect(sim.fire("lock").error).toContain("not enabled");
  sim.env.key = 1;
  expect(sim.fire("lock").steps.map((s) => s.to)).toEqual(["locked"]);
  sim.fire("lock");
  for (let i = 0; i < 2; i++) {
    expect(sim.fire("push").steps.map((s) => s.to)).toEqual(["open"]);
    expect(sim.fire("push").steps.map((s) => s.to)).toEqual(["check", "closed"]);
  }
  sim.fire("push");
  expect(sim.env.n).toBe(3);
  expect(sim.fire("push").steps.map((s) => s.to)).toEqual(["check", "jammed"]);
  expect(sim.isFinal()).toBe(true);
  expect(sim.availableEvents()).toEqual([]);
  sim.reset();
  expect([sim.state, sim.env.n]).toEqual(["closed", 0]);
});

test("an internal transition runs its actions and keeps the state", () => {
  const m = structuredClone(door);
  m.transitions.push({ from: "*", to: "*", event: "lock", actions: ["n = 0"], doc: "Without the key the count starts again." });
  expect(validateMachine(m)).toEqual([]);
  const sim = new Sim(m);
  sim.fire("push");
  expect(sim.env.n).toBe(1);
  expect(sim.fire("lock").steps[0].to).toBe("open");
  expect([sim.state, sim.env.n]).toEqual(["open", 0]);
  m.transitions.push({ from: "closed", to: "*", event: "push", doc: "Not allowed from a named state." });
  expect(validateMachine(m).join()).toContain("unknown to");
});

test("Mermaid labels keep comparison operators", () => {
  const m = structuredClone(door);
  m.transitions[0].guard = "n < 3 && key >= 1";
  const text = mermaidOf(m);
  expect(text).toContain("lock [n ＜ 3 && key ≥ 1]");
  expect(text).toContain("s3 --> [*]");
});
