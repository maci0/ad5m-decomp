import { execFileSync } from "node:child_process";
import { cpSync, existsSync, mkdirSync, readFileSync, readdirSync, rmSync, writeFileSync } from "node:fs";
import { dirname, join, resolve } from "node:path";
import { type Index, encodeFirmware } from "./contract";
import { atlasSvg, coverageMarkdown, curiositiesMarkdown, glossaryMarkdown, indexMarkdown, machineMarkdown, questionsMarkdown, sliceMarkdown, sortTerms } from "./docs";
import { type Firmware, loadFirmware } from "./firmware";
import { buildGraph, citedFunctions } from "./graph";
import { ATLAS, type Atlas, ROOT, loadAtlas } from "./load";
import { loadLibraries, loadStack } from "./stack";
import { loadStorage } from "./storage";
import { renderSvg } from "./svg";

const TOOL = resolve(import.meta.dir, "..");
export const DIST = join(TOOL, "dist");
const SITE = join(TOOL, "src/site");

/** Files under docs/atlas/ that people write. The build owns everything else there. */
const HAND_WRITTEN = /^(AUTHORING\.md$|data\/|curiosities\/|glossary\/)/;

/** Every generated page and drawing under docs/atlas/, by relative path. */
export function generatedDocs(atlas: Atlas, firmware: Firmware, drawings: Map<string, string>): Map<string, string> {
  const { machines } = atlas;
  const { fns, data } = firmware;
  const out = new Map<string, string>();
  for (const m of machines) {
    out.set(`machines/${m.subsystem}/${m.id}.md`, machineMarkdown(m, machines));
    out.set(`svg/${m.subsystem}/${m.id}.svg`, drawings.get(m.id) as string);
  }
  for (const slice of new Set(machines.map((m) => m.subsystem))) {
    out.set(
      `machines/${slice}/README.md`,
      sliceMarkdown(
        slice,
        machines.filter((m) => m.subsystem === slice),
      ),
    );
  }
  out.set("README.md", indexMarkdown(machines, data, atlas.curiosities.length));
  out.set("svg/atlas.svg", atlasSvg(fns, data));
  out.set("coverage.md", coverageMarkdown(machines, fns, data, citedFunctions(machines, fns)));
  out.set("open-questions.md", questionsMarkdown(machines));
  out.set("curiosities.md", curiositiesMarkdown(atlas.curiosities, machines));
  out.set("GLOSSARY.md", glossaryMarkdown(atlas.glossary));
  return out;
}

function filesUnder(dir: string): string[] {
  if (!existsSync(dir)) return [];
  return readdirSync(dir, { recursive: true, withFileTypes: true })
    .filter((e) => e.isFile())
    .map((e) => join(e.parentPath, e.name).slice(dir.length + 1))
    .sort();
}

/** What differs between the generated files and the ones in `dir`. */
export function staleDocs(docs: Map<string, string>, dir = ATLAS): string[] {
  const out: string[] = [];
  for (const [path, text] of docs) {
    const file = join(dir, path);
    if (!existsSync(file)) out.push(`missing: ${path}`);
    else if (readFileSync(file, "utf8") !== text) out.push(`out of date: ${path}`);
  }
  for (const path of filesUnder(dir)) if (!HAND_WRITTEN.test(path) && !docs.has(path)) out.push(`no longer generated: ${path}`);
  return out.sort();
}

function write(file: string, content: string | Uint8Array): void {
  mkdirSync(dirname(file), { recursive: true });
  writeFileSync(file, content);
}

function writeDocs(docs: Map<string, string>): void {
  for (const [path, text] of docs) write(join(ATLAS, path), text);
  for (const path of filesUnder(ATLAS)) if (!HAND_WRITTEN.test(path) && !docs.has(path)) rmSync(join(ATLAS, path));
}

/** Everything the site reads, by path under dist/data/. */
export function siteData(atlas: Atlas, firmware: Firmware, drawings: Map<string, string>, revision: string): Map<string, string> {
  const { machines } = atlas;
  const out = new Map<string, string>();
  const put = (path: string, value: unknown): void => {
    out.set(path, `${JSON.stringify(value)}\n`);
  };
  put("firmware.json", encodeFirmware(firmware.data));
  put("classes.json", firmware.classes);
  put("libraries.json", loadLibraries());
  put("stack.json", loadStack(firmware.data));
  put("storage.json", loadStorage());
  put("graph.json", buildGraph(machines, firmware.fns, firmware.data));
  const index: Index = {
    revision,
    machines: machines.map(({ id, title, level, parent, subsystem, kind, summary, states }) => ({ id, title, level, parent, subsystem, kind, summary, states: states.length })),
    counts: {
      machines: machines.length,
      states: machines.reduce((n, m) => n + m.states.length, 0),
      transitions: machines.reduce((n, m) => n + m.transitions.length, 0),
    },
  };
  put("index.json", index);
  put("curiosities.json", atlas.curiosities);
  put("glossary.json", sortTerms(atlas.glossary));
  for (const m of machines) {
    put(`machines/${m.id}.json`, m);
    out.set(`svg/${m.id}.svg`, drawings.get(m.id) as string);
  }
  return out;
}

const FONTS = "node_modules/@fontsource-variable";
const FONT_FILES = ["anybody", "instrument-sans", "martian-mono"].flatMap((name): [string, string][] => [
  [`${FONTS}/${name}/files/${name}-latin-standard-normal.woff2`, `fonts/${name}.woff2`],
  [`${FONTS}/${name}/LICENSE`, `fonts/${name}-LICENSE.txt`],
]);

const PAGE_404 = `<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Page not found</title>
<style>body{margin:0;min-height:100vh;display:grid;place-content:center;padding:24px;background:#1a0d14;color:#fbeef0;font:17px/1.6 "Instrument Sans Variable",system-ui,sans-serif}a{color:#f2bd4b}</style>
</head>
<body>
<main>
<h1>Page not found</h1>
<p>This address is not part of the atlas. <a href="/ad5m-decomp/">Open the firmware atlas</a>.</p>
</main>
</body>
</html>
`;

const hash = (...parts: (string | Uint8Array)[]): string => {
  const h = new Bun.CryptoHasher("sha256");
  for (const p of parts) h.update(p as string);
  return h.digest("hex").slice(0, 12);
};

/**
 * Adds a content hash to every reference that names a file in dist, and fails on one that does not exist. All files
 * under data/ share one version, which the site script knows as DATA_VERSION.
 */
export function stampReferences(text: string, dist: string, dataVersion: string): string {
  const stamp = (path: string): string => {
    if (/^(?:[a-z][a-z0-9+.-]*:|#|\/\/)/i.test(path)) return path;
    if (path.startsWith("/")) throw new Error(`the site needs relative addresses: ${path}`);
    const [name] = path.split(/[?#]/);
    if (!name || name === "./" || name.endsWith("/")) return path;
    const file = resolve(dist, name);
    if (!file.startsWith(`${dist}/`) || !existsSync(file)) throw new Error(`the site refers to a missing file: ${path}`);
    const version = file.startsWith(`${dist}/data/`) ? dataVersion : hash(new Uint8Array(readFileSync(file)));
    return `${name}?v=${version}${path.includes("#") ? `#${path.split("#")[1]}` : ""}`;
  };
  return text.replace(/\b(href|src)="([^"]*)"/g, (_, attr: string, path: string) => `${attr}="${stamp(path)}"`).replace(/url\((["']?)([^"')]+)\1\)/g, (_, q: string, path: string) => `url(${q}${stamp(path)}${q})`);
}

/** Bundles the site into dist. Returns false while its source files do not exist. */
async function buildSite(dataVersion: string): Promise<boolean> {
  const missing = ["index.html", "app.ts", "style.css"].filter((f) => !existsSync(join(SITE, f)));
  if (missing.length) {
    console.log(`site skipped: no ${missing.join(", ")} in tools/atlas/src/site`);
    return false;
  }
  const built = await Bun.build({ entrypoints: [join(SITE, "app.ts")], minify: true, target: "browser", naming: "app.js", define: { DATA_VERSION: JSON.stringify(dataVersion) } });
  if (!built.success) throw new AggregateError(built.logs, "the site script does not build");
  for (const o of built.outputs) write(join(DIST, o.path), new Uint8Array(await o.arrayBuffer()));
  if (existsSync(join(SITE, "public"))) cpSync(join(SITE, "public"), DIST, { recursive: true });
  for (const [from, to] of FONT_FILES) write(join(DIST, to), new Uint8Array(readFileSync(join(TOOL, from))));
  // The style sheet goes first: its hash covers the hashed font addresses inside it.
  write(join(DIST, "style.css"), stampReferences(readFileSync(join(SITE, "style.css"), "utf8"), DIST, dataVersion));
  write(join(DIST, "index.html"), stampReferences(readFileSync(join(SITE, "index.html"), "utf8"), DIST, dataVersion));
  return true;
}

export async function drawAll(atlas: Atlas): Promise<Map<string, string>> {
  const out = new Map<string, string>();
  for (const m of atlas.machines) out.set(m.id, await renderSvg(m));
  return out;
}

export async function main(cmd: "build" | "check"): Promise<void> {
  const atlas = loadAtlas();
  for (const e of atlas.errors) console.error(e);
  // Broken definitions are reported and left out, so that the rest can still be built.
  const usable: Atlas = { ...atlas, machines: atlas.machines.filter((m) => !atlas.broken.has(m.id)) };
  const firmware = loadFirmware();
  const drawings = await drawAll(usable);
  const docs = generatedDocs(usable, firmware, drawings);
  const { total } = firmware.data;
  console.log(`${usable.machines.length} machines, ${atlas.errors.length} errors, ${total.matched} of ${total.functions} functions matched`);
  if (cmd === "check") {
    const stale = staleDocs(docs);
    for (const s of stale) console.error(s);
    if (stale.length) console.error(`${stale.length} generated files under docs/atlas are not current: run 'make atlas' and commit the result`);
    process.exit(stale.length || atlas.errors.length ? 1 : 0);
  }
  writeDocs(docs);
  const revision = execFileSync("git", ["rev-parse", "HEAD"], { cwd: ROOT, encoding: "utf8", timeout: 10_000 }).trim();
  rmSync(DIST, { recursive: true, force: true });
  const data = siteData(usable, firmware, drawings, revision);
  for (const [path, text] of data) write(join(DIST, "data", path), text);
  write(join(DIST, ".nojekyll"), "");
  const complete = await buildSite(hash(...[...data].flat()));
  if (!existsSync(join(DIST, "404.html"))) write(join(DIST, "404.html"), PAGE_404);
  console.log(`${complete ? "site" : "data"}: ${DIST}`);
  process.exit(atlas.errors.length ? 1 : 0);
}
