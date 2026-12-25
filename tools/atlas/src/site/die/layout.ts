import type { FirmwareData, Library, ModuleGroup } from "../../contract";

// The floor plan. One unit of area is one byte of code, so a cell of w * h units is a
// function of w * h bytes. Wiring channels, headers and filler are extra area around cells.

export type Rect = { x: number; y: number; w: number; h: number };
export type ClassBlock = Rect & { id: number; module: number; name: string; bytes: number; head: number; fns: number[] };
export type ModuleBlock = Rect & { id: number; label: string; group: ModuleGroup; bytes: number; matched: number; head: number; classes: ClassBlock[] };
export type Channel = Rect & { vertical: boolean; seed: number };
export type Pad = Rect & { lib: Library; side: 0 | 1 | 2 | 3; group: ModuleGroup };
export type Floorplan = {
  die: Rect;
  core: Rect;
  modules: ModuleBlock[];
  channels: Channel[];
  fillers: Rect[];
  pads: Pad[];
  /** x, y, w, h per function. */
  cells: Float32Array;
  /** Class block of each function. */
  blockOf: Int32Array;
  blocks: ClassBlock[];
};

type Item = { weight: number; place: (r: Rect) => void };

/** Splits items into two halves of similar weight again and again, like a slicing floor planner. */
function slice(items: Item[], r: Rect, gap: (depth: number) => number, cut: (c: Channel) => void, depth = 0): void {
  if (!items.length) return;
  if (items.length === 1) {
    items[0].place(r);
    return;
  }
  const total = items.reduce((a, i) => a + i.weight, 0);
  // Try every split of the order; prefer balance, and shapes close to a square.
  let best = 1;
  let bestScore = Number.POSITIVE_INFINITY;
  const vertical = r.w >= r.h;
  const long = vertical ? r.w : r.h;
  const short = vertical ? r.h : r.w;
  let sum = 0;
  for (let k = 1; k < items.length; k++) {
    sum += items[k - 1].weight;
    const f = sum / total;
    const shape = (len: number, n: number): number => {
      const ratio = Math.max(len / short, short / len);
      return n === 1 ? ratio * 1.6 : ratio;
    };
    const score = Math.max(shape(long * f, k), shape(long * (1 - f), items.length - k)) + Math.abs(f - 0.5) * 0.8;
    if (score < bestScore) {
      bestScore = score;
      best = k;
    }
  }
  const head = items.slice(0, best);
  const tail = items.slice(best);
  const f = head.reduce((a, i) => a + i.weight, 0) / total;
  const g = Math.min(gap(depth), long * 0.2);
  const a = (long - g) * f;
  if (vertical) {
    if (g > 0) cut({ x: r.x + a, y: r.y, w: g, h: r.h, vertical: true, seed: depth * 31 + items.length });
    slice(head, { x: r.x, y: r.y, w: a, h: r.h }, gap, cut, depth + 1);
    slice(tail, { x: r.x + a + g, y: r.y, w: long - g - a, h: r.h }, gap, cut, depth + 1);
  } else {
    if (g > 0) cut({ x: r.x, y: r.y + a, w: r.w, h: g, vertical: false, seed: depth * 17 + items.length });
    slice(head, { x: r.x, y: r.y, w: r.w, h: a }, gap, cut, depth + 1);
    slice(tail, { x: r.x, y: r.y + a + g, w: r.w, h: long - g - a }, gap, cut, depth + 1);
  }
}

/** Orders items big, small, big, small, so that large blocks do not all gather in one corner. */
function interleave<T>(sorted: T[]): T[] {
  const out: T[] = [];
  for (let i = 0, j = sorted.length - 1; i <= j; i++, j--) {
    if (i % 2) out.unshift(sorted[i]);
    else out.push(sorted[i]);
    if (i !== j) {
      if (i % 2) out.push(sorted[j]);
      else out.unshift(sorted[j]);
    }
  }
  return out;
}

/**
 * Fills a class with rows of cells: tall rows of large functions first, then the small ones.
 * Space left over becomes one strip of filler; its rectangle is returned.
 */
function rows(fns: number[], size: number[], r: Rect, mirror: number, cells: Float32Array): Rect[] {
  const across = r.w >= r.h * 0.8 || fns.length < 3;
  const H = across ? r.h : r.w;
  let W = across ? r.w : r.h;
  const total = fns.reduce((a, f) => a + size[f], 0);
  // The filler goes to the end of the rows when it would be a mere sliver below them.
  const spare = Math.max(0, H - total / W);
  const side = spare > 0 && spare < 3 && W > H * 0.6;
  if (side) W = total / H;
  const order = [...fns].sort((a, b) => size[b] - size[a] || a - b);
  let y = 0;
  let i = 0;
  while (i < order.length) {
    let sum = 0;
    let worst = Number.POSITIVE_INFINITY;
    let j = i;
    while (j < order.length) {
      const next = sum + size[order[j]];
      const h = next / W;
      // Stop adding to the row once its cells would become slimmer than they are now.
      const ratio = Math.max(size[order[i]] / h / h, (h * h) / size[order[j]]);
      if (j > i && ratio > worst) break;
      worst = ratio;
      sum = next;
      j++;
    }
    const h = Math.min(sum / W, H - y);
    const row = order.slice(i, j);
    if (mirror & 1) row.reverse();
    let x = 0;
    for (const f of row) {
      const w = sum ? (size[f] / sum) * W : 0;
      const [cx, cy, cw, ch] = across ? [x, y, w, h] : [y, x, h, w];
      cells[f * 4] = r.x + (mirror & 2 && !across ? r.w - cx - cw : cx);
      cells[f * 4 + 1] = r.y + (mirror & 2 && across ? r.h - cy - ch : cy);
      cells[f * 4 + 2] = cw;
      cells[f * 4 + 3] = ch;
      x += w;
    }
    y += h;
    i = j;
  }
  const flip = (mirror & 2) !== 0;
  if (side) {
    const left = (across ? r.w : r.h) - W;
    if (left < 1) return [];
    return [across ? { x: r.x + W, y: r.y, w: left, h: r.h } : { x: r.x, y: r.y + W, w: r.w, h: left }];
  }
  const left = H - y;
  if (left < 1) return [];
  if (across) return [{ x: r.x, y: flip ? r.y : r.y + y, w: r.w, h: left }];
  return [{ x: flip ? r.x : r.x + y, y: r.y, w: left, h: r.h }];
}

const hash = (n: number): number => {
  let x = Math.imul(n ^ (n >>> 15), 0x2c1b3c6d);
  x = Math.imul(x ^ (x >>> 12), 0x297a2d39);
  return (x ^ (x >>> 15)) >>> 0;
};

const CLASS_PAD = 1.8;
const MODULE_PAD = 6;
export const RING = 150;

/** Area a block needs so that its cells keep one unit per byte whatever shape it gets. */
const outerArea = (inner: number, pad: number, head: number): number => {
  const w = Math.sqrt(inner) * 1.2;
  const h = inner / w;
  return (w + 2 * pad) * (h + 2 * pad + head);
};

/** Core size for a given area, so that the die around it gets the wanted aspect ratio. */
function coreFor(area: number, aspect: number): Rect {
  let lo = 0.05;
  let hi = 20;
  for (let i = 0; i < 30; i++) {
    const mid = Math.sqrt(lo * hi);
    const w = Math.sqrt(area * mid);
    if ((w + 2 * RING) / (area / w + 2 * RING) > aspect) hi = mid;
    else lo = mid;
  }
  const w = Math.sqrt(area * lo);
  return { x: RING, y: RING, w, h: area / w };
}

/** Name of the part of a block that holds a function: its class, or its translation unit when it has none. */
export function blockName(fw: FirmwareData, i: number): string {
  if (fw.cls[i] >= 0) return fw.classes[fw.cls[i]];
  return fw.unit[i] >= 0 ? fw.units[fw.unit[i]] : "Free functions";
}

/**
 * Plans the die.
 * @param aspect width of the die divided by its height
 * @param header height in units of a block's title strip, chosen so that the title is legible at chip scale
 */
export function plan(fw: FirmwareData, libraries: Library[], aspect: number, header = 40): Floorplan {
  const n = fw.va.length;
  const cells = new Float32Array(n * 4);
  const blockOf = new Int32Array(n).fill(-1);
  const groups = new Map<string, ClassBlock>();
  for (let i = 0; i < n; i++) {
    const name = blockName(fw, i);
    const key = `${fw.module[i]}\0${name}`;
    let g = groups.get(key);
    if (!g) {
      g = { id: groups.size, module: fw.module[i], name, bytes: 0, head: 0, fns: [], x: 0, y: 0, w: 0, h: 0 };
      groups.set(key, g);
    }
    g.fns.push(i);
    g.bytes += fw.size[i];
    blockOf[i] = g.id;
  }
  const blocks = [...groups.values()];
  const classHead = (b: ClassBlock): number => (b.bytes > 900 ? Math.min(11, 1.5 + Math.sqrt(b.bytes) * 0.055) : 0);
  const modules: ModuleBlock[] = fw.modules.map((m, id) => ({ id, label: m.label, group: m.group, bytes: 0, matched: 0, head: 0, classes: [], x: 0, y: 0, w: 0, h: 0 }));
  const weight = new Float64Array(blocks.length);
  for (const b of blocks) {
    weight[b.id] = outerArea(b.bytes, CLASS_PAD, classHead(b));
    modules[b.module].classes.push(b);
    modules[b.module].bytes += b.bytes;
  }
  for (let i = 0; i < n; i++) if (fw.status[i] < 2) modules[fw.module[i]].matched += fw.size[i];
  const used = modules.filter((m) => m.bytes > 0);
  for (const m of used) {
    m.head = Math.min(header, 4 + Math.sqrt(m.bytes) * 0.16);
    m.classes.sort((a, b) => b.bytes - a.bytes);
  }
  const channels: Channel[] = [];
  const inner = (r: Rect, pad: number, head: number): Rect => ({ x: r.x + pad, y: r.y + pad + head, w: Math.max(0, r.w - 2 * pad), h: Math.max(0, r.h - 2 * pad - head) });
  /** Room for cells in a class block. A squeezed block gives up its header, then its padding. */
  const room = (b: ClassBlock): { box: Rect; head: number } => {
    const head = classHead(b);
    let box = inner(b, CLASS_PAD, head);
    if (box.w * box.h >= b.bytes) return { box, head };
    for (let p = CLASS_PAD; p > 0.02; p *= 0.6) {
      box = inner(b, p, 0);
      if (box.w * box.h >= b.bytes) break;
    }
    return { box, head: 0 };
  };
  // Blocks that work together sit together, and groups are parted by the widest channels.
  const ORDER: ModuleGroup[] = ["ui", "printer", "media", "system", "network", "cloud", "library"];
  const groupLists = ORDER.map((g) => used.filter((m) => m.group === g).sort((a, b) => b.bytes - a.bytes)).filter((list) => list.length);
  let core: Rect = { x: 0, y: 0, w: 0, h: 0 };
  // Lay out, measure, and correct the weights until every block holds its cells at one unit per byte.
  for (let pass = 0; pass < 14; pass++) {
    const need = new Map(used.map((m) => [m, outerArea(m.classes.reduce((a, b) => a + weight[b.id], 0), MODULE_PAD, m.head)]));
    const total = [...need.values()].reduce((a, v) => a + v, 0);
    // A module of a few bytes still gets a block that can be seen and pointed at.
    for (const [m, v] of need) need.set(m, Math.max(v, total * 0.0035));
    const sum = (list: ModuleBlock[]): number => list.reduce((a, m) => a + (need.get(m) as number), 0);
    const area = sum(used) * 1.045;
    core = coreFor(area, aspect);
    channels.length = 0;
    const cut = (c: Channel): void => {
      channels.push(c);
    };
    const placeModule = (m: ModuleBlock) => (r: Rect) => {
      Object.assign(m, r);
      const items = interleave(m.classes).map((b) => ({
        weight: weight[b.id],
        place: (q: Rect): void => {
          Object.assign(b, q);
        },
      }));
      slice(items, inner(r, MODULE_PAD, m.head), () => 0, () => {});
    };
    const items = groupLists.map((list) => ({
      weight: sum(list),
      place: (r: Rect): void => slice(list.map((m) => ({ weight: need.get(m) as number, place: placeModule(m) })), r, (d) => Math.max(9, 18 - d * 2), cut, 1),
    }));
    slice(items, core, () => 24, cut);
    let tight = true;
    for (const b of blocks) {
      const { box, head } = room(b);
      const have = box.w * box.h;
      if (have < b.bytes || (head === 0 && b.bytes > 1500)) {
        tight = false;
        weight[b.id] *= Math.min(1.4, Math.max(1.06, (b.bytes / Math.max(have, 1)) * 1.03));
      } else if (have > b.bytes * 1.08) weight[b.id] *= 0.965;
    }
    if (tight && pass > 5) break;
  }
  const fillers: Rect[] = [];
  for (const b of blocks) {
    const { box, head } = room(b);
    b.head = head;
    fillers.push(...rows(b.fns, fw.size, box, hash(b.id) & 3, cells));
  }

  const die: Rect = { x: 0, y: 0, w: core.w + 2 * RING, h: core.h + 2 * RING };
  return { die, core, modules: used, channels, fillers, pads: placePads(libraries, die, used), cells, blockOf, blocks };
}

export const PAD = 74;

/** Bond pads around the edge, each next to the block whose group uses the library. */
function placePads(libraries: Library[], die: Rect, modules: ModuleBlock[]): Pad[] {
  if (!libraries.length) return [];
  const cx = die.w / 2;
  const cy = die.h / 2;
  const centre = (g: ModuleGroup): number => {
    let x = 0;
    let y = 0;
    let t = 0;
    for (const m of modules) {
      if (m.group !== g) continue;
      x += (m.x + m.w / 2) * m.bytes;
      y += (m.y + m.h / 2) * m.bytes;
      t += m.bytes;
    }
    // Clockwise position, starting at the top left corner.
    const a = t ? Math.atan2((y / t - cy) / die.h, (x / t - cx) / die.w) : 0;
    return (a + Math.PI * 0.75 + Math.PI * 2) % (Math.PI * 2);
  };
  const order = [...libraries].map((lib, i) => ({ lib, i, a: centre(lib.group) })).sort((p, q) => p.a - q.a || p.i - q.i);
  const inset = RING * 0.42;
  const spanX = die.w - 2 * RING;
  const spanY = die.h - 2 * RING;
  const n = order.length;
  const horizontal = Math.round((n * spanX) / (spanX + spanY) / 2);
  const vertical = Math.max(0, n - 2 * horizontal);
  const counts = [horizontal, Math.ceil(vertical / 2), n - horizontal - Math.ceil(vertical / 2) - Math.floor(vertical / 2), Math.floor(vertical / 2)];
  const pads: Pad[] = [];
  let k = 0;
  for (let side = 0 as 0 | 1 | 2 | 3; side < 4; side++) {
    const count = counts[side];
    for (let i = 0; i < count; i++) {
      const { lib } = order[k++];
      // The pad sits at the start of its slot, so that its label has the rest.
      const f = (i + (side === 2 ? 0.8 : 0.2)) / count;
      const across = RING + spanX * f;
      const down = RING + spanY * f;
      const [x, y] = side === 0 ? [across, inset] : side === 1 ? [die.w - inset, down] : side === 2 ? [die.w - across, die.h - inset] : [inset, die.h - down];
      pads.push({ x: x - PAD / 2, y: y - PAD / 2, w: PAD, h: PAD, lib, side, group: lib.group });
    }
  }
  return pads;
}

export const contains = (r: Rect, x: number, y: number): boolean => x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h;

export function cellRect(p: Floorplan, i: number): Rect {
  return { x: p.cells[i * 4], y: p.cells[i * 4 + 1], w: p.cells[i * 4 + 2], h: p.cells[i * 4 + 3] };
}

export type Hit = { fn: number; block: ClassBlock | null; module: ModuleBlock | null; pad: Pad | null };
export function hitTest(p: Floorplan, x: number, y: number): Hit {
  const pad = p.pads.find((q) => contains(q, x, y)) ?? null;
  const module = p.modules.find((m) => contains(m, x, y)) ?? null;
  const block = module?.classes.find((b) => contains(b, x, y)) ?? null;
  const fn = block?.fns.find((f) => contains(cellRect(p, f), x, y)) ?? -1;
  return { fn, block, module, pad };
}
