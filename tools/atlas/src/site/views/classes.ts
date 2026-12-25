import type { ClassInfo, ModuleGroup } from "../../contract";
import { type Firmware, GROUP_COLOR, LEGEND, bareName, connected, isMatched, loadClasses, loadFirmware, loadGraph, loadIndex, loadLibraries } from "../data";
import { type Floorplan, cellRect, plan } from "../die/layout";
import { paint } from "../die/paint2d";
import { KIND, type Scene, buildScene } from "../die/scene";
import { breakable, h, hex, icon, num, percent, plural } from "../dom";
import { type Column, RowTable, countText } from "../table";
import { NotFound, type View, chips, empty, field, lead, levels, statusTag, swatch, trail } from "../ui";

type Tree = { all: ClassInfo[]; byName: Map<string, ClassInfo>; kids: Map<string, ClassInfo[]> };
let tree: Tree | undefined;
async function loadTree(): Promise<Tree> {
  if (tree) return tree;
  const all = await loadClasses();
  const kids = new Map<string, ClassInfo[]>();
  for (const c of all) for (const b of c.bases) kids.set(b.name, [...(kids.get(b.name) ?? []), c]);
  for (const list of kids.values()) list.sort((a, b) => a.name.localeCompare(b.name));
  tree = { all, byName: new Map(all.map((c) => [c.name, c])), kids };
  return tree;
}

/** Symbol versions carry no meaning here; `@@GLIBCXX_3.4` and the like are dropped. */
const plain = (name: string): string => name.replace(/@@[A-Z]+_[\d.]+$/, "");
const href = (name: string): string => `#/class/${encodeURIComponent(name)}`;
/** Class name without template arguments. */
function short(name: string): string {
  const lambda = /^(.+?)\(.*\{lambda\(.*#(\d+)\}(.*)$/.exec(plain(name));
  if (lambda) return `${short(lambda[1])}, lambda ${lambda[2]}${lambda[3]}`;
  let depth = 0;
  let out = "";
  for (const ch of plain(name)) {
    if (ch === "<") depth++;
    if (!depth) out += ch;
    if (ch === ">") depth--;
    if (ch === ">" && !depth) out += "<\u2026>";
  }
  return out;
}
const groupOf = (fw: Firmware, c: ClassInfo): ModuleGroup => fw.modules.find((m) => m.id === c.module)?.group ?? "library";

// ---------- index ----------

export async function classes(_params: string[], query: URLSearchParams): Promise<View> {
  const [t, fw] = await Promise.all([loadTree(), loadFirmware()]);
  const color = new Map(t.all.map((c) => [c.name, GROUP_COLOR[groupOf(fw, c)]]));
  const own = (c: ClassInfo): boolean => groupOf(fw, c) !== "library";
  const state = { q: query.get("q") ?? "", scope: query.get("scope") === "all" ? "all" : "own", view: query.get("view") === "table" ? "table" : "families" };
  const box = h("div");
  const count = h("p", { class: "count", role: "status" });

  const text = (a: string, b: string): number => (a < b ? -1 : a > b ? 1 : 0);
  const cols: Column<ClassInfo>[] = [
    { id: "name", title: "Class", width: "minmax(0, 3fr)", cell: (c) => h("code", { title: c.name }, short(c.name)), compare: (a, b) => text(a.name.toLowerCase(), b.name.toLowerCase()) },
    { id: "base", title: "Derives from", width: "minmax(0, 2fr)", from: 760, cell: (c) => h("code", {}, c.bases.map((b) => short(b.name)).join(", ")), compare: (a, b) => text(a.bases[0]?.name ?? "~", b.bases[0]?.name ?? "~") },
    { id: "module", title: "Block", width: "minmax(0, 1.5fr)", from: 940, cell: (c) => h("span", { class: "with-swatch" }, swatch(color.get(c.name) as string), h("span", {}, fw.modules.find((m) => m.id === c.module)?.label ?? c.module)), compare: (a, b) => text(a.module, b.module) },
    { id: "virtual", title: "Virtual", width: "84px", numeric: true, from: 520, cell: (c) => num(c.vtable?.slots.length ?? 0), compare: (a, b) => (a.vtable?.slots.length ?? 0) - (b.vtable?.slots.length ?? 0) },
    { id: "signals", title: "Signals", width: "84px", numeric: true, from: 620, cell: (c) => num(c.signals.length), compare: (a, b) => a.signals.length - b.signals.length },
    { id: "slots", title: "Slots", width: "72px", numeric: true, from: 620, cell: (c) => num(c.slots.length), compare: (a, b) => a.slots.length - b.slots.length },
    { id: "functions", title: "Functions", width: "104px", numeric: true, cell: (c) => num(c.functions), compare: (a, b) => a.functions - b.functions },
  ];
  let sort = { id: "functions", down: true };
  const table = new RowTable<ClassInfo>("C++ classes", cols, (c) => href(c.name), sort, (s) => {
    sort = s;
    table.setSort(s);
    fill();
  });

  const cell = (c: ClassInfo): HTMLElement => h("a", { href: href(c.name), style: `--c:${color.get(c.name)}`, title: c.name }, h("code", {}, breakable(short(c.name))), c.signals.length + c.slots.length ? h("small", {}, [c.signals.length ? plural(c.signals.length, "signal") : "", c.slots.length ? plural(c.slots.length, "slot") : ""].filter(Boolean).join(", ")) : null);
  const legend = h("p", { class: "note legend-line" });
  const fill = (): void => {
    const groups = new Set(t.all.filter((c) => state.scope === "all" || own(c)).map((c) => groupOf(fw, c)));
    legend.replaceChildren(...LEGEND.filter(([, list]) => list.some((g) => groups.has(g))).flatMap(([label, list]) => [h("span", { class: "key" }, swatch(GROUP_COLOR[list[0]]), label), " "]));
    const words = state.q.toLowerCase().split(/\s+/).filter(Boolean);
    const hit = (c: ClassInfo): boolean => (state.scope === "all" || own(c)) && words.every((w) => c.name.toLowerCase().includes(w));
    const found = t.all.filter(hit);
    count.textContent = countText(found.length, t.all.length, "classes");
    const q = new URLSearchParams();
    if (state.q) q.set("q", state.q);
    if (state.scope === "all") q.set("scope", "all");
    if (state.view === "table") q.set("view", "table");
    history.replaceState(null, "", `#/classes${q.size ? `?${q}` : ""}`);
    if (!found.length) {
      box.replaceChildren(empty("No class matches", state.scope === "own" ? "Library classes are hidden. Include them or use fewer words." : "Check the spelling or use fewer words."));
      return;
    }
    if (state.view === "table") {
      const compare = cols.find((c) => c.id === sort.id)?.compare;
      if (compare) found.sort((a, b) => (sort.down ? -compare(a, b) : compare(a, b)) || text(a.name, b.name));
      box.replaceChildren(table.el);
      table.set(found);
      return;
    }
    // A branch is kept when something in it matches; bases stay visible so that a family reads as one.
    const keep = new Map<string, boolean>();
    const live = (c: ClassInfo): boolean => {
      let v = keep.get(c.name);
      if (v === undefined) {
        v = hit(c) || (t.kids.get(c.name) ?? []).some(live);
        keep.set(c.name, v);
      }
      return v;
    };
    const size = (c: ClassInfo): number => 1 + (t.kids.get(c.name) ?? []).filter(live).reduce((a, k) => a + size(k), 0);
    const branch = (c: ClassInfo, top = false): HTMLElement => {
      const kids = (t.kids.get(c.name) ?? []).filter(live);
      const inner = kids.filter((k) => (t.kids.get(k.name) ?? []).some(live));
      const leaves = kids.filter((k) => !inner.includes(k));
      return h(
        "li",
        { class: `${hit(c) ? "" : "context"}${top && size(c) > 4 ? " large" : ""}` },
        cell(c),
        kids.length ? h("ul", {}, ...inner.map((k) => branch(k)), leaves.length ? h("li", { class: "leaves" }, h("ul", {}, ...leaves.map((k) => h("li", { class: hit(k) ? "" : "context" }, cell(k))))) : null) : null,
      );
    };
    const roots = t.all.filter((c) => !c.bases.some((b) => t.byName.has(b.name)) && live(c));
    const families = roots.filter((c) => (t.kids.get(c.name) ?? []).some(live)).sort((a, b) => size(b) - size(a) || text(a.name, b.name));
    const alone = roots.filter((c) => !families.includes(c)).sort((a, b) => text(a.name, b.name));
    box.replaceChildren(
      h("ul", { class: "families" }, ...families.map((c) => branch(c, true))),
      ...(alone.length ? [h("h2", { class: "block-title" }, families.length ? "Classes with no base or derived class" : "Classes"), h("ul", { class: "families alone" }, h("li", { class: "leaves large" }, h("ul", {}, ...alone.map((c) => h("li", {}, cell(c))))))] : []),
    );
  };
  const input = h("input", { type: "search", placeholder: "Filter classes", spellcheck: "false", value: state.q });
  input.addEventListener("input", () => {
    state.q = input.value.trim();
    fill();
  });
  fill();
  return {
    title: "Classes",
    node: h(
      "div",
      { class: "page classes-page" },
      lead("Classes", `${num(t.all.length)} C++ classes left a virtual table and type information in firmwareExe. ${num(t.all.filter(own).length)} belong to the printer software, the rest to libraries linked into it.`),
      h(
        "div",
        { class: "toolbar" },
        field("Filter classes", input),
        chips("Origin", [{ id: "own", text: "Printer software" }, { id: "all", text: "With libraries" }], state.scope, (v) => {
          state.scope = v;
          fill();
        }),
        chips("Layout", [{ id: "families", text: "Families" }, { id: "table", text: "Table" }], state.view, (v) => {
          state.view = v;
          fill();
        }),
        count,
      ),
      legend,
      box,
    ),
  };
}

// ---------- one class ----------

let mapScene: { scene: Scene; plan: Floorplan } | undefined;

export async function classPage(params: string[]): Promise<View> {
  const [t, fw, libraries, graph, index] = await Promise.all([loadTree(), loadFirmware(), loadLibraries(), loadGraph().catch(() => null), loadIndex()]);
  const c = t.byName.get(params[1] ?? "");
  if (!c) throw new NotFound(`There is no class named "${params[1] ?? ""}".`);
  const module = fw.modules.find((m) => m.id === c.module);
  const color = GROUP_COLOR[module?.group ?? "library"];
  const mine = fw.byClass.get(c.name) ?? [];
  const bytes = mine.reduce((a, i) => a + fw.size[i], 0);
  const matched = mine.filter((i) => isMatched(fw.status[i]));
  const sum = (level: number): number => mine.reduce((a, i) => a + (fw.status[i] === level ? fw.size[i] : 0), 0);

  const chain: ClassInfo[] = [];
  for (let b = c.bases[0] && t.byName.get(c.bases[0].name); b && !chain.includes(b); b = b.bases[0] && t.byName.get(b.bases[0].name)) chain.unshift(b);
  const kids = t.kids.get(c.name) ?? [];
  const cites = new Set(mine);
  const inGraph = !!graph && connected(graph).nodes.some((n) => n.id.startsWith("f:") && cites.has(Number(n.id.slice(2))));
  const machines = new Map<string, number>();
  if (graph)
    for (const l of graph.links) {
      if (l.kind !== "models" || !cites.has(Number(graph.nodes[l.to].id.slice(2)))) continue;
      const id = graph.nodes[l.from].id.slice(2);
      machines.set(id, (machines.get(id) ?? 0) + 1);
    }

  // ---------- inheritance ----------

  const node = (x: ClassInfo, here = false): HTMLElement => (here ? h("strong", {}, h("code", {}, breakable(short(x.name)))) : h("a", { href: href(x.name) }, h("code", {}, breakable(short(x.name)))));
  let line: HTMLElement = h("ul", {}, h("li", {}, node(c, true), kids.length ? kidList(kids, node) : null));
  for (const b of [...chain].reverse()) line = h("ul", {}, h("li", {}, node(b), line));
  const others = c.bases.slice(1);

  // ---------- virtual table ----------

  const base = t.byName.get(c.bases[0]?.name ?? "");
  const definer = (name: string): string => {
    const b = bareName(name);
    const cut = b.lastIndexOf("::");
    return cut > 0 ? b.slice(0, cut) : "";
  };
  const slots = c.vtable?.slots ?? [];
  let kept = 0;
  const vrows = slots.map((slot, i) => {
    const from = definer(slot.name);
    const inherited = !!from && from !== c.name && plain(from) !== plain(c.name);
    const isOwn = !inherited && !!slot.name;
    const known = base?.vtable?.slots.length ?? 0;
    if (inherited) kept++;
    const f = fw.byVa.get(slot.target);
    const label = h("code", {}, breakable(slot.name ? bareName(slot.name) : "Pure virtual or unnamed"));
    return h(
      "tr",
      { class: inherited ? "inherited" : "" },
      h("td", { class: "numeric" }, num(i)),
      h("td", {}, f === undefined ? label : h("a", { href: `#/fn/${hex(slot.target)}` }, label)),
      h("td", {}, inherited ? h("span", {}, "From ", t.byName.has(from) ? h("a", { href: href(from) }, short(from)) : short(from)) : isOwn && i < known ? `Replaces ${short(base?.name ?? "")}` : isOwn && base && !known ? "Own version" : slot.name ? "New here" : ""),
    );
  });

  const pageNode = h(
    "article",
    { class: "page class-page", style: `--c:${color}` },
    trail(["Classes", "#/classes"], ...(module ? [[module.label, `#/block/${module.id}`] as [string, string]] : [])),
    h(
      "header",
      { class: "lead" },
      h("h1", { class: "code-title" }, breakable(short(c.name))),
      short(c.name) === plain(c.name) ? null : h("p", { class: "fullname" }, h("code", {}, breakable(plain(c.name)))),
      h("p", { class: "facts" }, h("span", {}, swatch(color), module?.label ?? c.module), h("span", {}, plural(mine.length, "function")), h("span", {}, `${num(bytes)} bytes`), h("span", {}, plural(slots.length, "virtual function")), inGraph ? h("a", { href: `#/graph?class=${encodeURIComponent(c.name)}` }, icon("protocol"), "View in graph") : null),
    ),
    h(
      "div",
      { class: "class-top" },
      pinout(c),
      h(
        "aside",
        { class: "class-side" },
        mine.length ? minimap(fw, libraries, new Set(mine), module ? `#/block/${module.id}/${encodeURIComponent(c.name)}` : "#/") : h("p", { class: "note" }, "The function table lists no functions for this class."),
        mine.length ? h("div", { class: "verdict-line" }, levels(sum(0), sum(1), bytes, "#4fd6a0"), h("span", {}, `${num(matched.length)} of ${num(mine.length)} functions match, ${percent(sum(0) + sum(1), bytes)} of the bytes`)) : null,
        h("h2", {}, "Inheritance"),
        h("div", { class: "tree" }, line),
        others.length ? h("p", { class: "note" }, "Also derives from ", ...others.flatMap((b, i) => [i ? ", " : "", t.byName.has(b.name) ? h("a", { href: href(b.name) }, h("code", {}, short(b.name))) : h("code", {}, short(b.name)), b.virtual ? " (virtual)" : ` at offset ${b.offset}`]), ".") : null,
        machines.size
          ? h(
              "div",
              {},
              h("h2", {}, "In state machines"),
              h("ul", { class: "links" }, ...[...machines].sort((a, b) => b[1] - a[1]).slice(0, 14).map(([id, n]) => h("li", {}, h("a", { href: `#/m/${id}` }, index.machines.find((m) => m.id === id)?.title ?? id), h("small", {}, ` cites ${plural(n, "function")}`)))),
            )
          : null,
      ),
    ),
    slots.length
      ? h(
          "section",
          { class: "part" },
          h("h2", { class: "block-title" }, "Virtual table"),
          h("p", { class: "note" }, `${plural(slots.length, "entry", "entries")} at `, h("code", {}, hex(c.vtable?.va ?? 0)), kept ? `, ${num(kept)} of them inherited unchanged.` : "."),
          h("div", { class: "scroll-x", tabindex: 0, role: "region", "aria-label": "Virtual table" }, h("table", { class: "rows vtable", "aria-label": "Virtual table" }, h("thead", {}, h("tr", {}, h("th", { scope: "col", class: "numeric" }, "Slot"), h("th", { scope: "col" }, "Function"), h("th", { scope: "col" }, "Origin"))), h("tbody", {}, ...vrows))),
        )
      : null,
    mine.length
      ? h(
          "section",
          { class: "part" },
          h("h2", { class: "block-title" }, "Functions"),
          foldTable(mine, fw),
        )
      : null,
  );
  return { title: short(c.name), node: pageNode };
}

function kidList(kids: ClassInfo[], node: (c: ClassInfo) => HTMLElement): HTMLElement {
  const LIMIT = 12;
  const box = h("ul", {}, ...kids.slice(0, LIMIT).map((k) => h("li", {}, node(k))));
  if (kids.length > LIMIT) {
    const more = h("li", {}, h("button", { type: "button", class: "textlink", onclick: () => more.replaceWith(...kids.slice(LIMIT).map((k) => h("li", {}, node(k)))) }, `${num(kids.length - LIMIT)} more derived classes`));
    box.append(more);
  }
  return box;
}

function foldTable(list: number[], fw: Firmware): HTMLElement {
  const LIMIT = 40;
  const row = (i: number): HTMLElement => h("tr", {}, h("td", {}, h("a", { href: `#/fn/${hex(fw.va[i])}` }, h("code", {}, breakable(bareName(fw.name[i]))))), h("td", { class: "numeric" }, num(fw.size[i])), h("td", {}, statusTag(fw.status[i])));
  const sorted = [...list].sort((a, b) => fw.size[b] - fw.size[a]);
  const body = h("tbody", {}, ...sorted.slice(0, LIMIT).map(row));
  const more = sorted.length > LIMIT ? h("button", { type: "button", class: "btn", onclick: () => { body.append(...sorted.slice(LIMIT).map(row)); more?.remove(); } }, `Show ${num(sorted.length - LIMIT)} more`) : null;
  return h("div", {}, h("div", { class: "scroll-x", tabindex: 0, role: "region", "aria-label": "Functions of the class" }, h("table", { class: "rows", "aria-label": "Functions of the class" }, h("thead", {}, h("tr", {}, h("th", { scope: "col" }, "Name"), h("th", { scope: "col", class: "numeric" }, "Bytes"), h("th", { scope: "col" }, "Status"))), body)), more);
}

/** The class as a packaged part: slots are inputs on the left, signals outputs on the right. */
function pinout(c: ClassInfo): HTMLElement {
  const LIMIT = 22;
  const call = (text: string): HTMLElement => {
    const cut = text.indexOf("(");
    return h("code", { title: text }, h("b", {}, text.slice(0, cut < 0 ? undefined : cut)), cut < 0 ? null : breakable(text.slice(cut).replaceAll("std::string", "string")));
  };
  const side = (name: string, list: string[], from: number, note: string): HTMLElement => {
    const box = h("ol", { class: `pins ${name}` });
    const pin = (text: string, i: number): HTMLElement => h("li", {}, h("i", { "aria-hidden": "true" }, String(from + i)), call(text));
    const fill = (n: number): void => {
      box.replaceChildren(...list.slice(0, n).map(pin));
      if (list.length > n) box.append(h("li", { class: "rest" }, h("button", { type: "button", class: "textlink", onclick: () => fill(list.length) }, `Show ${num(list.length - n)} more`)));
    };
    fill(LIMIT);
    return h("div", { class: `pin-side ${name}` }, h("h2", {}, note), list.length ? box : h("p", { class: "note" }, "None"));
  };
  if (!c.signals.length && !c.slots.length)
    return h("div", { class: "package blank" }, h("div", { class: "body" }, h("strong", {}, breakable(short(c.name).split("::").pop() as string)), h("p", {}, "This class has no Qt signals or slots.")));
  return h(
    "div",
    { class: "package" },
    side("in", c.slots, 1, `${plural(c.slots.length, "slot")} in`),
    h("div", { class: "body", "aria-hidden": "true" }, h("strong", {}, short(c.name).split("::").pop() as string)),
    side("out", c.signals, c.slots.length + 1, `${plural(c.signals.length, "signal")} out`),
  );
}

/** Small chip map with the functions of one class lit. */
function minimap(fw: Firmware, libraries: Parameters<typeof plan>[1], lit: Set<number>, link: string): HTMLElement {
  if (!mapScene) {
    const p = plan(fw, libraries, 1.5);
    mapScene = { plan: p, scene: buildScene(fw, p) };
  }
  const { scene, plan: p } = mapScene;
  const W = 840;
  const H = Math.round((W * p.die.h) / p.die.w);
  const canvas = h("canvas", { width: W, height: H, role: "img", "aria-label": "Place of this class on the chip" });
  const ctx = canvas.getContext("2d") as CanvasRenderingContext2D;
  const k = W / p.die.w;
  paint(ctx, scene, { x: p.die.x + p.die.w / 2, y: p.die.y + p.die.h / 2, k }, W, H, (i) => scene.colors[i * 4 + 3] !== KIND.die);
  // The class again on top, at least three pixels wide so that small cells can be seen.
  ctx.fillStyle = "#f2bd4b";
  for (const i of lit) {
    const r = cellRect(p, i);
    ctx.fillRect((r.x - p.die.x) * k, (r.y - p.die.y) * k, Math.max(3, r.w * k), Math.max(3, r.h * k));
  }
  return h("a", { class: "minimap", href: link }, canvas, h("span", {}, "Show on the chip", icon("right")));
}
