import type { FirmwareData } from "../../contract";
import { GROUP_COLOR } from "../data";
import { type RGB, fromLch, noise, parseHex, rand, toLch } from "./color";
import { type Floorplan, RING, type Rect } from "./layout";

// What the renderers draw, back to front, as one flat list of rectangles.

export const KIND = { cell: 0, bare: 1, bus: 2, filler: 3, module: 4, block: 5, header: 6, pad: 7, die: 8, stub: 9, straps: 10 } as const;

export type Scene = {
  count: number;
  /** x, y, w, h per rectangle. */
  rects: Float32Array;
  /** Red, green, blue, kind per rectangle. */
  colors: Uint8Array;
  /** Two parameters whose meaning depends on the kind. The second one of a cell is 1 when it is relocated. */
  params: Float32Array;
};

const SUBSTRATE = parseHex("#1a0d14");
const METAL = parseHex("#3b2130");
const BARE = parseHex("#8d7a80");
const TRACE = parseHex("#5c394b");
const GOLD = parseHex("#f2bd4b");
const STUB = parseHex("#f58a4c");

const mix = (a: RGB, b: RGB, t: number): RGB => [0, 1, 2].map((i) => a[i] + (b[i] - a[i]) * t) as RGB;

/** Oxide color of a function: the module hue, drifting with the film thickness across the die. */
export function cellColor(fw: FirmwareData, p: Floorplan, i: number): RGB {
  const status = fw.status[i];
  if (status === 3) return BARE;
  if (status === 2) return STUB;
  const group = fw.modules[fw.module[i]].group;
  const [L, C, H] = toLch(parseHex(GROUP_COLOR[group]));
  const x = p.cells[i * 4];
  const y = p.cells[i * 4 + 1];
  const film = noise(x / 260 + 3, y / 260) * 0.65 + noise(x / 70, y / 70 + 9) * 0.35;
  const b = p.blockOf[i];
  const block = rand(b * 13 + 5) - 0.5;
  const own = rand(i * 3 + 1) - 0.5;
  const library = group === "library";
  // Library blocks differ by module, so that jsoncpp and Boost do not merge into one grey.
  const tint = library ? (rand(fw.module[i] * 97 + 11) - 0.5) * 1.1 : 0;
  return fromLch(L * (library ? 0.82 : 0.88) + film * 0.055 + block * 0.09 + own * 0.12, C * (library ? 0.95 : 1.08) * (1 + own * 0.25), H + film * 0.26 + block * 0.2 + tint);
}

export function buildScene(fw: FirmwareData, p: Floorplan): Scene {
  const n = fw.va.length;
  const cap = n + p.modules.length + p.blocks.length * 2 + p.channels.length + p.fillers.length + p.pads.length * 2 + p.modules.length + 1;
  const rects = new Float32Array(cap * 4);
  const colors = new Uint8Array(cap * 4);
  const params = new Float32Array(cap * 2);
  let count = 0;
  const push = (r: Rect, c: RGB, kind: number, a = 0, b = 0): void => {
    rects.set([r.x, r.y, r.w, r.h], count * 4);
    colors.set([c[0] * 255, c[1] * 255, c[2] * 255, kind], count * 4);
    params.set([a, b], count * 2);
    count++;
  };
  push(p.die, SUBSTRATE, KIND.die, RING, 0);
  for (const q of p.pads) {
    // A stub ties each pad to the power ring around the core.
    const w = 22;
    const from = RING * 0.42 + q.w / 2;
    const len = RING - 38 - from;
    const c = mix(GOLD, TRACE, 0.35);
    const mx = q.x + q.w / 2;
    const my = q.y + q.h / 2;
    if (q.side === 0) push({ x: mx - w / 2, y: from, w, h: len }, c, KIND.stub);
    else if (q.side === 2) push({ x: mx - w / 2, y: p.die.h - from - len, w, h: len }, c, KIND.stub);
    else if (q.side === 1) push({ x: p.die.w - from - len, y: my - w / 2, w: len, h: w }, c, KIND.stub);
    else push({ x: from, y: my - w / 2, w: len, h: w }, c, KIND.stub);
  }
  p.pads.forEach((q, i) => {
    push(q, GOLD, KIND.pad, i, q.side);
  });
  for (const c of p.channels) push(c, TRACE, KIND.bus, c.vertical ? 1 : 0, c.seed);
  for (const m of p.modules) {
    const color = parseHex(GROUP_COLOR[m.group]);
    push(m, mix(SUBSTRATE, color, 0.14), KIND.module, m.head, 0);
    for (const b of m.classes) {
      push(b, mix(SUBSTRATE, color, 0.1), KIND.block, 0, 0);
      if (b.head > 0) push({ x: b.x + 2.2, y: b.y + 1.4, w: b.w - 4.4, h: b.head - 0.2 }, mix(METAL, color, 0.34), KIND.header, 0, 0);
    }
  }
  for (const f of p.fillers) push(f, METAL, KIND.filler, 0, 0);
  for (let i = 0; i < n; i++) {
    push({ x: p.cells[i * 4], y: p.cells[i * 4 + 1], w: p.cells[i * 4 + 2], h: p.cells[i * 4 + 3] }, cellColor(fw, p, i), fw.status[i] < 2 ? KIND.cell : KIND.bare, rand(i), fw.status[i] === 1 ? 1 : 0);
  }
  for (const m of p.modules) if (m.bytes * 4 > m.w * m.h) push({ x: m.x, y: m.y + m.head, w: m.w, h: m.h - m.head }, parseHex(GROUP_COLOR[m.group]), KIND.straps, 0, 0);
  return { count, rects, colors, params };
}
