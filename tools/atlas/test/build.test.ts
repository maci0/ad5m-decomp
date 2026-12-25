import { afterAll, expect, test } from "bun:test";
import { existsSync, mkdirSync, mkdtempSync, rmSync, writeFileSync } from "node:fs";
import { dirname, join, posix, resolve } from "node:path";
import type { Graph } from "../src/contract";
import { drawAll, generatedDocs, siteData, staleDocs, stampReferences } from "../src/build";
import { type Atlas, ATLAS, loadAtlas } from "../src/load";
import { loadFirmware } from "../src/firmware";
import { treemap } from "../src/docs";
import { fileFor } from "../src/serve";
import { renderSvg } from "../src/svg";
import { door } from "./fixture";

const scratch = mkdtempSync(join(resolve(import.meta.dir, "../node_modules"), ".build-test-"));
afterAll(() => rmSync(scratch, { recursive: true, force: true }));
const put = (path: string, text: string): void => {
  mkdirSync(dirname(join(scratch, path)), { recursive: true });
  writeFileSync(join(scratch, path), text);
};

const all = loadAtlas();
const atlas: Atlas = { ...all, machines: all.machines.filter((m) => !all.broken.has(m.id)) };

async function generate(): Promise<{ docs: Map<string, string>; data: Map<string, string> }> {
  const firmware = loadFirmware();
  const drawings = await drawAll(atlas);
  return { docs: generatedDocs(atlas, firmware, drawings), data: siteData(atlas, firmware, drawings, "0") };
}
const first = await generate();

test("two runs give the same files", async () => {
  const second = await generate();
  for (const kind of ["docs", "data"] as const) {
    expect([...second[kind].keys()]).toEqual([...first[kind].keys()]);
    expect([...first[kind]].filter(([path, text]) => second[kind].get(path) !== text).map(([path]) => path)).toEqual([]);
  }
}, 60_000);

test("links in the generated pages lead to files", () => {
  const broken: string[] = [];
  for (const [path, text] of first.docs) {
    if (!path.endsWith(".md")) continue;
    for (const [, target] of text.matchAll(/\]\(([^)\s]+)\)/g)) {
      if (/^https:/.test(target)) continue;
      const file = posix.join(posix.dirname(path), target.split("#")[0]);
      if (!first.docs.has(file) && !existsSync(join(ATLAS, file))) broken.push(`${path}: ${target}`);
    }
  }
  expect(broken).toEqual([]);
});

test("generated text is plain and holds no network or hardware addresses", () => {
  const bad: string[] = [];
  for (const [path, text] of [...first.docs, ...first.data])
    for (const [what, pattern] of [
      ["em dash", /\u2014/],
      ["undefined value", /undefined(?=[|`)"/<#\]]| \|)|\bNaN\b|\[object Object\]/],
      ["private address", /\b(?:192\.168|10\.\d{1,3}|172\.(?:1[6-9]|2\d|3[01]))\.\d{1,3}\.\d{1,3}\b/],
      ["MAC address", /\b(?:[0-9a-f]{2}:){5}[0-9a-f]{2}\b/i],
    ] as const) {
      const hit = pattern.exec(text);
      if (hit) bad.push(`${path}: ${what}: ${text.slice(Math.max(0, hit.index - 40), hit.index + 40)}`);
    }
  expect(bad).toEqual([]);
});

test("pages and graph say what a relocated match leaves open", () => {
  const { total } = loadFirmware().data;
  const say = (n: number): string => n.toLocaleString("en-US");
  const coverage = first.docs.get("coverage.md") as string;
  expect(coverage).toContain(`| \`EXACT\` | Every byte is identical. | ${say(total.exact)} |`);
  expect(coverage).toContain(`| \`RELOC\` | Same instructions, addresses not compared, so a call target or text can still differ. | ${say(total.matched - total.exact)} |`);
  const graph = JSON.parse(first.data.get("graph.json") as string) as Graph;
  expect(graph.note).toContain("not verified");
  for (const l of graph.links) if (!graph.nodes[l.from] || !graph.nodes[l.to]) throw new Error(`link without node: ${JSON.stringify(l)}`);
});

test("a drawing marks every state and transition, and escapes its text", async () => {
  const m = structuredClone(door);
  m.states[0].label = 'Shut & "tight" <b>';
  const svg = await renderSvg(m);
  for (const s of m.states) expect(svg).toContain(`data-state="${s.id}"`);
  for (const i of m.transitions.keys()) expect(svg).toContain(`data-edge="${i}"`);
  expect(svg).not.toContain("<b>");
  expect(svg).toContain("&lt;b&gt;");
  expect(svg).not.toMatch(/NaN|undefined/);
});

test("every drawing starts with the initial state", () => {
  const late: string[] = [];
  let seen = 0;
  for (const [path, svg] of first.docs) {
    const dot = /class="fa-dot" x="([\d.]+)" y="([\d.]+)"/.exec(svg);
    if (!path.endsWith(".svg") || !dot) continue;
    seen++;
    const boxes = [...svg.matchAll(/<g class="fa-state([^"]*)"[^>]*>\n<path d="M[\d.]+,([\d.]+) H([\d.]+) V([\d.]+) H([\d.]+)/g)].map(([, cls, top, right, bottom, left]) => ({ initial: cls.includes("fa-initial"), top: Number(top), right: Number(right), bottom: Number(bottom), left: Number(left) }));
    const at = boxes.find((b) => b.initial) as (typeof boxes)[number];
    const down = Number(dot[2]) + 10 <= at.top;
    if (boxes.some((b) => (down ? b.bottom <= at.top : b.right <= at.left))) late.push(path);
  }
  expect(seen).toBe(atlas.machines.filter((m) => m.states.length).length);
  expect(late).toEqual([]);
});

test("the treemap covers its area in proportion", () => {
  const area = { x: 0, y: 0, w: 200, h: 100 };
  const boxes = treemap([50, 30, 15, 5], area);
  for (const [i, b] of boxes.entries()) expect(b.w * b.h).toBeCloseTo([10000, 6000, 3000, 1000][i], 3);
  for (const b of boxes) expect(b.x >= -1e-6 && b.y >= -1e-6 && b.x + b.w <= 200 + 1e-6 && b.y + b.h <= 100 + 1e-6).toBe(true);
});

test("stale, missing and left-over pages are reported, hand-written ones are not", () => {
  for (const [path, text] of [["docs/a.md", "a"], ["docs/b.md", "old"], ["docs/x/gone.md", "x"], ["docs/AUTHORING.md", "hand"], ["docs/data/ui/door.json", "{}"], ["docs/glossary/ui.json", "[]"]]) put(path, text);
  const docs = new Map([["a.md", "a"], ["b.md", "new"], ["c.md", "c"]]);
  expect(staleDocs(docs, join(scratch, "docs"))).toEqual(["missing: c.md", "no longer generated: x/gone.md", "out of date: b.md"]);
});

test("references get a content hash, and wrong ones stop the build", () => {
  put("dist/app.js", "1");
  put("dist/fonts/a.woff2", "2");
  put("dist/data/x.json", "{}");
  const stamp = (text: string): string => stampReferences(text, join(scratch, "dist"), "d1");
  const page = '<script src="app.js"></script><a href="#top"></a><a href="https://example.org/x">x</a>';
  const one = stamp(page);
  expect(one).toMatch(/^<script src="app\.js\?v=[0-9a-f]{12}"><\/script><a href="#top"><\/a><a href="https:\/\/example\.org\/x">x<\/a>$/);
  expect(stamp(one)).toBe(one);
  expect(stamp('src: url("fonts/a.woff2")')).toMatch(/url\("fonts\/a\.woff2\?v=[0-9a-f]{12}"\)/);
  expect(stamp('<link href="data/x.json">')).toBe('<link href="data/x.json?v=d1">');
  put("dist/app.js", "changed");
  expect(stamp(page)).not.toBe(one);
  expect(() => stamp('<script src="gone.js"></script>')).toThrow("missing file: gone.js");
  expect(() => stamp('<script src="/app.js"></script>')).toThrow("relative");
  expect(() => stamp('<script src="../docs/a.md"></script>')).toThrow("missing file");
});

test("the local server stays inside the site", () => {
  put("site/index.html", "home");
  put("site/data/x.json", "{}");
  put("secret.txt", "no");
  const root = join(scratch, "site");
  expect(fileFor("/", root)).toBe(join(root, "index.html"));
  expect(fileFor("/data/x.json", root)).toBe(join(root, "data/x.json"));
  for (const path of ["/data", "/none", "/../secret.txt", "/%2e%2e/secret.txt", "/%2e%2e%2fsecret.txt", "/%", "/a%00"]) expect(fileFor(path, root)).toBeUndefined();
});
