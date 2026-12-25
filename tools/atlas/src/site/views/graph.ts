import type { Graph } from "../../contract";
import { type Firmware, GROUP_COLOR, SLICE_COLOR, SLICE_LABEL, bareName, connected, loadFirmware, loadGraph, shortName } from "../data";
import { easeOut, flight } from "../die/camera";
import type { Camera } from "../die/gl";
import { breakable, h, hex, icon, num, onResize, plural, reducedMotion, toast } from "../dom";
import { type View, button, empty, field, iconButton, lead, swatch } from "../ui";

// Machines and the functions they cite, laid out like a board: machines are packages, functions are small
// parts beside them, and connections run as traces at right angles and 45 degrees.

type Kind = Graph["links"][number]["kind"];
type Net = {
  n: number;
  x: Float32Array;
  y: Float32Array;
  /** Half the side of the square. */
  r: Float32Array;
  color: string[];
  isMachine: boolean[];
  near: Map<number, number[]>;
  box: { x: number; y: number; w: number; h: number };
  regions: { slice: string; x: number; y: number; up: boolean }[];
};
const LINK: Record<Kind, { text: string; color: string; note: string }> = {
  parent: { text: "Contains", color: "#f2bd4b", note: "A machine and the smaller machines inside it" },
  state: { text: "Opens", color: "#fbeef0", note: "A state that is a machine of its own" },
  models: { text: "Cites", color: "#cfb0ba", note: "A machine and the functions it was read from" },
  calls: { text: "Calls", color: "#8f6277", note: "A function that calls another" },
};
const SLICES = ["boot", "mcu", "printer", "ui", "network", "cloud"];

let net: Net | undefined;

/** Force layout with a fixed seed: the same data always gives the same picture. */
async function layout(g: Graph, fw: Firmware, live: () => boolean): Promise<Net | null> {
  const n = g.nodes.length;
  const x = new Float32Array(n);
  const y = new Float32Array(n);
  const vx = new Float32Array(n);
  const vy = new Float32Array(n);
  const r = new Float32Array(n);
  const isMachine = g.nodes.map((v) => v.kind !== "function");
  let seed = 7;
  const rand = (): number => {
    seed = (seed * 1103515245 + 12345) & 0x7fffffff;
    return seed / 0x7fffffff;
  };
  const near = new Map<number, number[]>();
  const join = (a: number, b: number): void => {
    const l = near.get(a);
    if (l) l.push(b);
    else near.set(a, [b]);
  };
  const degree = new Uint16Array(n);
  g.links.forEach((l, i) => {
    join(l.from, i);
    join(l.to, i);
    degree[l.from]++;
    degree[l.to]++;
  });
  const cited = new Uint16Array(n);
  for (const l of g.links) if (l.kind === "models") cited[l.from]++;
  const group = (m: string): string => GROUP_COLOR[fw.modules.find((v) => v.id === m)?.group ?? "library"];
  const color = g.nodes.map((v, i) => (isMachine[i] ? (SLICE_COLOR[v.slice] ?? "#f2bd4b") : group(v.slice)));
  // Slices start on a ring, in boot order, and each function starts beside a machine or function it belongs to.
  for (let i = 0; i < n; i++) {
    if (!isMachine[i]) continue;
    const at = SLICES.indexOf(g.nodes[i].slice);
    const a = (at / SLICES.length) * Math.PI * 2 - Math.PI * 0.75;
    const R = at < 0 ? 0 : 900;
    x[i] = Math.cos(a) * R * 1.5 + (rand() - 0.5) * 420;
    y[i] = Math.sin(a) * R + (rand() - 0.5) * 420;
    r[i] = 15 + Math.sqrt(cited[i]) * 3.2;
  }
  const placed = isMachine.slice();
  for (let round = 0; round < 12; round++)
    for (const l of g.links) {
      const [a, b] = placed[l.from] && !placed[l.to] ? [l.from, l.to] : placed[l.to] && !placed[l.from] ? [l.to, l.from] : [-1, -1];
      if (a < 0) continue;
      const t = rand() * Math.PI * 2;
      x[b] = x[a] + Math.cos(t) * (30 + rand() * 60);
      y[b] = y[a] + Math.sin(t) * (30 + rand() * 60);
      placed[b] = true;
    }
  for (let i = 0; i < n; i++) {
    if (isMachine[i]) continue;
    if (!placed[i]) {
      x[i] = (rand() - 0.5) * 2600;
      y[i] = (rand() - 0.5) * 1800;
    }
    r[i] = 3 + Math.min(4, Math.sqrt(degree[i]) * 0.7);
  }
  const REST: Record<Kind, number> = { parent: 170, state: 130, models: 46, calls: 30 };
  const PULL: Record<Kind, number> = { parent: 0.05, state: 0.06, models: 0.14, calls: 0.11 };
  const CELL = 64;
  const STEPS = 260;
  const machines = g.nodes.map((_, i) => i).filter((i) => isMachine[i]);
  let clock = performance.now();
  for (let step = 0; step < STEPS; step++) {
    const heat = 1 - step / STEPS;
    for (const l of g.links) {
      const dx = x[l.to] - x[l.from];
      const dy = y[l.to] - y[l.from];
      const d = Math.hypot(dx, dy) || 1;
      const busy = l.kind === "calls" || l.kind === "models" ? 1 / Math.sqrt(Math.min(degree[l.from], degree[l.to])) : 1;
      const f = ((d - REST[l.kind] - r[l.from] - r[l.to]) / d) * PULL[l.kind] * busy;
      const wa = isMachine[l.from] && !isMachine[l.to] ? 0.06 : isMachine[l.to] && !isMachine[l.from] ? 0.94 : 0.5;
      vx[l.from] += dx * f * wa;
      vy[l.from] += dy * f * wa;
      vx[l.to] -= dx * f * (1 - wa);
      vy[l.to] -= dy * f * (1 - wa);
    }
    // Machines push each other apart at any distance, everything else only its neighbours.
    for (let i = 0; i < machines.length; i++)
      for (let j = i + 1; j < machines.length; j++) {
        const a = machines[i];
        const b = machines[j];
        const dx = x[b] - x[a] || 0.1;
        const dy = y[b] - y[a] || 0.1;
        const d2 = dx * dx + dy * dy + 400;
        const push = ((r[a] + 30) * (r[b] + 30) * (g.nodes[a].slice === g.nodes[b].slice ? 2.4 : 5)) / d2;
        vx[a] -= dx * push * 0.12;
        vy[a] -= dy * push * 0.12;
        vx[b] += dx * push * 0.12;
        vy[b] += dy * push * 0.12;
      }
    const grid = new Map<number, number[]>();
    for (let i = 0; i < n; i++) {
      const key = Math.floor(x[i] / CELL) * 4096 + Math.floor(y[i] / CELL);
      const c = grid.get(key);
      if (c) c.push(i);
      else grid.set(key, [i]);
    }
    for (const [key, list] of grid)
      for (const step of [0, 1, 4096, 4097, 4095]) {
        const other = step ? grid.get(key + step) : list;
        if (!other) continue;
        for (let p = 0; p < list.length; p++)
          for (let q = step ? 0 : p + 1; q < other.length; q++) {
            const a = list[p];
            const b = other[q];
            const dx = x[b] - x[a] || (rand() - 0.5) * 0.1;
            const dy = y[b] - y[a] || (rand() - 0.5) * 0.1;
            const d = Math.hypot(dx, dy) || 0.1;
            const want = r[a] + r[b] + (isMachine[a] || isMachine[b] ? 14 : 8);
            const f = (d < want ? ((want - d) / d) * 0.45 : 0) + 26 / (d * d + 60);
            const ma = isMachine[a] && !isMachine[b] ? 0.1 : isMachine[b] && !isMachine[a] ? 0.9 : 0.5;
            vx[a] -= dx * f * ma;
            vy[a] -= dy * f * ma;
            vx[b] += dx * f * (1 - ma);
            vy[b] += dy * f * (1 - ma);
          }
      }
    const cap = 6 + heat * 40;
    for (let i = 0; i < n; i++) {
      vx[i] -= x[i] * 0.0012;
      vy[i] -= y[i] * 0.0022;
      const v = Math.hypot(vx[i], vy[i]);
      const k = v > cap ? cap / v : 1;
      x[i] += vx[i] * k;
      y[i] += vy[i] * k;
      vx[i] *= 0.55;
      vy[i] *= 0.55;
    }
    if (performance.now() - clock > 24) {
      await new Promise((done) => setTimeout(done));
      if (!live()) return null;
      clock = performance.now();
    }
  }
  let [x0, y0, x1, y1] = [Infinity, Infinity, -Infinity, -Infinity];
  for (let i = 0; i < n; i++) {
    x0 = Math.min(x0, x[i] - r[i]);
    y0 = Math.min(y0, y[i] - r[i]);
    x1 = Math.max(x1, x[i] + r[i]);
    y1 = Math.max(y1, y[i] + r[i]);
  }
  const regions = SLICES.map((slice) => {
    const list = machines.filter((i) => g.nodes[i].slice === slice);
    const mean = list.reduce((a, i) => a + x[i], 0) / list.length;
    const high = Math.min(...list.map((i) => y[i] - r[i]));
    const low = Math.max(...list.map((i) => y[i] + r[i]));
    // The name goes on the side that faces away from the middle of the board.
    const up = (high + low) / 2 < 0;
    return { slice, x: mean, y: up ? high : low, up };
  }).filter((v) => Number.isFinite(v.x));
  return { n, x, y, r, color, isMachine, near, regions, box: { x: x0, y: y0, w: x1 - x0, h: y1 - y0 } };
}

const relation = (kind: Kind, out: boolean): string => ({ parent: out ? "Contains" : "Part of", state: out ? "Opens" : "Opened by", models: out ? "Cites" : "Cited by", calls: out ? "Calls" : "Called by" })[kind];

/** Links of a shortest path between two nodes, or none. `near` lists the links of each node. */
export function shortest(g: Graph, near: Map<number, number[]>, from: number, to: number, usable: (link: number) => boolean, forward: boolean): number[] {
  const came = new Map<number, number>([[from, -1]]);
  const queue = [from];
  for (const i of queue) {
    if (i === to) break;
    for (const li of near.get(i) ?? []) {
      const l = g.links[li];
      if (!usable(li) || (forward && l.from !== i)) continue;
      const next = l.from === i ? l.to : l.from;
      if (came.has(next)) continue;
      came.set(next, li);
      queue.push(next);
    }
  }
  const out: number[] = [];
  for (let i = to, li = came.get(i); li !== undefined && li >= 0; li = came.get(i)) {
    out.unshift(li);
    i = g.links[li].from === i ? g.links[li].to : g.links[li].from;
  }
  return out;
}

export async function graph(_params: string[], query: URLSearchParams): Promise<View> {
  const [full, fw] = await Promise.all([loadGraph(), loadFirmware()]);
  const g = connected(full);
  if (!g.nodes.length) return { title: "Graph", node: h("div", { class: "page" }, lead("Graph"), empty("No connections yet", "The graph is built from the machines and the functions they cite.")) };
  let alive = true;
  let picked = -1;
  /** The functions of a class, when a class page led here. */
  let group: { name: string; nodes: number[] } | null = null;
  /** The other end of a path, and the links between the two ends. */
  let target = -1;
  let route: number[] = [];
  let arrows = false;
  let hover = -1;
  let cam: Camera = { x: 0, y: 0, k: 1 };
  let from: Camera | null = null;
  let path: ReturnType<typeof flight> | null = null;
  let begun = 0;
  let lasts = 0;
  let frame = 0;
  const on: Record<Kind, boolean> = { parent: true, state: true, models: true, calls: true };
  let moved = false;

  const fn = (i: number): number => Number(g.nodes[i].id.slice(2));
  const name = (i: number): string => (g.nodes[i].kind === "function" ? bareName(fw.name[fn(i)] ?? g.nodes[i].label) : g.nodes[i].label);
  const hrefOf = (i: number): string => (g.nodes[i].kind === "function" ? `#/fn/${hex(fw.va[fn(i)])}` : `#/m/${g.nodes[i].id.slice(2)}`);

  const canvas = h("canvas");
  const tip = h("div", { class: "die-tip", hidden: true });
  const wait = h("p", { class: "graph-wait", role: "status" }, "Drawing the graph");
  const stage = h("div", { class: "graph-stage", tabindex: 0, role: "application", "aria-label": "Graph of machines and functions. Arrow keys pan, plus and minus zoom, zero shows everything, Enter opens the selected item. The panel beside it lists the same connections." }, canvas, tip, wait);
  const ctx = canvas.getContext("2d") as CanvasRenderingContext2D;
  const panel = h("aside", { class: "graph-panel", "aria-live": "polite", "aria-label": "Selection" });

  // ---------- drawing ----------

  const shown = (l: Graph["links"][number]): boolean => on[l.kind];
  const trace = (x0: number, y0: number, x1: number, y1: number): void => {
    // Straight, then 45 degrees, like a routed trace.
    const dx = x1 - x0;
    const dy = y1 - y0;
    const d = Math.min(Math.abs(dx), Math.abs(dy));
    ctx.moveTo(x0, y0);
    if (Math.abs(dx) > Math.abs(dy)) ctx.lineTo(x0 + Math.sign(dx) * (Math.abs(dx) - d), y0);
    else ctx.lineTo(x0, y0 + Math.sign(dy) * (Math.abs(dy) - d));
    ctx.lineTo(x1, y1);
  };
  const draw = (): void => {
    frame = 0;
    if (!net || !alive) return;
    const W = stage.clientWidth;
    const H = stage.clientHeight;
    const dpr = Math.min(2, devicePixelRatio || 1);
    if (canvas.width !== Math.round(W * dpr) || canvas.height !== Math.round(H * dpr)) {
      canvas.width = Math.round(W * dpr);
      canvas.height = Math.round(H * dpr);
    }
    if (path && from) {
      const t = Math.min(1, (performance.now() - begun) / lasts);
      cam = path.at(easeOut(t));
      if (t < 1) frame = requestAnimationFrame(draw);
      else path = null;
    }
    const { x, y, r, color, isMachine, near } = net;
    const { k } = cam;
    const sx = (i: number): number => (x[i] - cam.x) * k + W / 2;
    const sy = (i: number): number => (y[i] - cam.y) * k + H / 2;
    ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
    ctx.fillStyle = "#11080d";
    ctx.fillRect(0, 0, W, H);
    const focus = picked >= 0 ? picked : hover;
    const lit = new Set<number>(group?.nodes);
    const dim = focus >= 0 || !!group;
    if (target >= 0) {
      lit.add(picked);
      lit.add(target);
      for (const li of route) lit.add(g.links[li].from).add(g.links[li].to);
    } else if (focus >= 0) {
      lit.add(focus);
      for (const li of near.get(focus) ?? []) if (shown(g.links[li])) lit.add(g.links[li].from === focus ? g.links[li].to : g.links[li].from);
    } else if (group) {
      // The machines that cite the class say what its functions are for.
      for (const i of group.nodes) for (const li of near.get(i) ?? []) if (g.links[li].kind === "models" && on.models) lit.add(g.links[li].from);
    }
    const off = (a: number, b: number): boolean => Math.max(a, b) < 0;
    for (const kind of ["calls", "models", "state", "parent"] as const) {
      if (!on[kind]) continue;
      ctx.beginPath();
      for (const l of g.links) {
        if (l.kind !== kind) continue;
        const [ax, ay, bx, by] = [sx(l.from), sy(l.from), sx(l.to), sy(l.to)];
        if (off(ax, bx) || off(ay, by) || Math.min(ax, bx) > W || Math.min(ay, by) > H) continue;
        if (kind === "parent" || kind === "state") trace(ax, ay, bx, by);
        else {
          ctx.moveTo(ax, ay);
          ctx.lineTo(bx, by);
        }
      }
      ctx.strokeStyle = LINK[kind].color;
      ctx.lineWidth = kind === "parent" ? Math.max(1.2, 3 * k) : kind === "state" ? Math.max(1, 1.8 * k) : 1;
      ctx.setLineDash(kind === "state" ? [6, 4] : []);
      ctx.globalAlpha = (kind === "parent" ? 0.62 : kind === "state" ? 0.6 : kind === "models" ? 0.34 : 0.42) * (dim ? 0.35 : 1);
      ctx.stroke();
    }
    ctx.setLineDash([]);
    const strong = target >= 0 ? route : focus >= 0 ? (near.get(focus) ?? []) : (group?.nodes.flatMap((i) => near.get(i) ?? []) ?? []);
    if (dim)
      for (const li of strong) {
        const l = g.links[li];
        if (!shown(l)) continue;
        ctx.beginPath();
        if (l.kind === "parent" || l.kind === "state") trace(sx(l.from), sy(l.from), sx(l.to), sy(l.to));
        else {
          ctx.moveTo(sx(l.from), sy(l.from));
          ctx.lineTo(sx(l.to), sy(l.to));
        }
        ctx.strokeStyle = target >= 0 ? "#f2bd4b" : l.kind === "calls" ? "#fbeef0" : LINK[l.kind].color;
        ctx.globalAlpha = group && focus < 0 ? 0.6 : 0.95;
        ctx.lineWidth = target >= 0 || l.kind === "parent" ? 3 : 1.6;
        ctx.stroke();
      }
    // Functions, one path per color.
    const byColor = new Map<string, number[]>();
    for (let i = 0; i < net.n; i++) {
      if (isMachine[i]) continue;
      const px = sx(i);
      const py = sy(i);
      if (px < -20 || py < -20 || px > W + 20 || py > H + 20) continue;
      const key = `${color[i]}${!dim || lit.has(i) ? "" : "!"}`;
      const l = byColor.get(key);
      if (l) l.push(i);
      else byColor.set(key, [i]);
    }
    for (const [key, list] of byColor) {
      ctx.globalAlpha = key.endsWith("!") ? 0.22 : 1;
      ctx.fillStyle = key.replace("!", "");
      ctx.beginPath();
      for (const i of list) {
        const s = Math.max(1.4, r[i] * k);
        ctx.rect(sx(i) - s, sy(i) - s, s * 2, s * 2);
      }
      ctx.fill();
    }
    for (let i = 0; i < net.n; i++) {
      if (!isMachine[i]) continue;
      const s = Math.max(4, r[i] * k);
      const px = sx(i);
      const py = sy(i);
      if (px + s < 0 || py + s < 0 || px - s > W || py - s > H) continue;
      ctx.globalAlpha = !dim || lit.has(i) ? 1 : 0.3;
      const cut = s * 0.42;
      ctx.beginPath();
      ctx.moveTo(px - s + cut, py - s);
      ctx.lineTo(px + s, py - s);
      ctx.lineTo(px + s, py + s);
      ctx.lineTo(px - s, py + s);
      ctx.lineTo(px - s, py - s + cut);
      ctx.closePath();
      ctx.fillStyle = "#2a1620";
      ctx.fill();
      ctx.lineWidth = Math.max(1.5, 3 * k);
      ctx.strokeStyle = color[i];
      ctx.stroke();
      ctx.fillStyle = color[i];
      const c = s * 0.36;
      ctx.fillRect(px - c, py - c, c * 2, c * 2);
    }
    ctx.globalAlpha = 1;
    // Labels: machines first, larger ones first, and only where nothing is written yet.
    const taken: [number, number, number, number][] = [];
    const put = (text: string, at: number, py: number, size: number, tone: string, force = false): void => {
      const w = ctx.measureText(text).width;
      // The name of a node close to the side stays whole.
      const px = at < 0 || at > W ? at : Math.min(W - w / 2 - 6, Math.max(w / 2 + 6, at));
      const b: [number, number, number, number] = [px - w / 2 - 5, py - size, px + w / 2 + 5, py + 5];
      if (!force && taken.some((t) => b[0] < t[2] && b[2] > t[0] && b[1] < t[3] && b[3] > t[1])) return;
      if (b[2] < 0 || b[0] > W || b[3] < 0 || b[1] > H) return;
      taken.push(b);
      ctx.fillStyle = "rgb(17 8 13 / 0.82)";
      ctx.fillRect(b[0], b[1] - 1, b[2] - b[0], b[3] - b[1] + 1);
      ctx.fillStyle = tone;
      ctx.fillText(text, px, py);
    };
    ctx.textAlign = "center";
    if (!dim && k < 0.55) {
      ctx.font = `800 ${W < 600 ? 13 : 21}px "Anybody Variable", sans-serif`;
      ctx.fontStretch = "expanded";
      ctx.lineJoin = "round";
      for (const v of net.regions) {
        const px = (v.x - cam.x) * k + W / 2;
        const py = (v.y - cam.y) * k + H / 2 + (v.up ? -14 : 30);
        const half = ctx.measureText(SLICE_LABEL[v.slice]).width / 2 + 6;
        const lx = Math.min(W - half, Math.max(half, px));
        const ly = Math.min(H - 10, Math.max(24, py));
        ctx.strokeStyle = "#11080d";
        ctx.lineWidth = 7;
        ctx.strokeText(SLICE_LABEL[v.slice], lx, ly);
        ctx.fillStyle = SLICE_COLOR[v.slice];
        ctx.fillText(SLICE_LABEL[v.slice], lx, ly);
        taken.push([lx - half, ly - 20, lx + half, ly + 5]);
      }
      ctx.fontStretch = "normal";
    }
    ctx.font = '600 13px "Instrument Sans Variable", sans-serif';
    const order = g.nodes.map((_, i) => i).filter((i) => net?.isMachine[i]).sort((a, b) => r[b] - r[a]);
    const ends = new Set([focus, target]);
    // Below the node, and below its frame where it has one.
    const under = (i: number, size: number): number => sy(i) + (i === picked || i === target ? Math.max(6, r[i] * k) + 10 : isMachine[i] ? Math.max(4, r[i] * k) + 4 : Math.max(2, r[i] * k) + 3) + size;
    if (dim) for (const i of order) if (lit.has(i)) put(name(i), sx(i), under(i, 13), 13, "#fbeef0", ends.has(i));
    if (k > 0.3) for (const i of order) if (!lit.has(i)) put(name(i), sx(i), under(i, 13), 13, dim ? "#a3909a" : "#fbeef0");
    ctx.font = '500 11px "Martian Mono Variable", monospace';
    const few = lit.size <= 60;
    // The two ends of a path come first, so that no other name stands in their place.
    for (const i of [...[...ends].filter((e) => e >= 0), ...g.nodes.keys()]) {
      if (isMachine[i] || !(k > 1.5 || ends.has(i) || (few && lit.has(i) && (target >= 0 || k > 0.35)))) continue;
      const px = sx(i);
      const py = sy(i);
      if (px < 0 || py < 0 || px > W || py > H) continue;
      put(shortName(fw.name[fn(i)] ?? g.nodes[i].label), px, under(i, 11), 11, lit.has(i) ? "#fbeef0" : "#cfb0ba", ends.has(i));
    }
    ctx.strokeStyle = "#f2bd4b";
    ctx.lineWidth = 2;
    for (const i of [picked, target]) {
      if (i < 0) continue;
      const s = Math.max(6, r[i] * k) + 7;
      ctx.strokeRect(sx(i) - s, sy(i) - s, s * 2, s * 2);
    }
  };
  const redraw = (): void => {
    if (!frame) frame = requestAnimationFrame(draw);
  };

  // ---------- camera ----------

  const fly = (to: Camera): void => {
    from = { ...cam };
    path = flight(from, to, stage.clientWidth);
    begun = performance.now();
    lasts = reducedMotion() ? 1 : Math.min(600, 260 + path.length * 160);
    redraw();
  };
  const whole = (): Camera => {
    const b = (net as Net).box;
    return { x: b.x + b.w / 2, y: b.y + b.h / 2, k: Math.min((stage.clientWidth - 40) / b.w, (stage.clientHeight - 76) / b.h) };
  };
  const zoom = (f: number, px = stage.clientWidth / 2, py = stage.clientHeight / 2, now = false): void => {
    if (!net) return;
    const k = Math.min(5, Math.max(whole().k * 0.8, cam.k * f));
    const ux = cam.x + (px - stage.clientWidth / 2) / cam.k;
    const uy = cam.y + (py - stage.clientHeight / 2) / cam.k;
    const to = { x: ux - (px - stage.clientWidth / 2) / k, y: uy - (py - stage.clientHeight / 2) / k, k };
    moved = true;
    if (now) {
      path = null;
      cam = to;
      redraw();
    } else fly(to);
  };
  /** Brings some nodes into view. */
  const showAll = (nodes: number[]): void => {
    if (!net || !nodes.length) return;
    let [x0, y0, x1, y1] = [Infinity, Infinity, -Infinity, -Infinity];
    for (const o of nodes) {
      x0 = Math.min(x0, net.x[o]);
      x1 = Math.max(x1, net.x[o]);
      y0 = Math.min(y0, net.y[o]);
      y1 = Math.max(y1, net.y[o]);
    }
    const k = Math.min(1.6, (stage.clientWidth - 120) / (x1 - x0 + 60), (stage.clientHeight - 120) / (y1 - y0 + 60));
    moved = true;
    fly({ x: (x0 + x1) / 2, y: (y0 + y1) / 2, k });
  };
  const show = (i: number): void => showAll([i, ...(net?.near.get(i) ?? []).map((li) => g.links[li]).filter(shown).map((l) => (l.from === i ? l.to : l.from))]);
  const nodesOf = (links: number[]): number[] => [...new Set([picked, target, ...links.flatMap((li) => [g.links[li].from, g.links[li].to])])];

  // ---------- selection ----------

  const idOf = (i: number): string => (g.nodes[i].kind === "function" ? hex(fw.va[fn(i)]) : g.nodes[i].id.slice(2));
  const nodeOf = (id: string): number => (id.startsWith("0x") ? g.nodes.findIndex((v) => v.kind === "function" && fw.va[Number(v.id.slice(2))] === Number(id)) : g.nodes.findIndex((v) => v.id === `m:${id}`));
  const share = (): void => {
    const q = [group && `class=${encodeURIComponent(group.name)}`, picked >= 0 && `at=${idOf(picked)}`, target >= 0 && `to=${idOf(target)}`, target >= 0 && arrows && "arrows=1"].filter(Boolean);
    history.replaceState(null, "", q.length ? `#/graph?${q.join("&")}` : "#/graph");
  };
  /** The shortest path over the connections that are switched on. */
  const findRoute = (): void => {
    route = target >= 0 && net ? shortest(g, net.near, picked, target, (li) => shown(g.links[li]), arrows) : [];
  };
  const aimFor = (i: number): void => {
    target = i;
    group = null;
    findRoute();
    fill();
    if (i >= 0) showAll(nodesOf(route));
    else redraw();
    share();
  };
  const pick = (i: number, go = false): void => {
    picked = i;
    target = -1;
    route = [];
    if (i >= 0) group = null;
    hover = -1;
    tip.hidden = true;
    fill();
    if (go && i >= 0) show(i);
    else redraw();
    share();
  };
  const item = (i: number, then: (i: number) => void = (k) => pick(k, true)): HTMLElement =>
    h("li", {}, h("button", { type: "button", onclick: () => then(i) }, swatch(net?.color[i] ?? "#cfb0ba"), g.nodes[i].kind === "function" ? h("code", {}, breakable(name(i))) : h("span", {}, name(i))));
  const clearButton = (): HTMLElement => iconButton("Clear the selection", "close", () => { group = null; pick(-1); });
  /** The path between two nodes, one line for each step. */
  const pathPanel = (): Node[] => {
    let here = picked;
    const steps = route.map((li) => {
      const l = g.links[li];
      const out = l.from === here;
      here = out ? l.to : l.from;
      return h("li", {}, h("small", {}, relation(l.kind, out)), item(here).firstChild as HTMLElement);
    });
    const follow = h("input", { type: "checkbox", checked: arrows });
    follow.addEventListener("change", () => {
      arrows = follow.checked;
      aimFor(target);
    });
    return [
      h("header", {}, h("h2", {}, "Path"), clearButton()),
      h("ol", { class: "links nodes route" }, item(picked), ...steps, ...(route.length ? [] : [h("li", { class: "note" }, `No path with these connections. ${arrows ? "Clear the box below, or switch" : "Switch"} on more kinds of connection above.`), item(target)])),
      ...(route.length ? [h("p", { class: "note" }, `${plural(route.length, "step")}. No other path is shorter.`)] : []),
      h("label", { class: "follow" }, follow, "Follow the connections only forward, for example from caller to callee"),
      h("p", { class: "row" }, button("Swap the ends", "reset", () => { const from = target; target = picked; picked = from; aimFor(target); }), button("Remove the path", "close", () => aimFor(-1))),
    ];
  };
  const fill = (): void => {
    if (!net) return;
    if (target >= 0) {
      panel.replaceChildren(...pathPanel());
      panel.scrollTop = 0;
      return;
    }
    if (group) {
      panel.replaceChildren(h("header", {}, h("h2", {}, h("code", {}, breakable(group.name))), clearButton()), h("p", { class: "facts" }, h("span", {}, `${plural(group.nodes.length, "function")} of this class in the graph`)), h("p", {}, h("a", { class: "btn", href: `#/class/${encodeURIComponent(group.name)}` }, icon("dispatcher"), "Open the class")), h("ul", { class: "links nodes" }, ...group.nodes.map((i) => item(i))));
      panel.scrollTop = 0;
      return;
    }
    if (picked < 0) {
      const top = g.nodes
        .map((_, i) => i)
        .filter((i) => net?.isMachine[i])
        .sort((a, b) => (net?.near.get(b)?.length ?? 0) - (net?.near.get(a)?.length ?? 0));
      panel.replaceChildren(
        h("h2", {}, "Most connected machines"),
        h("ul", { class: "links nodes" }, ...top.slice(0, 16).map((i) => item(i))),
        h("p", { class: "note" }, "Select a machine or function to list its connections. ", g.note),
      );
      return;
    }
    const lists = new Map<string, number[]>();
    const add = (k: string, i: number): void => {
      lists.set(k, [...(lists.get(k) ?? []), i]);
    };
    for (const li of net.near.get(picked) ?? []) {
      const l = g.links[li];
      const out = l.from === picked;
      const o = out ? l.to : l.from;
      add(relation(l.kind, out), o);
    }
    const isFn = g.nodes[picked].kind === "function";
    const LIMIT = 14;
    panel.replaceChildren(
      h("header", {}, h("h2", {}, isFn ? h("code", {}, breakable(name(picked))) : name(picked)), clearButton()),
      h("p", { class: "facts" }, h("span", {}, swatch(net.color[picked]), isFn ? "Function" : (SLICE_LABEL[g.nodes[picked].slice] ?? "Machine"))),
      h("p", {}, h("a", { class: "btn", href: hrefOf(picked) }, icon(isFn ? "chip" : "fsm"), isFn ? "Show on the chip" : "Open the machine")),
      h("h3", {}, "Find a path from here"),
      finderFor("The other end of the path", "Another machine or function", "path-hits", aimFor),
      ...["Part of", "Contains", "Opens", "Opened by", "Cited by", "Cites", "Called by", "Calls"].flatMap((k) => {
        const all = [...new Set(lists.get(k) ?? [])].sort((a, b) => name(a).localeCompare(name(b)));
        if (!all.length) return [];
        const ul = h("ul", { class: "links nodes" }, ...all.slice(0, LIMIT).map((i) => item(i)));
        const more = all.length > LIMIT ? h("button", { type: "button", class: "textlink", onclick: () => { ul.append(...all.slice(LIMIT).map((i) => item(i))); more?.remove(); } }, `Show ${num(all.length - LIMIT)} more`) : null;
        const parts: Node[] = [h("h3", {}, `${k} (${num(all.length)})`), ul];
        if (more) parts.push(more);
        return parts;
      }),
      isFn && (lists.has("Calls") || lists.has("Called by")) ? h("p", { class: "note" }, g.note) : "",
    );
    panel.scrollTop = 0;
  };

  // ---------- input ----------

  const at = (px: number, py: number): number => {
    if (!net) return -1;
    const ux = cam.x + (px - stage.clientWidth / 2) / cam.k;
    const uy = cam.y + (py - stage.clientHeight / 2) / cam.k;
    let best = -1;
    let near = 8 / cam.k;
    for (let i = 0; i < net.n; i++) {
      const d = Math.max(Math.abs(net.x[i] - ux), Math.abs(net.y[i] - uy)) - Math.max(net.r[i], net.isMachine[i] ? 4 / cam.k : 0);
      if (d < near) {
        near = d;
        best = i;
      }
    }
    return best;
  };
  const place = (ev: PointerEvent | WheelEvent): [number, number] => {
    const b = stage.getBoundingClientRect();
    return [ev.clientX - b.left, ev.clientY - b.top];
  };
  stage.addEventListener(
    "wheel",
    (ev) => {
      if (!ev.ctrlKey && !moved && document.activeElement !== stage) return;
      ev.preventDefault();
      zoom(Math.exp(-Math.max(-120, Math.min(120, ev.deltaY)) * 0.0032), ...place(ev), true);
    },
    { passive: false },
  );
  const fingers = new Map<number, [number, number]>();
  let grip: { x: number; y: number; d: number; cam: Camera; moved: boolean } | null = null;
  const mid = (): [number, number, number] => {
    const [a, b] = [...fingers.values()];
    return b ? [(a[0] + b[0]) / 2, (a[1] + b[1]) / 2, Math.hypot(a[0] - b[0], a[1] - b[1])] : [a[0], a[1], 0];
  };
  stage.addEventListener("pointerdown", (ev) => {
    if (ev.button > 0) return;
    fingers.set(ev.pointerId, place(ev));
    const [x, y, d] = mid();
    grip = { x, y, d, cam: { ...cam }, moved: fingers.size > 1 };
    path = null;
  });
  stage.addEventListener("pointermove", (ev) => {
    const p = place(ev);
    if (!fingers.has(ev.pointerId) || !grip) {
      const i = ev.pointerType === "mouse" ? at(...p) : -1;
      if (i !== hover) {
        hover = i;
        tip.hidden = i < 0;
        stage.classList.toggle("over", i >= 0);
        if (i >= 0) tip.replaceChildren(h("b", {}, name(i)), h("span", {}, g.nodes[i].kind === "function" ? `${num(fw.size[fn(i)])} bytes, ` : "Machine, ", plural(net?.near.get(i)?.length ?? 0, "connection")));
        redraw();
      }
      if (i >= 0) tip.style.transform = `translate(${Math.min(p[0] + 14, stage.clientWidth - tip.offsetWidth - 8)}px, ${Math.min(p[1] + 16, stage.clientHeight - tip.offsetHeight - 8)}px)`;
      return;
    }
    fingers.set(ev.pointerId, p);
    const [x, y, d] = mid();
    if (!grip.moved && Math.hypot(x - grip.x, y - grip.y) < 4) return;
    if (!grip.moved) stage.setPointerCapture(ev.pointerId);
    grip.moved = true;
    moved = true;
    stage.classList.add("dragging");
    const k = Math.min(5, Math.max(whole().k * 0.8, grip.cam.k * (grip.d && d ? d / grip.d : 1)));
    const ux = grip.cam.x + (grip.x - stage.clientWidth / 2) / grip.cam.k;
    const uy = grip.cam.y + (grip.y - stage.clientHeight / 2) / grip.cam.k;
    cam = { x: ux - (x - stage.clientWidth / 2) / k, y: uy - (y - stage.clientHeight / 2) / k, k };
    redraw();
  });
  const release = (ev: PointerEvent): void => {
    if (!fingers.delete(ev.pointerId) || fingers.size) return;
    const was = grip;
    grip = null;
    stage.classList.remove("dragging");
    if (was && !was.moved && ev.type === "pointerup") pick(at(...place(ev)));
  };
  stage.addEventListener("pointerup", release);
  stage.addEventListener("pointercancel", release);
  stage.addEventListener("pointerleave", () => {
    if (hover < 0) return;
    hover = -1;
    tip.hidden = true;
    redraw();
  });
  stage.addEventListener("dblclick", () => {
    if (picked >= 0) location.hash = hrefOf(picked);
  });
  stage.addEventListener("keydown", (ev) => {
    const dir: Record<string, [number, number]> = { ArrowLeft: [-1, 0], ArrowRight: [1, 0], ArrowUp: [0, -1], ArrowDown: [0, 1] };
    const d = dir[ev.key];
    if (d) {
      moved = true;
      fly({ ...cam, x: cam.x + (d[0] * stage.clientWidth * 0.16) / cam.k, y: cam.y + (d[1] * stage.clientHeight * 0.16) / cam.k });
    } else if (ev.key === "+" || ev.key === "=") zoom(1.5);
    else if (ev.key === "-") zoom(1 / 1.5);
    else if (ev.key === "0" && net) fly(whole());
    else if (ev.key === "Enter" && picked >= 0) location.hash = hrefOf(picked);
    else if (ev.key === "Escape" && (picked >= 0 || group)) {
      group = null;
      pick(-1);
    }
    else return;
    ev.preventDefault();
  });

  // ---------- find ----------

  /** A field that lists the nodes with a matching name. */
  function finderFor(label: string, placeholder: string, id: string, then: (i: number) => void): HTMLElement {
    const input = h("input", { type: "search", placeholder, spellcheck: "false", role: "combobox", "aria-expanded": "false", "aria-controls": id });
    const hits = h("ul", { class: "links nodes graph-hits", id, hidden: true });
    const close = (): void => {
      hits.hidden = true;
      input.setAttribute("aria-expanded", "false");
    };
    const choose = (i: number): void => {
      close();
      input.value = "";
      stage.focus({ preventScroll: true });
      then(i);
    };
    input.addEventListener("input", () => {
      const q = input.value.trim().toLowerCase();
      if (!q || !net) {
        close();
        return;
      }
      const found = g.nodes
        .map((_, i) => ({ i, t: name(i).toLowerCase() }))
        .filter((v) => v.t.includes(q))
        .sort((a, b) => Number(net?.isMachine[b.i]) - Number(net?.isMachine[a.i]) || Number(b.t.startsWith(q)) - Number(a.t.startsWith(q)) || a.t.length - b.t.length)
        .slice(0, 8);
      hits.replaceChildren(...(found.length ? found.map((v) => item(v.i, choose)) : [h("li", { class: "note" }, "Nothing in the graph has that name. Functions without a path to a machine are left out.")]));
      hits.hidden = false;
      input.setAttribute("aria-expanded", "true");
    });
    const box = h("div", { class: "finder" }, field(label, input), hits);
    box.addEventListener("keydown", (ev) => {
      if (ev.key === "Escape") close();
      else if (ev.key === "Enter" && ev.target === input) hits.querySelector("button")?.click();
      else if (ev.key === "ArrowDown" || ev.key === "ArrowUp") {
        const all = [...hits.querySelectorAll("button")];
        const to = all.indexOf(document.activeElement as HTMLButtonElement) + (ev.key === "ArrowDown" ? 1 : -1);
        if (to < 0) input.focus();
        else (all[to] ?? all[0])?.focus();
        ev.preventDefault();
      }
    });
    return box;
  }
  const finder = finderFor("Find in the graph", "Find a machine or function", "graph-hits", (i) => pick(i, true));

  const kinds = h(
    "div",
    { class: "chips", role: "group", "aria-label": "Connections" },
    ...(Object.keys(LINK) as Kind[]).map((k) => {
      const b = h("button", { type: "button", class: `chip wirekey ${k}`, "aria-pressed": "true", title: LINK[k].note }, h("i", { style: `--c:${LINK[k].color}`, "aria-hidden": "true" }), LINK[k].text, h("small", {}, num(g.links.filter((l) => l.kind === k).length)));
      b.addEventListener("click", () => {
        on[k] = !on[k];
        b.setAttribute("aria-pressed", String(on[k]));
        if (target >= 0) aimFor(target);
        redraw();
      });
      return b;
    }),
  );
  const watch = onResize(() => {
    if (net && !moved) cam = whole();
    redraw();
  });
  const ready = async (): Promise<void> => {
    net ??= (await layout(g, fw, () => alive)) ?? undefined;
    if (!net || !alive) return;
    wait.remove();
    cam = whole();
    watch.observe(stage);
    fill();
    const cls = query.get("class");
    const [start, end] = [nodeOf(query.get("at") ?? ""), nodeOf(query.get("to") ?? "")];
    const ofClass = g.nodes.flatMap((v, i) => (cls && v.kind === "function" && fw.classes[fw.cls[fn(i)]] === cls ? [i] : []));
    arrows = query.has("arrows");
    if (start >= 0 && end >= 0 && start !== end) {
      picked = start;
      aimFor(end);
    } else if (start >= 0) pick(start, true);
    else if (cls && ofClass.length) {
      group = { name: cls, nodes: ofClass };
      fill();
      showAll(ofClass);
    } else if (query.has("at") || cls) toast(`The graph has nothing named ${query.get("at") ?? cls}.`);
    redraw();
  };
  requestAnimationFrame(() => void ready());
  document.fonts?.ready.then(redraw).catch(() => {});

  const machines = g.nodes.filter((v) => v.kind !== "function").length;
  return {
    title: "Graph",
    node: h(
      "div",
      { class: "graph-page" },
      h(
        "div",
        { class: "graph-top" },
        lead("Graph", `${num(machines)} state machines, the functions they were read from, and every function connected to those through calls. ${num(full.nodes.length - g.nodes.length)} functions without a path to a machine are left out.`),
        h("div", { class: "toolbar" }, finder, kinds),
      ),
      h("div", { class: "graph-main" }, h("div", { class: "graph-box" }, stage, h("div", { class: "graph-tools" }, iconButton("Zoom in", "plus", () => zoom(1.6)), iconButton("Zoom out", "minus", () => zoom(1 / 1.6)), iconButton("Show everything", "fit", () => net && fly(whole())))), panel),
    ),
    done: () => {
      alive = false;
      cancelAnimationFrame(frame);
      watch.disconnect();
    },
  };
}
