import type { Firmware } from "../data";
import { GROUP_COLOR, shortName } from "../data";
import { bytes, percent } from "../dom";
import { rand } from "./color";
import type { Camera } from "./gl";
import { type ClassBlock, type Floorplan, type ModuleBlock, RING, type Rect, cellRect } from "./layout";

// Everything on the die that is lettering or line work: labels, bond wires, marks and selection.

export type Marks = { hover: number; selected: number; hoverBlock: ClassBlock | null; cursor: Rect | null; focused: boolean; traces: number[] };

const INK = "#fbeef0";
const DIM = "#cfb0ba";
const GOLD = "#f2bd4b";
const DEEP = "#11080d";
const TRACE = "#8a5f72";
const SANS = '"Instrument Sans Variable", system-ui, sans-serif';
const MONO = '"Martian Mono Variable", ui-monospace, monospace';

/** Shorter names for blocks whose full name does not fit at chip scale. The tooltip always has the full name. */
const SHORT: Record<string, string> = {
  "Settings pages": "Settings",
  "File browser": "Files",
  "Setup guide": "Setup",
  "On-screen keyboard": "Keyboard",
  "Images and QR codes": "Images",
  "Motion board link": "Motion link",
  "Temperature and fans": "Temperature",
  "Printer settings store": "Config",
  "FlashForge app service": "App service",
  "FlashCloud client": "FlashCloud",
  "Polar Cloud client": "Polar Cloud",
  "MQTT and chat messaging": "Messaging",
  "Cloud slicing dialogs": "Slicing",
  "Firmware update": "Update",
  "Ethernet and addresses": "Ethernet",
  "Local HTTP server": "HTTP server",
  "Local TCP server": "TCP server",
  "Pictures and time-lapse": "Pictures",
  "System services": "System",
  "Alibaba Cloud OSS SDK": "Alibaba OSS",
  "Eclipse Paho MQTT": "Paho MQTT",
  "Boost 1.58.0": "Boost",
  "zlib and minizip": "zlib",
  "C++ standard library": "C++ library",
};

/** A style of lettering, with the width of each text it has drawn, measured at 100 px and scaled to one. */
type Face = { weight: number; family: string; stretch: CanvasFontStretch; widths: Map<string, number> };
const face = (weight: number, family: string, stretch: CanvasFontStretch = "normal"): Face => ({ weight, family, stretch, widths: new Map() });
const TITLE = face(650, SANS);
const NUMBER = face(700, SANS);
const PAD = face(500, SANS);
const CODE = face(500, MONO, "condensed");
const ETCH = face(700, MONO);
// Widths measured with a fallback font are wrong once the real one arrives.
document.fonts.addEventListener("loadingdone", () => {
  for (const f of [TITLE, NUMBER, PAD, CODE, ETCH]) f.widths.clear();
});

/** What a cell says, worked out once: names are taken apart by pattern, which is too slow for every frame. */
type Label = { name: string; words: string[]; size: string };
const WORDS = /::|[_~]*(?:[A-Z]+(?![a-z])|[A-Z]?[a-z]+|\d+|[^A-Za-z\d_]+)_*|_+/g;

export class Ink {
  private readonly ctx: CanvasRenderingContext2D;
  private px = 10;
  private face = PAD;
  private font = "";
  private readonly labels = new Map<number, Label>();
  private readonly shares: string[];
  /** Numbers for the blocks, by module, where a key beside the chip explains them. */
  numbers: Map<number, number> | null = null;
  constructor(
    readonly canvas: HTMLCanvasElement,
    private readonly fw: Firmware,
    public plan: Floorplan,
  ) {
    this.ctx = canvas.getContext("2d") as CanvasRenderingContext2D;
    this.shares = [];
    for (const m of plan.modules) this.shares[m.id] = percent(m.matched, m.bytes, 0);
  }

  /** Sets the lettering for the next texts. Whole and half pixel sizes let the browser reuse the glyphs it has drawn. */
  private type(f: Face, size: number): number {
    const px = Math.round(size * 2) / 2;
    const font = `${f.weight} ${px}px ${f.family}`;
    if (font !== this.font || f !== this.face) {
      this.ctx.font = font;
      this.ctx.fontStretch = f.stretch;
      this.font = font;
      this.face = f;
      this.px = px;
    }
    return px;
  }

  private width(text: string): number {
    const { ctx, face } = this;
    let w = face.widths.get(text);
    if (w === undefined) {
      ctx.save();
      ctx.font = `${face.weight} 100px ${face.family}`;
      ctx.fontStretch = face.stretch;
      w = ctx.measureText(text).width / 100;
      ctx.restore();
      if (face.widths.size > 9000) face.widths.clear();
      face.widths.set(text, w);
    }
    return w * this.px;
  }

  private label(f: number): Label {
    let l = this.labels.get(f);
    if (!l) {
      const name = shortName(this.fw.name[f]);
      const words = name.match(WORDS) ?? [];
      l = { name, words: words.join("") === name ? words : [name], size: bytes(this.fw.size[f]) };
      this.labels.set(f, l);
    }
    return l;
  }

  /** The first of these texts that fits, or an empty string. A cut name says less than no name. */
  private fit(max: number, ...texts: (string | undefined)[]): string {
    return texts.find((t) => t && this.width(t) <= max) ?? "";
  }

  /** Breaks a function name between its words. Empty when a word is too wide or there are too many lines. */
  private wrap({ name, words }: Label, max: number, lines: number): string[] {
    if (this.width(name) <= max) return [name];
    const out: string[] = [];
    let line = "";
    let used = 0;
    for (const word of words) {
      const w = this.width(word);
      if (w > max) return [];
      if (line && used + w > max) {
        out.push(line);
        if (out.length >= lines) return [];
        line = "";
        used = 0;
      }
      line += word;
      used += w;
    }
    if (line) out.push(line);
    return out;
  }

  draw(cam: Camera, W: number, H: number, ratio: number, marks: Marks): void {
    const { ctx, plan } = this;
    const w = Math.round(W * ratio);
    const h = Math.round(H * ratio);
    if (this.canvas.width !== w || this.canvas.height !== h) {
      this.canvas.width = w;
      this.canvas.height = h;
    }
    this.font = "";
    ctx.setTransform(ratio, 0, 0, ratio, 0, 0);
    ctx.clearRect(0, 0, W, H);
    ctx.textBaseline = "middle";
    ctx.textAlign = "left";
    const k = cam.k;
    const X = (x: number): number => (x - cam.x) * k + W / 2;
    const Y = (y: number): number => (y - cam.y) * k + H / 2;
    const view: Rect = { x: cam.x - W / 2 / k, y: cam.y - H / 2 / k, w: W / k, h: H / k };
    const visible = (r: Rect): boolean => r.x < view.x + view.w && r.y < view.y + view.h && r.x + r.w > view.x && r.y + r.h > view.y;
    this.wires(X, Y, k, W, H);
    this.corners(X, Y, k);
    this.pads(X, Y, k, visible);
    for (const m of plan.modules) if (visible(m)) this.module(m, X, Y, k, W, visible);
    this.marks(marks, X, Y, k, W, H);
  }

  private wires(X: (n: number) => number, Y: (n: number) => number, k: number, W: number, H: number): void {
    const { ctx, plan } = this;
    const cx = plan.die.w / 2;
    const cy = plan.die.h / 2;
    ctx.lineCap = "round";
    const thick = Math.max(1.6, 9 * k);
    if (thick > 60) return;
    plan.pads.forEach((p, i) => {
      const px = p.x + p.w / 2;
      const py = p.y + p.h / 2;
      const reach = 700;
      const out = p.side === 0 ? [0, -1] : p.side === 1 ? [1, 0] : p.side === 2 ? [0, 1] : [-1, 0];
      const fan = p.side % 2 === 0 ? [(px - cx) * 0.16, 0] : [0, (py - cy) * 0.16];
      const wob = (rand(i + 40) - 0.5) * 70;
      const ex = px + out[0] * reach + fan[0] * 2 + (out[0] ? 0 : wob);
      const ey = py + out[1] * reach + fan[1] * 2 + (out[1] ? 0 : wob);
      const mx = px + out[0] * reach * 0.4 + fan[0] * 0.2;
      const my = py + out[1] * reach * 0.4 + fan[1] * 0.2;
      const x0 = X(px);
      const y0 = Y(py);
      if ((x0 < -900 * k && X(ex) < 0) || (x0 > W + 900 * k && X(ex) > W) || (y0 < -900 * k && Y(ey) < 0) || (y0 > H + 900 * k && Y(ey) > H)) return;
      const path = (dx: number): void => {
        ctx.beginPath();
        ctx.moveTo(x0 + dx, y0 + dx);
        ctx.quadraticCurveTo(X(mx) + dx, Y(my) + dx, X(ex) + dx, Y(ey) + dx);
      };
      ctx.strokeStyle = "rgb(8 3 6 / 0.55)";
      ctx.lineWidth = thick * 1.5;
      path(thick * 0.7);
      ctx.stroke();
      ctx.strokeStyle = "#a87328";
      ctx.lineWidth = thick;
      path(0);
      ctx.stroke();
      ctx.strokeStyle = "#ffe3a1";
      ctx.lineWidth = thick * 0.28;
      path(-thick * 0.18);
      ctx.stroke();
      // Ball bond.
      const r = Math.max(2, 17 * k);
      ctx.fillStyle = "#a87328";
      ctx.beginPath();
      ctx.arc(x0, y0, r, 0, 7);
      ctx.fill();
      ctx.fillStyle = "#e9b553";
      ctx.beginPath();
      ctx.arc(x0 - r * 0.12, y0 - r * 0.12, r * 0.78, 0, 7);
      ctx.fill();
      ctx.fillStyle = "#fff0c9";
      ctx.beginPath();
      ctx.arc(x0 - r * 0.32, y0 - r * 0.32, r * 0.26, 0, 7);
      ctx.fill();
    });
    ctx.lineCap = "butt";
  }

  /** Etched lettering and alignment marks in the free corners of the pad ring. */
  private corners(X: (n: number) => number, Y: (n: number) => number, k: number): void {
    const { ctx, plan } = this;
    const { w, h } = plan.die;
    ctx.strokeStyle = TRACE;
    ctx.fillStyle = TRACE;
    ctx.lineWidth = Math.max(0.8, 2 * k);
    const cross = (cx: number, cy: number): void => {
      ctx.beginPath();
      for (const [a, b, c, d] of [[-30, 0, 30, 0], [0, -30, 0, 30]]) {
        ctx.moveTo(X(cx + a), Y(cy + b));
        ctx.lineTo(X(cx + c), Y(cy + d));
      }
      ctx.rect(X(cx - 18), Y(cy - 18), 36 * k, 36 * k);
      ctx.stroke();
    };
    cross(w - 72, h - 72);
    cross(w - 72, 72);
    // Vernier: two combs of slightly different pitch, read to measure layer alignment.
    ctx.beginPath();
    for (let i = 0; i < 11; i++) {
      const long = i === 5 ? 16 : 10;
      ctx.moveTo(X(34 + i * 7.6), Y(h - 74));
      ctx.lineTo(X(34 + i * 7.6), Y(h - 74 - long));
      ctx.moveTo(X(36.5 + i * 7.1), Y(h - 70));
      ctx.lineTo(X(36.5 + i * 7.1), Y(h - 70 + long));
    }
    ctx.stroke();
    if (13 * k > 5) {
      ctx.fillStyle = "#ad8496";
      this.type(ETCH, 13 * k);
      ctx.fillText("AD5M", X(58), Y(98));
      ctx.fillText("5.2.0", X(58), Y(116));
    }
  }

  private pads(X: (n: number) => number, Y: (n: number) => number, k: number, visible: (r: Rect) => boolean): void {
    const { ctx, plan } = this;
    const px = Math.min(15, Math.max(10, 24 * k));
    if (RING * k < 34) return;
    this.type(PAD, px);
    ctx.fillStyle = DIM;
    const count = [0, 0, 0, 0];
    for (const p of plan.pads) count[p.side]++;
    for (const p of plan.pads) {
      if (!visible({ x: p.x - 200, y: p.y - 200, w: 400, h: 400 })) continue;
      const along = ((p.side % 2 ? plan.die.h : plan.die.w) - 2 * RING) / count[p.side];
      const text = this.fit((along - p.w) * k - 10, p.lib.label, p.lib.label.replace(/^FFmpeg /, ""), p.lib.soname.split(".so")[0]);
      if (!text) continue;
      const x = X(p.x + p.w / 2);
      const y = Y(p.y + p.h / 2);
      const off = (p.w / 2) * k + 5;
      if (p.side % 2) {
        ctx.save();
        ctx.translate(x, y);
        ctx.rotate(p.side === 1 ? Math.PI / 2 : -Math.PI / 2);
        ctx.fillText(text, off, 0);
        ctx.restore();
      } else ctx.fillText(text, x + off, y);
    }
  }

  private module(m: ModuleBlock, X: (n: number) => number, Y: (n: number) => number, k: number, W: number, visible: (r: Rect) => boolean): void {
    const { ctx, plan } = this;
    const head = (m.head + 5) * k;
    const x0 = X(m.x + 6);
    const x1 = X(m.x + m.w - 6);
    const n = this.numbers?.get(m.id);
    if (head >= 11) {
      this.type(TITLE, Math.min(24, Math.max(10.5, head * 0.62)));
      // The title stays on screen while its strip is.
      let left = Math.max(x0 + 1, 10);
      const right = Math.min(x1, W - 10);
      const y = Y(m.y + 6) + (head - 5 * k) / 2 + 0.5;
      if (n) {
        ctx.fillStyle = GROUP_COLOR[m.group];
        ctx.fillText(String(n), left, y);
        left += this.width(String(n)) + this.px * 0.4;
      }
      const share = this.shares[m.id];
      const shareWidth = this.width(share) + 14;
      const title = this.fit(right - left, m.label, SHORT[m.label]);
      ctx.fillStyle = INK;
      if (title) ctx.fillText(title, left, y);
      if (title && this.width(title) + shareWidth < right - left) {
        ctx.fillStyle = GROUP_COLOR[m.group];
        ctx.fillText(share, right - shareWidth + 14, y);
      }
    }
    for (const b of m.classes) {
      if (!visible(b)) continue;
      const strip = b.head * k;
      const bw = b.w * k;
      if (strip >= 11 && bw > 46) {
        this.type(CODE, Math.min(15, Math.max(9.5, strip * 0.62)));
        const left = Math.max(X(b.x + 2.2) + 4, 8);
        const right = Math.min(X(b.x + b.w - 2.2) - 4, W - 8);
        const text = this.fit(right - left, b.name, b.name.split("::").pop());
        ctx.fillStyle = INK;
        if (text) ctx.fillText(text, left, Y(b.y + 1.4 + (b.head - 0.2) / 2) + 0.5);
      }
      // While the whole chip is in view, a lone function name would only be noise.
      if (k < 0.7 || Math.max(bw, b.h * k) < 90) continue;
      for (const f of b.fns) {
        const cw = plan.cells[f * 4 + 2] * k;
        const ch = plan.cells[f * 4 + 3] * k;
        if (cw < 58 || ch < 20) continue;
        const c = cellRect(plan, f);
        if (!visible(c)) continue;
        // A cell larger than the view keeps its label inside the view.
        const x = Math.max(X(c.x), -4);
        const y = Math.max(Y(c.y), -4);
        this.cell(f, x, y, X(c.x) + cw - x, Y(c.y) + ch - y);
      }
    }
    // A block without a title strip carries its number on a plate.
    if (n && head < 11) {
      this.type(NUMBER, 10.5);
      const w = this.width(String(n)) + 6;
      ctx.fillStyle = "rgb(17 8 13 / 0.9)";
      ctx.fillRect(X(m.x) + 1, Y(m.y) + 1, w, 13);
      ctx.fillStyle = INK;
      ctx.fillText(String(n), X(m.x) + 4, Y(m.y) + 8);
    }
  }

  private cell(f: number, x: number, y: number, w: number, h: number): void {
    const { ctx } = this;
    const px = this.type(CODE, Math.min(17, Math.max(9.5, Math.min(w / 11, h / 3))));
    const pad = px * 0.5;
    const line = px * 1.5;
    const label = this.label(f);
    const full = this.fw.name[f];
    const room = w - 4 * pad;
    const names = w > 420 && this.width(full) <= room ? [full] : this.wrap(label, room, Math.min(3, Math.floor((h - 2 * pad) / line)));
    if (!names.length) return;
    const second = h > line * (names.length + 1.6) && w > 90 && this.width(label.size) <= room ? label.size : "";
    const tw = Math.max(...names.map((n) => this.width(n)), second ? this.width(second) : 0);
    ctx.fillStyle = "rgb(17 8 13 / 0.86)";
    ctx.fillRect(x + pad, y + pad, tw + 2 * pad, line * (names.length + (second ? 1 : 0)) + pad * 0.5);
    ctx.fillStyle = INK;
    names.forEach((n, i) => {
      ctx.fillText(n, x + 2 * pad, y + pad * 1.25 + line * (i + 0.5));
    });
    if (second) {
      ctx.fillStyle = DIM;
      ctx.fillText(second, x + 2 * pad, y + pad * 1.25 + line * (names.length + 0.5));
    }
  }

  private outline(r: Rect, X: (n: number) => number, Y: (n: number) => number, k: number, color: string, width: number, grow = 0): void {
    const { ctx } = this;
    const x = X(r.x) - grow;
    const y = Y(r.y) - grow;
    const w = r.w * k + 2 * grow;
    const h = r.h * k + 2 * grow;
    ctx.strokeStyle = DEEP;
    ctx.lineWidth = width + 2.5;
    ctx.strokeRect(x, y, w, h);
    ctx.strokeStyle = color;
    ctx.lineWidth = width;
    ctx.strokeRect(x, y, w, h);
  }

  private marks(m: Marks, X: (n: number) => number, Y: (n: number) => number, k: number, W: number, H: number): void {
    const { ctx, plan } = this;
    if (m.hoverBlock) {
      ctx.strokeStyle = "rgb(251 238 240 / 0.5)";
      ctx.lineWidth = 1;
      ctx.strokeRect(X(m.hoverBlock.x), Y(m.hoverBlock.y), m.hoverBlock.w * k, m.hoverBlock.h * k);
    }
    if (m.traces.length && m.selected >= 0) {
      // Calls run like metal: straight out, one corner, straight in.
      const a = cellRect(plan, m.selected);
      const ax = X(a.x + a.w / 2);
      const ay = Y(a.y + a.h / 2);
      for (const pass of [{ c: DEEP, w: 4 }, { c: GOLD, w: 1.5 }]) {
        ctx.strokeStyle = pass.c;
        ctx.lineWidth = pass.w;
        ctx.beginPath();
        for (const t of m.traces) {
          const b = cellRect(plan, t);
          const bx = X(b.x + b.w / 2);
          const by = Y(b.y + b.h / 2);
          const cut = Math.min(14, Math.abs(bx - ax), Math.abs(by - ay));
          ctx.moveTo(ax, ay);
          ctx.lineTo(bx - Math.sign(bx - ax) * cut, ay);
          ctx.lineTo(bx, ay + Math.sign(by - ay) * cut);
          ctx.lineTo(bx, by);
        }
        ctx.stroke();
      }
      ctx.fillStyle = GOLD;
      for (const t of m.traces) {
        const b = cellRect(plan, t);
        ctx.fillRect(X(b.x + b.w / 2) - 3, Y(b.y + b.h / 2) - 3, 6, 6);
      }
    }
    if (m.selected >= 0) {
      const r = cellRect(plan, m.selected);
      const cx = X(r.x + r.w / 2);
      const cy = Y(r.y + r.h / 2);
      const gx = (r.w * k) / 2 + 12;
      const gy = (r.h * k) / 2 + 12;
      // The reticle leads the eye to a cell that may be only a few pixels wide.
      ctx.strokeStyle = "rgb(242 189 75 / 0.55)";
      ctx.lineWidth = 1;
      ctx.beginPath();
      ctx.moveTo(0, cy);
      ctx.lineTo(cx - gx, cy);
      ctx.moveTo(cx + gx, cy);
      ctx.lineTo(W, cy);
      ctx.moveTo(cx, 0);
      ctx.lineTo(cx, cy - gy);
      ctx.moveTo(cx, cy + gy);
      ctx.lineTo(cx, H);
      ctx.stroke();
      this.outline(r, X, Y, k, GOLD, 2.5, 1.5);
    }
    if (m.hover >= 0 && m.hover !== m.selected) this.outline(cellRect(plan, m.hover), X, Y, k, INK, 1.5, 1);
    if (m.cursor && m.focused) {
      ctx.setLineDash([7, 4]);
      this.outline(m.cursor, X, Y, k, GOLD, 2, 3);
      ctx.setLineDash([]);
    }
  }
}
