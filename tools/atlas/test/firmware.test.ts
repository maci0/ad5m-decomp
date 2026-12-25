import { describe, expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { annotatedBodies, blankLiterals, callEdges } from "../src/calls";
import { STATUSES, decodeFirmware, encodeFirmware } from "../src/contract";
import { LAB, demangle, loadFirmware, readUnitTotals, shortName, unitTotals } from "../src/firmware";
import { ROOT } from "../src/load";
import { MODULES, moduleOf, scopeOf } from "../src/modules";
import { TRACKER } from "../src/stack";

const read = (path: string): string => readFileSync(join(ROOT, path), "utf8");
const { fns, data, classes } = loadFirmware();
const named = (name: string): number => {
  const at = data.name.indexOf(name);
  if (at < 0) throw new Error(`no function ${name}`);
  return at;
};

describe("reconciliation", () => {
  test("totals equal the ones in the rebuild tracker", () => {
    const tracker = read(TRACKER);
    const { functions, matched, bytes, matchedBytes } = data.total;
    for (const [a, b] of [
      [matched, functions],
      [matchedBytes, bytes],
    ]) {
      const say = (n: number): string => n.toLocaleString("en-US");
      expect(tracker).toMatch(new RegExp(`${say(a)}\\s*/\\s*${say(b)}`));
    }
  });

  test("totals equal the imported summary and the sum of the rows", () => {
    const { total } = data;
    expect(fns.length).toBe(total.functions);
    expect(fns.filter((f) => f.status <= 1).length).toBe(total.matched);
    expect(fns.reduce((n, f) => n + (f.status <= 1 ? f.size : 0), 0)).toBe(total.matchedBytes);
    expect(fns.filter((f) => f.status === 0).length).toBe(total.exact);
    expect(fns.reduce((n, f) => n + (f.status === 0 ? f.size : 0), 0)).toBe(total.exactBytes);
    expect(fns.reduce((n, f) => n + f.size, 0)).toBe(total.functionBytes);
    expect(total.functionBytes).toBeLessThanOrEqual(total.bytes);
    const recorded = [...readUnitTotals().values()].reduce((n, u) => n + u.functions, 0);
    expect(recorded).toBe(total.functions);
  });

  test("rows are ordered, do not overlap and stay inside .text", () => {
    for (let i = 1; i < fns.length; i++) if (fns[i].va < fns[i - 1].va + fns[i - 1].size) throw new Error(`0x${fns[i].va.toString(16)} overlaps the function before it`);
    expect(fns[0].va).toBeGreaterThanOrEqual(0x325a0);
    const last = fns[fns.length - 1];
    expect(last.va + last.size).toBeLessThanOrEqual(0x397638);
  });

  test("every row has a size, a name and valid indexes", () => {
    const n = data.total.functions;
    for (const column of [data.va, data.size, data.name, data.status, data.module, data.unit, data.cls, data.file]) expect(column.length).toBe(n);
    for (let i = 0; i < n; i++) {
      const ok =
        data.size[i] > 0 &&
        data.name[i] !== "" &&
        !data.name[i].startsWith("_Z") &&
        data.status[i] in STATUSES &&
        data.module[i] in data.modules &&
        (data.unit[i] === -1 || data.unit[i] in data.units) &&
        (data.cls[i] === -1 || data.cls[i] in data.classes) &&
        (data.file[i] === -1 || data.file[i] in data.files);
      if (!ok) throw new Error(`bad row ${i}: ${data.name[i]}`);
    }
  });

  test("translation units never hold more than the symbol table gives them", () => {
    const recorded = readUnitTotals();
    let complete = 0;
    for (const [unit, got] of unitTotals(fns)) {
      const want = recorded.get(unit);
      if (!want) throw new Error(`unknown unit ${unit}`);
      if (got.functions > want.functions || got.bytes > want.bytes) throw new Error(`${unit} has too much code`);
      if (got.functions === want.functions && got.bytes === want.bytes) complete++;
    }
    expect(complete).toBeGreaterThanOrEqual(218);
  });

  test("class totals add up to the rows that name the class", () => {
    const summary = JSON.parse(read(`${LAB}/metadata/summary.json`)) as Record<string, unknown>;
    expect(JSON.stringify(summary)).toContain(String(classes.length));
    const rows = new Map<string, number>();
    for (const c of data.cls) if (c >= 0) rows.set(data.classes[c], (rows.get(data.classes[c]) ?? 0) + 1);
    for (const c of classes) {
      expect(c.matched).toBeLessThanOrEqual(c.functions);
      if ((rows.get(c.name) ?? 0) !== c.functions) throw new Error(`${c.name}: ${c.functions} functions, ${rows.get(c.name)} rows`);
    }
  });
});

test("the wire format gives the same table back", () => {
  const wire = JSON.parse(JSON.stringify(encodeFirmware(data)));
  expect(Bun.deepEquals(decodeFirmware(wire), data, true)).toBe(true);
  expect(JSON.stringify(wire).length).toBeLessThan(2_500_000);
  const small = { ...data, name: ["b::x", "a", "b::xy", "a", ""] };
  expect(encodeFirmware(small).names).toEqual([
    [0, ""],
    [0, "a"],
    [0, "b::x"],
    [4, "y"],
  ]);
  expect(decodeFirmware(encodeFirmware(small)).name).toEqual(small.name);
});

test("symbols of the older variadic encoding get names too", () => {
  expect(demangle(["_ZN1A1bEv", "_ZN9__gnu_cxx13new_allocatorI1AE9constructIS1_IRKS1_EEEvPT_DpOT0_", "main", "_Znonsense"])).toEqual([
    "A::b()",
    "void __gnu_cxx::new_allocator<A>::construct<A, A const&>(A*, A const&)",
    "main",
    "_Znonsense",
  ]);
  expect(demangle([])).toEqual([]);
});

test("short names drop default allocators and spell std::string", () => {
  const str = "std::basic_string<char, std::char_traits<char>, std::allocator<char> >";
  expect(shortName(`f(${str} const&)`)).toBe("f(std::string const&)");
  expect(shortName(`std::vector<${str}, std::allocator<${str} > >::clear()`)).toBe("std::vector<std::string>::clear()");
  expect(shortName("std::map<int, A, std::less<int>, std::allocator<std::pair<int const, A> > >::~map()")).toBe("std::map<int, A, std::less<int>>::~map()");
  expect(shortName("f(int) [clone .part.3]")).toBe("f(int) [.part.3]");
});

describe("module rules", () => {
  test("the outermost name decides", () => {
    expect(scopeOf("_ZN5ffsdk8FileInfoD2Ev").parts.slice(0, 2)).toEqual(["ffsdk", "FileInfo"]);
    expect(scopeOf("_ZNKSt6vectorIiE4sizeEv").parts[0]).toBe("std");
    expect(scopeOf("main")).toEqual({ parts: ["main"], nested: false });
    const at = (symbol: string, unit: string | null = null, note = ""): string => moduleOf({ symbol, unit, note });
    expect(at("_ZNSt6vectorIN4Json5ValueEE5clearEv")).toBe("lib-stdcxx");
    expect(at("_ZN5QListI7QStringE5clearEv")).toBe("lib-qt");
    expect(at("_ZN11Ui_Settings7setupUiEP7QDialog")).toBe("settings");
    expect(at("_Z4helpv", "moc_keyboard.cpp")).toBe("keyboard");
    expect(at("inflate", null, "zlib 1.2.11")).toBe("lib-zlib");
    expect(at("nobody_knows")).toBe("other");
  });

  test("every function has a module, and every module says what it does", () => {
    for (const m of data.modules) {
      expect(m.doc.length).toBeGreaterThan(20);
      expect(data.module).toContain(data.modules.indexOf(m));
    }
    expect(data.modules.map((m) => m.id)).not.toContain("other");
    expect(new Set(MODULES.map((m) => m.id)).size).toBe(MODULES.length);
    const owners = MODULES.flatMap((m) => m.owners ?? []);
    const units = MODULES.flatMap((m) => m.units ?? []);
    expect([owners.length, units.length]).toEqual([new Set(owners).size, new Set(units).size]);
  });

  test("well known functions land where a reader expects them", () => {
    const module = (name: string): string => data.modules[data.module[data.name.findIndex((n) => n.startsWith(name))]].id;
    expect(["main", "OrcaServer::", "PolarClient::", "Config::", "CameraRun::startCameraCmd", "AlibabaCloud::", "Json::Value::"].map(module)).toEqual([
      "app-shell",
      "orca-server",
      "cloud-polar",
      "config",
      "camera",
      "lib-oss",
      "lib-jsoncpp",
    ]);
  });
});

describe("calls", () => {
  test("comments, strings and directives never count as code", () => {
    const code = blankLiterals('a("b(){"); // c()\n#define D e()\n/* f()\n */ g(\'{\');\n');
    expect(code).not.toMatch(/[bcef]\(|\{|D/);
    expect(code.split("\n").length).toBe(5);
    expect(code).toContain("g(");
  });

  test("a body belongs to the address above it", () => {
    const bodies = annotatedBodies("// ADDRESS: 0x10\nint a() { if (x) { b(); } }\n// ADDRESS: 0x20\nint c();\n// ADDRESS: 0x30\nint d() { return 1; }\n");
    expect([...bodies.keys()]).toEqual([0x10, 0x30]);
    expect(bodies.get(0x10)).toBe("{ if (x) { b(); } }");
  });

  test("edges join matched functions, without repeats or self calls", () => {
    const edges = callEdges(fns);
    expect(edges.length).toBeGreaterThan(2000);
    expect(new Set(edges.map((e) => e.join())).size).toBe(edges.length);
    for (const [from, to] of edges) if (from === to || fns[from].status > 1 || !(to in fns)) throw new Error(`bad edge ${from} ${to}`);
    const from = named("MqttManager::onReconnectedSuccess()");
    expect(edges.filter((e) => e[0] === from).map((e) => data.name[e[1]].split("(")[0])).toEqual(["MqttManager::subscribeTopics", "MqttManager::sigMqttConnected"]);
  });
});
