import { createRequire } from "node:module";
import type { Machine, State } from "./schema";

// Colors of DESIGN.md. The SVG carries its own background so it reads the same on any page.
export const THEME = {
  bg: "#1a0d14",
  panel: "#2a1620",
  panelHi: "#3b2130",
  trace: "#5c394b",
  wire: "#8d7a80",
  ink: "#fbeef0",
  muted: "#cfb0ba",
};

const SLICE_COLOR: Record<string, string> = {
  boot: "#c98f52",
  mcu: "#c98f52",
  printer: "#f58a4c",
  ui: "#f0689e",
  cloud: "#5fb4f0",
  network: "#5fb4f0",
};
/** Module color of a slice; the root machine belongs to none and stays in ink. */
export const sliceColor = (slice: string): string => SLICE_COLOR[slice] ?? THEME.ink;

const DISPLAY = "'Anybody Variable',Anybody,'Instrument Sans Variable','Segoe UI',system-ui,'Helvetica Neue',Arial,sans-serif";
const SANS = "'Instrument Sans Variable','Instrument Sans','Segoe UI',system-ui,-apple-system,'Helvetica Neue',Arial,sans-serif";
const MONO = "'Martian Mono Variable','Martian Mono',ui-monospace,'SF Mono',Menlo,Consolas,monospace";

export const esc = (s: string): string =>
  s.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;").replace(/"/g, "&quot;");

const clip = (s: string, n: number): string => (s.length > n ? `${s.slice(0, n - 1)}…` : s);
const sansW = (s: string, px: number): number => s.length * px * 0.55;
const monoW = (s: string, px: number): number => s.length * px * 0.62;

type Pt = { x: number; y: number };

const f1 = (n: number): string => String(Math.round(n * 10) / 10);

/** A route with its corners cut at 45 degrees, like a metal trace. */
export function tracePath(pts: Pt[], cut: number): string {
  let d = `M${f1(pts[0].x)},${f1(pts[0].y)}`;
  for (let i = 1; i < pts.length - 1; i++) {
    const p = pts[i];
    const a = pts[i - 1];
    const b = pts[i + 1];
    const la = Math.hypot(p.x - a.x, p.y - a.y);
    const lb = Math.hypot(b.x - p.x, b.y - p.y);
    const k = Math.min(cut, la / 2, lb / 2);
    if (k < 0.5) d += ` L${f1(p.x)},${f1(p.y)}`;
    else d += ` L${f1(p.x + ((a.x - p.x) * k) / la)},${f1(p.y + ((a.y - p.y) * k) / la)} L${f1(p.x + ((b.x - p.x) * k) / lb)},${f1(p.y + ((b.y - p.y) * k) / lb)}`;
  }
  const last = pts[pts.length - 1];
  return `${d} L${f1(last.x)},${f1(last.y)}`;
}

// A cell outline: a rectangle with its top left corner cut off.
const cell = (x: number, y: number, w: number, h: number, cut: number): string => `M${f1(x + cut)},${f1(y)} H${f1(x + w)} V${f1(y + h)} H${f1(x)} V${f1(y + cut)} Z`;

export function edgeLabel(m: Machine, i: number): string[] {
  const t = m.transitions[i];
  const lines: string[] = [];
  if (t.event) lines.push(clip(t.event, 30));
  if (t.guard) lines.push(`[${clip(t.guard, 34)}]`);
  const acts = [...(t.actions ?? []), ...(t.returns ? [`return ${t.returns}`] : [])];
  if (acts.length) lines.push(`/ ${clip(acts[0], acts.length > 1 ? 30 : 32)}${acts.length > 1 ? " …" : ""}`);
  return lines;
}

/** Transitions that end where they start. They are listed inside the state instead of drawn as loops. */
function stayingIn(m: Machine): Map<string, number[]> {
  const out = new Map<string, number[]>();
  m.transitions.forEach((t, i) => {
    if (t.from !== t.to) return;
    const id = t.from === "*" ? "__any" : t.from;
    out.set(id, [...(out.get(id) ?? []), i]);
  });
  return out;
}

const STAY_H = 17;
// One line per staying transition: the event in the text face, the rest in the data face.
function stayLine(m: Machine, i: number): { event: string; rest: string; width: number } {
  const t = m.transitions[i];
  const event = t.event ? clip(t.event, 30) : "";
  const rest = edgeLabel(m, i)
    .slice(t.event ? 1 : 0)
    .join(" ");
  return { event, rest, width: sansW(event, 11.5) + (event && rest ? 7 : 0) + monoW(rest, 10) };
}

const KIND_LABEL: Record<string, string> = {
  fsm: "State machine",
  dispatcher: "Dispatcher",
  sequence: "Sequence",
  lifecycle: "Lifecycle",
  protocol: "Protocol",
  flags: "Flags",
};

type ElkNode = { id: string; width: number; height: number; x?: number; y?: number };
type ElkLabel = { text: string; width: number; height: number; x?: number; y?: number; layoutOptions?: Record<string, string> };
type ElkEdge = {
  id: string;
  sources: string[];
  targets: string[];
  labels?: ElkLabel[];
  sections?: { startPoint: Pt; endPoint: Pt; bendPoints?: Pt[] }[];
};

type Elk = { layout(graph: unknown): Promise<unknown> };

// elkjs picks its in-process worker only when `self` is undefined; Bun defines it.
function loadElk(): Elk {
  const g = globalThis as { self?: unknown };
  const saved = g.self;
  try {
    delete g.self;
    const Ctor = createRequire(import.meta.url)("elkjs/lib/elk.bundled.js") as new () => Elk;
    return new Ctor();
  } finally {
    g.self = saved;
  }
}
let elkInstance: Elk | undefined;

/**
 * States in the order a run can reach them: depth first from the initial state, then the ones that only another
 * event can reach. A transition against this order is drawn backwards, so the initial state is always in the first
 * layer.
 */
export function readingOrder(m: Machine): string[] {
  const next = new Map<string, string[]>();
  for (const t of m.transitions) if (t.from !== t.to) next.set(t.from, [...(next.get(t.from) ?? []), t.to]);
  const seen = new Set<string>();
  const order: string[] = [];
  for (const root of [m.initial, ...m.states.map((s) => s.id)]) {
    const done: string[] = [];
    const visit = (id: string): void => {
      seen.add(id);
      for (const to of [...(next.get(id) ?? [])].reverse()) if (!seen.has(to) && to !== "*") visit(to);
      done.push(id);
    };
    if (!seen.has(root)) visit(root);
    order.push(...done.reverse());
  }
  return order;
}

/** Room for a drawing on the machine page of a laptop, used to compare two layouts. */
const SCREEN = { width: 960, height: 660 };

export async function renderSvg(m: Machine): Promise<string> {
  elkInstance ??= loadElk();
  const elk = elkInstance;
  const nodes: ElkNode[] = [{ id: "__init", width: 16, height: 16 }];
  const staying = stayingIn(m);
  const stayBox = (id: string): { width: number; height: number } => {
    const lines = staying.get(id) ?? [];
    return { width: Math.ceil(Math.max(0, ...lines.map((i) => stayLine(m, i).width))) + 28, height: lines.length ? lines.length * STAY_H + 12 : 0 };
  };
  const usesAny = m.transitions.some((t) => t.from === "*");
  if (usesAny) nodes.push({ id: "__any", width: Math.max(84, stayBox("__any").width), height: 30 + stayBox("__any").height });
  const states = new Map(m.states.map((s) => [s.id, s]));
  for (const id of readingOrder(m)) {
    const s = states.get(id) as State;
    const label = clip(s.label, 40);
    const sub = s.machine ? 18 : 0;
    nodes.push({ id: s.id, width: Math.max(s.machine ? 152 : 104, Math.ceil(sansW(label, 13.5)) + 40, stayBox(s.id).width), height: 44 + sub + stayBox(s.id).height });
  }
  const edges: ElkEdge[] = [{ id: "__e_init", sources: ["__init"], targets: [m.initial] }];
  m.transitions.forEach((t, i) => {
    if (t.from === t.to) return;
    const lines = edgeLabel(m, i);
    const e: ElkEdge = { id: `e${i}`, sources: [t.from === "*" ? "__any" : t.from], targets: [t.to] };
    if (lines.length) {
      const w = Math.max(...lines.map((l, k) => (k === 0 && t.event ? sansW(l, 11.5) : monoW(l, 10))));
      e.labels = [
        {
          text: lines.join("\n"),
          width: Math.ceil(w) + 14,
          height: lines.length * 14 + 6,
          layoutOptions: { "elk.edgeLabels.inline": "true" },
        },
      ];
    }
    edges.push(e);
  });
  // A plain chain is wrapped into rows; anything branching keeps its natural layering.
  const chain = m.states.length > 9 && m.transitions.length <= m.states.length + 1;
  type Arranged = { width: number; height: number; children: ElkNode[]; edges: ElkEdge[] };
  const arrange = async (direction: "DOWN" | "RIGHT"): Promise<Arranged> =>
    (await elk.layout({
      id: "root",
      layoutOptions: {
        "elk.algorithm": "layered",
        "elk.direction": direction,
        "elk.layered.cycleBreaking.strategy": "MODEL_ORDER",
        "elk.edgeRouting": "ORTHOGONAL",
        "elk.layered.spacing.nodeNodeBetweenLayers": "28",
        "elk.layered.wrapping.strategy": chain ? "MULTI_EDGE" : "OFF",
        "elk.layered.wrapping.additionalEdgeSpacing": "18",
        "elk.aspectRatio": "1.5",
        "elk.spacing.nodeNode": "30",
        "elk.spacing.edgeNode": "22",
        "elk.spacing.edgeEdge": "14",
        "elk.spacing.edgeLabel": "6",
        "elk.layered.spacing.edgeNodeBetweenLayers": "22",
        "elk.layered.spacing.edgeEdgeBetweenLayers": "14",
        "elk.layered.nodePlacement.strategy": "NETWORK_SIMPLEX",
        "elk.layered.thoroughness": "12",
        "elk.padding": "[top=24,left=24,bottom=24,right=24]",
      },
      children: structuredClone(nodes),
      edges: structuredClone(edges),
    })) as Arranged;
  let graph = await arrange("DOWN");
  // Many transitions between the same two states make a very wide drawing. Sideways, their texts stand below each other.
  if (graph.width > 2 * graph.height) {
    const side = await arrange("RIGHT");
    if (Math.max(side.width / SCREEN.width, side.height / SCREEN.height) < Math.max(graph.width / SCREEN.width, graph.height / SCREEN.height)) graph = side;
  }

  const headH = 82;
  const W = Math.max(Math.ceil(graph.width), 520);
  const H = Math.ceil(graph.height) + headH;
  const ox = (W - graph.width) / 2;
  const T = THEME;
  const color = sliceColor(m.subsystem);
  const count = (n: number, one: string): string => `${n} ${one}${n === 1 ? "" : "s"}`;
  const out: string[] = [];
  out.push(
    `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 ${W} ${H}" width="${W}" height="${H}" role="img" aria-labelledby="t d" data-machine="${esc(m.id)}" data-body="0 ${headH} ${W} ${H - headH}">`,
    `<title id="t">${esc(m.title)}</title><desc id="d">${esc(m.summary)}</desc>`,
    `<style>
svg{text-rendering:geometricPrecision}
.fa-bg{fill:${T.bg}}
.fa-title{font:750 21px ${DISPLAY};font-stretch:112%;fill:${T.ink}}
.fa-sub{font:500 12px ${SANS};fill:${T.muted}}
.fa-rule{stroke:${color};stroke-width:1}
.fa-state path{fill:${T.panel};stroke:${T.wire};stroke-width:1}
.fa-state text{font:500 13.5px ${SANS};fill:${T.ink}}
.fa-state .fa-child{font:400 11px ${SANS};fill:${T.muted}}
.fa-state.fa-initial path{stroke:${color};stroke-width:1.6}
.fa-state.fa-final .fa-inner{fill:none;stroke-width:1}
.fa-state.fa-choice path{stroke-dasharray:5 3}
.fa-state.fa-sub-machine path{fill:${T.panelHi}}
.fa-any path{fill:none;stroke:${T.wire};stroke-dasharray:3 3}
.fa-any text{font:500 12px ${SANS};fill:${T.muted}}
.fa-dot{fill:${color}}
.fa-edge path{fill:none;stroke:${T.wire};stroke-width:1.3}
.fa-edge .fa-hit{stroke:transparent;stroke-width:12}
.fa-stay .fa-hit{fill:transparent;stroke:none}
.fa-split{stroke:${T.trace};stroke-width:1}
.fa-edge .fa-lbg{fill:${T.bg}}
.fa-edge .fa-ev{font:600 11.5px ${SANS};fill:${T.ink}}
.fa-edge .fa-gd,.fa-edge .fa-ac{font:400 10px ${MONO};font-stretch:75%;fill:${T.muted}}
.fa-head{fill:${T.wire}}
</style>`,
    `<defs><marker id="fa-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse"><path class="fa-head" d="M0,0 L10,5 L0,10 z"/></marker></defs>`,
    `<path class="fa-bg" d="${cell(0, 0, W, H, 16)}"/>`,
    `<g class="fa-header"><text class="fa-title" x="24" y="38">${esc(clip(m.title, Math.floor((W - 48) / 13.5)))}</text>`,
    `<text class="fa-sub" x="24" y="58">${esc(`${KIND_LABEL[m.kind]}, level ${m.level}, ${m.subsystem}: ${count(m.states.length, "state")}, ${count(m.transitions.length, "transition")}`)}</text>`,
    `<line class="fa-rule" x1="24" y1="${headH - 10}" x2="${W - 24}" y2="${headH - 10}"/></g>`,
    `<g class="fa-body" transform="translate(${ox.toFixed(1)},${headH})">`,
  );
  // Edges below nodes.
  for (const e of graph.edges) {
    const sec = e.sections?.[0];
    if (!sec) continue;
    const d = tracePath([sec.startPoint, ...(sec.bendPoints ?? []), sec.endPoint], 9);
    const idx = e.id.startsWith("e") ? e.id.slice(1) : "";
    out.push(`<g class="fa-edge" ${idx ? `data-edge="${idx}"` : `data-init="1"`}>`);
    out.push(`<path class="fa-line" d="${d}" marker-end="url(#fa-arrow)"/><path class="fa-hit" d="${d}"/>`);
    const l = e.labels?.[0];
    if (l && l.x !== undefined && l.y !== undefined) {
      const lx = l.x;
      const ly = l.y;
      const t = m.transitions[Number(idx)];
      out.push(`<rect class="fa-lbg" x="${f1(lx)}" y="${f1(ly)}" width="${l.width}" height="${l.height}"/>`);
      l.text.split("\n").forEach((line, k) => {
        const cls = k === 0 && t.event ? "fa-ev" : line.startsWith("/") ? "fa-ac" : "fa-gd";
        out.push(`<text class="${cls}" x="${f1(lx + l.width / 2)}" y="${f1(ly + 14 + k * 14)}" text-anchor="middle">${esc(line)}</text>`);
      });
    }
    out.push("</g>");
  }
  const stays = (id: string, x: number, top: number, width: number): void => {
    const lines = staying.get(id) ?? [];
    if (lines.length) out.push(`<line class="fa-split" x1="${f1(x)}" y1="${f1(top)}" x2="${f1(x + width)}" y2="${f1(top)}"/>`);
    lines.forEach((i, k) => {
      const { event, rest } = stayLine(m, i);
      const y = top + 6 + k * STAY_H;
      const parts = [event && `<tspan class="fa-ev">${esc(event)}</tspan>`, rest && `<tspan class="fa-gd"${event ? ' dx="7"' : ""}>${esc(rest)}</tspan>`].filter(Boolean).join("");
      out.push(`<g class="fa-edge fa-stay" data-edge="${i}"><rect class="fa-hit" x="${f1(x + 4)}" y="${f1(y)}" width="${f1(width - 8)}" height="${STAY_H}"/><text x="${f1(x + 14)}" y="${f1(y + 12.5)}">${parts}</text></g>`);
    });
  };
  for (const n of graph.children) {
    const x = n.x ?? 0;
    const y = n.y ?? 0;
    const middle = f1(x + n.width / 2);
    if (n.id === "__init") {
      out.push(`<rect class="fa-dot" x="${f1(x + 3)}" y="${f1(y + 3)}" width="10" height="10"/>`);
      continue;
    }
    if (n.id === "__any") {
      out.push(`<g class="fa-any"><path d="${cell(x, y, n.width, n.height, 8)}"/><text x="${middle}" y="${f1(y + 19)}" text-anchor="middle">any state</text></g>`);
      stays("__any", x, y + 30, n.width);
      continue;
    }
    const s = states.get(n.id);
    if (!s) continue;
    const cls = ["fa-state"];
    if (s.id === m.initial) cls.push("fa-initial");
    if (s.kind === "final") cls.push("fa-final");
    if (s.kind === "choice") cls.push("fa-choice");
    if (s.machine) cls.push("fa-sub-machine");
    out.push(`<g class="${cls.join(" ")}" data-state="${esc(s.id)}"${s.machine ? ` data-child="${esc(s.machine)}"` : ""}>`);
    out.push(`<path d="${cell(x, y, n.width, n.height, 10)}"/>`);
    if (s.kind === "final") out.push(`<path class="fa-inner" d="${cell(x + 3.5, y + 3.5, n.width - 7, n.height - 7, 8.5)}"/>`);
    out.push(`<text x="${middle}" y="${f1(y + 27)}" text-anchor="middle">${esc(clip(s.label, 40))}</text>`);
    if (s.machine) out.push(`<text class="fa-child" x="${middle}" y="${f1(y + 46)}" text-anchor="middle">has its own machine</text>`);
    out.push("</g>");
    stays(s.id, x, y + 44 + (s.machine ? 18 : 0), n.width);
  }
  out.push("</g></svg>");
  return `${out.join("\n")}\n`;
}
