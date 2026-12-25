import type { Library, ModuleGroup } from "../../contract";
import { type Firmware, GROUP_LABEL, STATUS_TEXT, bareName, isMatched } from "../data";
import { bytes, h, hex, num, onResize, percent, reducedMotion } from "../dom";
import { easeOut, flight, frame } from "./camera";
import { type Camera, type Renderer, createGl } from "./gl";
import { Ink, type Marks } from "./ink";
import { type ClassBlock, type Floorplan, type Hit, type ModuleBlock, type Rect, cellRect, contains, hitTest, plan } from "./layout";
import { createPainter } from "./paint2d";
import { type Scene, buildScene } from "./scene";

export type Focus = { module: ModuleBlock | null; block: ClassBlock | null; fn: number };
export type DieEvents = {
  /** A function was chosen, or the choice was cleared with -1. */
  select: (fn: number) => void;
  /** A block or one of its classes was opened, or the whole chip. */
  open: (at: Focus) => void;
  /** The camera moved: where it is, and pixels per unit. */
  move: (at: Focus, k: number) => void;
  /** The camera came to rest after the reader moved it by hand. */
  rest: (at: Focus) => void;
};

/** The whole chip. */
export const NOWHERE: Focus = { module: null, block: null, fn: -1 };
const MAX_SCALE = 30;
const EASE_MS = 90;

export class DieView {
  readonly el: HTMLElement;
  private readonly base = h("canvas", { class: "die-base", "aria-hidden": "true" });
  private readonly top = h("canvas", { class: "die-ink", "aria-hidden": "true" });
  private readonly tip = h("div", { class: "die-tip", hidden: true });
  private readonly live = h("p", { class: "sr-only", "aria-live": "polite" });
  plan!: Floorplan;
  scene!: Scene;
  private renderer!: Renderer;
  private ink!: Ink;
  private W = 0;
  private H = 0;
  private aspect = 0;
  private planned = 1;
  private cam: Camera = { x: 0, y: 0, k: 1 };
  private goal: Camera = { x: 0, y: 0, k: 1 };
  private home: Camera = { x: 0, y: 0, k: 1 };
  private flying: { path: ReturnType<typeof flight>; start: number; ms: number; to: Camera } | null = null;
  private spin: { x: number; y: number } | null = null;
  private frameId = 0;
  private last = 0;
  private slow = 0;
  private quality = 1;
  private readonly marks: Marks = { hover: -1, selected: -1, hoverBlock: null, cursor: null, focused: false, traces: [] };
  private cursor: Focus = { module: null, block: null, fn: -1 };
  private inset = { top: 0, right: 0, bottom: 0, left: 0 };
  private covered: Parameters<DieView["setInset"]>[0] = () => ({});
  private numbers: Map<number, number> | null = null;
  private readonly pointers = new Map<number, { x: number; y: number }>();
  private lastWheel = 0;
  private active = true;
  private waiting: (() => void)[] = [];
  /** The place that was asked for. It holds until the reader moves the camera. */
  private aim: Focus | null = NOWHERE;
  private roaming = false;

  constructor(
    private readonly fw: Firmware,
    private readonly libraries: Library[],
    private readonly on: DieEvents,
  ) {
    this.el = h(
      "div",
      {
        class: "die-stage",
        tabindex: 0,
        role: "application",
        "aria-roledescription": "zoomable map",
        "aria-label": "Map of every function in firmwareExe",
        "aria-describedby": "die-help",
      },
      this.base,
      this.top,
      this.tip,
      this.live,
    );
    this.listen();
    onResize(() => this.resize()).observe(this.el);
  }

  /** Runs now, or after the first layout when the page was opened on a link into the chip. */
  whenReady(run: () => void): void {
    if (this.W) run();
    else this.waiting.push(run);
  }

  // ---------- size and drawing ----------

  private resize(): void {
    const W = this.el.clientWidth;
    const H = this.el.clientHeight;
    if (!W || !H) return;
    const first = !this.W;
    const wasHome = first || Math.abs(Math.log(this.goal.k / this.home.k)) < 0.02;
    this.W = W;
    this.H = H;
    this.setInset(this.covered);
    const place = first ? null : this.at();
    const margin = Math.min(28, W * 0.025);
    const aspect = Math.min(2.3, Math.max(0.58, (W - 2 * margin) / (H - 2 * margin)));
    // First guess of the scale, to size the block titles for reading at chip scale.
    const k = Math.min((W - 2 * margin) / Math.sqrt(5.6e6 * aspect), (H - 2 * margin) / Math.sqrt(5.6e6 / aspect));
    const fresh = first || Math.abs(Math.log(aspect / this.aspect)) > 0.1 || Math.abs(Math.log(k / this.planned)) > 0.12;
    if (fresh) {
      this.aspect = aspect;
      this.planned = k;
      const keep = this.marks.selected;
      this.plan = plan(this.fw, this.libraries, aspect, 17 / k);
      this.scene = buildScene(this.fw, this.plan);
      this.renderer?.dispose();
      this.renderer = this.createRenderer();
      this.ink = new Ink(this.top, this.fw, this.plan);
      this.ink.numbers = this.numbers;
      this.cursor = { module: null, block: null, fn: -1 };
      this.marks.cursor = null;
      this.marks.selected = keep;
    }
    this.home = frame(this.plan.die, W, H, { top: margin, right: margin, bottom: margin, left: margin }, MAX_SCALE);
    if (this.marks.selected >= 0) {
      this.holdFunction(this.marks.selected);
      this.showFunction(this.marks.selected, true);
    } else if (wasHome) this.jump(this.home);
    else if (place?.module && (fresh || this.aim)) {
      // The plan may be a new one: find the same place in it.
      const { module, block } = place;
      const id = this.fw.modules[module.id].id;
      if (block) this.showClass(id, block.name);
      else this.showModule(id);
      if (this.flying) this.jump(this.flying.to);
    } else {
      this.limit(this.goal);
      this.jump(this.goal);
    }
    if (first && !reducedMotion() && this.marks.selected < 0 && !this.waiting.length) {
      // The opening move: pull back from the blocks to the whole chip.
      this.cam = { x: this.home.x - this.plan.die.w * 0.07, y: this.home.y, k: this.home.k * 1.9 };
      this.fly(this.home, 600);
    }
    for (const run of this.waiting.splice(0)) run();
    this.draw();
  }

  private createRenderer(): Renderer {
    let canvas = this.base;
    if (this.el.dataset.renderer !== "2d") {
      try {
        const gl = createGl(canvas, this.scene);
        if (gl) {
          this.el.dataset.renderer = "webgl2";
          return gl;
        }
      } catch (err) {
        console.warn("WebGL2 drawing failed, using canvas 2D.", err);
        const next = canvas.cloneNode() as HTMLCanvasElement;
        canvas.replaceWith(next);
        canvas = next;
      }
    }
    this.el.dataset.renderer = "2d";
    return createPainter(canvas, this.scene);
  }

  /** Stops drawing while another page is shown. */
  setActive(active: boolean): void {
    this.active = active;
    if (active) this.wake();
    else this.hideTip();
  }

  private wake(): void {
    if (!this.frameId && this.W && this.active) {
      this.last = performance.now();
      this.frameId = requestAnimationFrame(this.tick);
    }
  }

  private readonly tick = (now: number): void => {
    this.frameId = 0;
    const dt = Math.min(60, now - this.last);
    this.last = now;
    let busy = false;
    if (this.flying) {
      const t = Math.min(1, (now - this.flying.start) / this.flying.ms);
      const at = this.flying.path.at(easeOut(t));
      this.cam = at;
      this.goal = { ...this.flying.to };
      busy = t < 1;
      if (!busy) {
        this.cam = { ...this.flying.to };
        this.flying = null;
      }
    } else {
      if (this.spin) {
        this.goal.x -= (this.spin.x * dt) / this.goal.k;
        this.goal.y -= (this.spin.y * dt) / this.goal.k;
        const f = 0.5 ** (dt / 70);
        this.spin.x *= f;
        this.spin.y *= f;
        if (Math.hypot(this.spin.x, this.spin.y) < 0.02) this.spin = null;
        this.limit(this.goal);
      }
      const f = reducedMotion() ? 1 : 1 - 0.5 ** ((dt / EASE_MS) * 2);
      const dk = Math.log(this.goal.k / this.cam.k);
      const dx = this.goal.x - this.cam.x;
      const dy = this.goal.y - this.cam.y;
      busy = !!this.spin || Math.abs(dk) > 0.0008 || Math.hypot(dx, dy) * this.goal.k > 0.15;
      if (busy) {
        // Keep the zoom centre fixed while the scale eases.
        const k = this.cam.k * Math.exp(dk * f);
        const u = Math.abs(dk) > 1e-6 ? (1 / this.cam.k - 1 / k) / (1 / this.cam.k - 1 / this.goal.k) : f;
        this.cam = { x: this.cam.x + dx * u, y: this.cam.y + dy * u, k };
      } else this.cam = { ...this.goal };
    }
    // A slow graphics chip draws fewer pixels while moving and the full number at rest.
    if (busy) {
      this.slow = dt > 24 ? this.slow + 1 : Math.max(0, this.slow - 1);
      if (this.slow > 5 && this.quality > 0.4) {
        this.quality *= 0.7;
        this.slow = 0;
      }
    }
    this.draw(busy ? this.quality : 1);
    if (busy) this.wake();
    else if (this.roaming && !this.pointers.size) {
      this.roaming = false;
      this.on.rest(this.at());
    }
  };

  private draw(quality = 1): void {
    if (!this.W) return;
    const ratio = Math.min(2, devicePixelRatio || 1);
    this.renderer.draw(this.cam, this.W, this.H, ratio * quality);
    this.ink.draw(this.cam, this.W, this.H, ratio, this.marks);
    this.on.move(this.at(), this.cam.k);
  }

  /** The place that was opened, or else the block and class in the middle of the view, as far as they fill it. */
  at(): Focus {
    if (this.aim) return this.aim;
    const hit = hitTest(this.plan, this.cam.x - (this.inset.right - this.inset.left) / 2 / this.cam.k, this.cam.y);
    const fills = (r: Rect | null): boolean => !!r && (r.w * this.cam.k > this.W * 0.45 || r.h * this.cam.k > this.H * 0.6);
    const module = fills(hit.module) ? hit.module : null;
    const block = module && fills(hit.block) ? hit.block : null;
    return { module, block, fn: -1 };
  }

  /** The reader takes the camera: from now on the place is what the camera shows, unless a function is open. */
  private roam(): void {
    if (this.marks.selected >= 0) return;
    this.aim = null;
    this.roaming = true;
  }

  private hold(at: Focus): void {
    this.aim = at;
    this.roaming = false;
    // The breadcrumb takes room at the top, so it is written before the camera looks for its place.
    this.on.move(at, this.cam.k);
    this.setInset(this.covered);
  }

  private holdFunction(i: number): Focus {
    const block = this.plan.blocks[this.plan.blockOf[i]];
    const at = { module: this.plan.modules.find((m) => m.id === block.module) ?? null, block, fn: i };
    this.hold(at);
    return at;
  }

  /** Numbers for the blocks, by module index, or null to write names only. */
  setNumbers(numbers: Map<number, number> | null): void {
    this.numbers = numbers;
    if (this.ink) this.ink.numbers = numbers;
    this.wake();
  }

  // ---------- camera ----------

  private limit(c: Camera): void {
    c.k = Math.min(MAX_SCALE, Math.max(this.home.k, c.k));
    const free = Math.min(1, Math.log(c.k / this.home.k) / 0.5);
    const { w, h } = this.plan.die;
    c.x = Math.min(w, Math.max(0, c.x)) * free + this.home.x * (1 - free);
    c.y = Math.min(h, Math.max(0, c.y)) * free + this.home.y * (1 - free);
  }

  private jump(c: Camera): void {
    this.flying = null;
    this.spin = null;
    this.cam = { ...c };
    this.goal = { ...c };
    this.wake();
  }

  private fly(to: Camera, ms?: number): void {
    if (reducedMotion()) {
      this.jump(to);
      return;
    }
    const path = flight(this.cam, to, this.W);
    if (path.length < 1e-3) {
      this.jump(to);
      return;
    }
    this.spin = null;
    this.wake();
    this.flying = { path, to, start: performance.now(), ms: ms ?? Math.min(600, 260 + path.length * 90) };
    this.goal = { ...to };
  }

  /** Zooms by a factor around a point of the stage, by default its middle. */
  zoomBy(factor: number, px = this.W / 2, py = this.H / 2): void {
    this.roam();
    if (this.flying) {
      this.goal = { ...this.cam };
      this.flying = null;
    }
    const from = this.goal;
    const k = Math.min(MAX_SCALE, Math.max(this.home.k, from.k * factor));
    const ux = from.x + (px - this.W / 2) / from.k;
    const uy = from.y + (py - this.H / 2) / from.k;
    this.goal = { x: ux - (px - this.W / 2) / k, y: uy - (py - this.H / 2) / k, k };
    this.limit(this.goal);
    this.wake();
  }

  fit(): void {
    this.hold(NOWHERE);
    if (this.W) this.fly(this.home);
  }

  get isHome(): boolean {
    return this.goal.k <= this.home.k * 1.02;
  }

  /** Tells which edges of the stage are covered. Asked again after each layout, when the covering panel has its size. */
  setInset(covered: () => Partial<{ top: number; right: number; bottom: number; left: number }>): void {
    this.covered = covered;
    this.inset = { top: 0, right: 0, bottom: 0, left: 0, ...covered() };
  }

  showRect(r: Rect, pad = 24, max = MAX_SCALE): void {
    const i = this.inset;
    this.fly(frame(r, this.W, this.H, { top: i.top + pad, right: i.right + pad, bottom: i.bottom + pad, left: i.left + pad }, max));
  }

  showModule(id: string): boolean {
    const m = this.plan.modules.find((q) => this.fw.modules[q.id].id === id);
    if (m) {
      const at = { module: m, block: null, fn: -1 };
      this.hold(at);
      // After Enter the keyboard is already on a class of the block.
      if (this.cursor.module !== m || this.cursor.fn >= 0) this.setCursor(at, false);
      this.showRect(m, 16);
    }
    return !!m;
  }

  showClass(module: string, name: string): boolean {
    const m = this.plan.modules.find((q) => this.fw.modules[q.id].id === module);
    const b = m?.classes.find((c) => c.name === name);
    if (m && b) {
      const at = { module: m, block: b, fn: -1 };
      this.hold(at);
      if (this.cursor.block !== b) this.setCursor(at, false);
      this.showRect(b, 40, 14);
    }
    return !!b;
  }

  showGroup(groups: ModuleGroup[]): void {
    const list = this.plan.modules.filter((m) => groups.includes(m.group));
    if (!list.length) return;
    const x = Math.min(...list.map((m) => m.x));
    const y = Math.min(...list.map((m) => m.y));
    this.roam();
    this.showRect({ x, y, w: Math.max(...list.map((m) => m.x + m.w)) - x, h: Math.max(...list.map((m) => m.y + m.h)) - y }, 16);
  }

  private showFunction(i: number, instant = false): void {
    const c = cellRect(this.plan, i);
    const n = this.inset;
    // Leave room around the cell, so that its neighbours tell where it is.
    const pad = Math.min(this.W - n.left - n.right, this.H - n.top - n.bottom) * 0.2;
    const to = frame(c, this.W, this.H, { top: n.top + pad, right: n.right + pad, bottom: n.bottom + pad, left: n.left + pad }, 26);
    if (instant) this.jump(to);
    else this.fly(to);
  }

  /** Marks a function and flies to it; -1 clears the mark and leaves the camera where it is. */
  select(i: number, travel = true): void {
    this.marks.selected = i;
    this.marks.traces = [];
    if (i >= 0 && this.W) {
      this.cursor = this.holdFunction(i);
      this.marks.cursor = null;
      if (travel) this.showFunction(i);
    }
    this.wake();
  }

  /** Takes the class of the open function as the place, without moving the camera. */
  leaveFunction(): Focus {
    const { module, block } = this.at();
    this.hold({ module, block, fn: -1 });
    return this.at();
  }

  /** Speaks a sentence to screen readers. */
  say(text: string): void {
    this.live.textContent = text;
  }

  setTraces(list: number[]): void {
    this.marks.traces = list;
    this.wake();
  }

  /** The whole die as a picture, for printing. */
  async picture(width: number): Promise<Blob | null> {
    const { w, h: height } = this.plan.die;
    const k = width / (w * 1.06);
    const H = Math.round(height * 1.06 * k * 1.02);
    const canvas = document.createElement("canvas");
    const scale = 2;
    let r: Renderer | null = null;
    try {
      r = createGl(canvas, this.scene);
    } catch {
      r = null;
    }
    r ??= createPainter(canvas, this.scene);
    const cam = { x: w / 2, y: height / 2, k: k / scale };
    r.draw(cam, width / scale, H / scale, scale);
    const out = document.createElement("canvas");
    out.width = width;
    out.height = H;
    const ctx = out.getContext("2d") as CanvasRenderingContext2D;
    ctx.drawImage(canvas, 0, 0);
    const layer = document.createElement("canvas");
    new Ink(layer, this.fw, this.plan).draw(cam, width / scale, H / scale, scale, { hover: -1, selected: -1, hoverBlock: null, cursor: null, focused: false, traces: [] });
    ctx.drawImage(layer, 0, 0);
    r.dispose();
    return new Promise((done) => out.toBlob(done, "image/png"));
  }

  // ---------- pointer ----------

  private hit(ev: { clientX: number; clientY: number }): Hit & { px: number; py: number } {
    const r = this.el.getBoundingClientRect();
    const px = ev.clientX - r.left;
    const py = ev.clientY - r.top;
    return { ...hitTest(this.plan, this.cam.x + (px - this.W / 2) / this.cam.k, this.cam.y + (py - this.H / 2) / this.cam.k), px, py };
  }

  private listen(): void {
    const el = this.el;
    let down: { x: number; y: number; t: number; moved: boolean; cam: Camera; pinch: number } | null = null;
    let trail: { x: number; y: number; t: number }[] = [];
    const spread = (): number => {
      const [a, b] = [...this.pointers.values()];
      return b ? Math.hypot(a.x - b.x, a.y - b.y) : 0;
    };
    const middle = (): { x: number; y: number } => {
      const all = [...this.pointers.values()];
      return { x: all.reduce((s, p) => s + p.x, 0) / all.length, y: all.reduce((s, p) => s + p.y, 0) / all.length };
    };
    const start = (moved: boolean): void => {
      const m = middle();
      down = { x: m.x, y: m.y, t: performance.now(), moved, cam: { ...this.cam }, pinch: spread() };
    };
    el.addEventListener(
      "wheel",
      (ev) => {
        const out = ev.deltaY > 0;
        // At chip scale the wheel scrolls the page on to the story. Pinching on a trackpad always zooms.
        if (out && this.isHome && !ev.ctrlKey && ev.timeStamp - this.lastWheel > 260) return;
        ev.preventDefault();
        this.lastWheel = ev.timeStamp;
        const step = ev.deltaMode === 1 ? ev.deltaY * 18 : ev.deltaY;
        const r = el.getBoundingClientRect();
        this.zoomBy(Math.exp(-Math.max(-160, Math.min(160, step)) * (ev.ctrlKey ? 0.011 : 0.0028)), ev.clientX - r.left, ev.clientY - r.top);
        this.hideTip();
      },
      { passive: false },
    );
    el.addEventListener("pointerdown", (ev) => {
      if (ev.button > 0) return;
      this.pointers.set(ev.pointerId, { x: ev.clientX, y: ev.clientY });
      this.spin = null;
      if (this.flying) {
        this.flying = null;
        this.goal = { ...this.cam };
      }
      trail = [];
      start(this.pointers.size > 1);
      this.hideTip();
    });
    el.addEventListener("pointermove", (ev) => {
      const p = this.pointers.get(ev.pointerId);
      if (!p || !down) {
        if (ev.pointerType !== "touch") this.hover(ev);
        return;
      }
      p.x = ev.clientX;
      p.y = ev.clientY;
      const m = middle();
      if (!down.moved && Math.hypot(m.x - down.x, m.y - down.y) < 5) return;
      if (!down.moved) {
        down.moved = true;
        this.roam();
        el.setPointerCapture(ev.pointerId);
        el.classList.add("dragging");
      }
      const zoom = down.pinch && this.pointers.size > 1 ? spread() / down.pinch : 1;
      const r = el.getBoundingClientRect();
      const k = Math.min(MAX_SCALE, Math.max(this.home.k * 0.92, down.cam.k * zoom));
      // The point that was between the fingers stays between the fingers.
      const ux = down.cam.x + (down.x - r.left - this.W / 2) / down.cam.k;
      const uy = down.cam.y + (down.y - r.top - this.H / 2) / down.cam.k;
      const next = { x: ux - (m.x - r.left - this.W / 2) / k, y: uy - (m.y - r.top - this.H / 2) / k, k };
      if (this.pointers.size > 1 || !this.isHome) {
        this.limit(next);
        this.goal = next;
        this.cam = { ...next };
        this.touchMode();
        this.wake();
      }
      trail.push({ x: m.x, y: m.y, t: ev.timeStamp });
      if (trail.length > 6) trail.shift();
    });
    const end = (ev: PointerEvent): void => {
      if (!this.pointers.delete(ev.pointerId)) return;
      el.classList.remove("dragging");
      if (this.pointers.size) {
        start(true);
        return;
      }
      const was = down;
      down = null;
      if (this.roaming) this.wake();
      if (!was || ev.type === "pointercancel") return;
      if (was.moved) {
        const a = trail[0];
        const b = trail.at(-1);
        if (a && b && b.t > a.t && ev.timeStamp - b.t < 60 && !was.pinch && !this.isHome && !reducedMotion()) {
          this.spin = { x: (b.x - a.x) / (b.t - a.t), y: (b.y - a.y) / (b.t - a.t) };
          this.wake();
        }
        return;
      }
      this.click(ev);
    };
    el.addEventListener("pointerup", end);
    el.addEventListener("pointercancel", end);
    el.addEventListener("pointerleave", () => {
      this.hideTip();
      this.marks.hover = -1;
      this.marks.hoverBlock = null;
      this.wake();
    });
    el.addEventListener("dblclick", (ev) => {
      const r = el.getBoundingClientRect();
      this.zoomBy(2.4, ev.clientX - r.left, ev.clientY - r.top);
    });
    el.addEventListener("keydown", (ev) => this.key(ev));
    el.addEventListener("focus", () => {
      this.marks.focused = el.matches(":focus-visible");
      if (this.marks.focused && !this.marks.cursor) this.setCursor(this.cursor.module ? this.cursor : { module: this.plan.modules[0], block: null, fn: -1 });
      this.wake();
    });
    el.addEventListener("blur", () => {
      this.marks.focused = false;
      this.wake();
    });
  }

  /** One finger scrolls the page at chip scale and pans the die once zoomed in. */
  private touchMode(): void {
    this.el.style.touchAction = this.isHome ? "pan-y" : "none";
  }

  private hover(ev: PointerEvent): void {
    const hit = this.hit(ev);
    if (hit.fn !== this.marks.hover || hit.block !== this.marks.hoverBlock) {
      this.marks.hover = hit.fn;
      this.marks.hoverBlock = hit.block;
      this.wake();
    }
    this.el.classList.toggle("over", hit.fn >= 0);
    if (hit.pad) this.showTip(hit.px, hit.py, hit.pad.lib.soname, `${hit.pad.lib.version}. ${hit.pad.lib.doc}`);
    else if (hit.fn >= 0) {
      const s = this.fw.status[hit.fn];
      this.showTip(hit.px, hit.py, bareName(this.fw.name[hit.fn]), `${bytes(this.fw.size[hit.fn])}, ${isMatched(s) ? "matched" : STATUS_TEXT[s].toLowerCase()}, ${hit.module?.label ?? ""}`, s);
    } else if (hit.module) this.showTip(hit.px, hit.py, hit.block ? hit.block.name : hit.module.label, hit.block ? `${num(hit.block.fns.length)} functions in ${hit.module.label}` : this.fw.modules[hit.module.id].doc);
    else this.hideTip();
  }

  private showTip(x: number, y: number, title: string, text: string, status = -1): void {
    this.tip.replaceChildren(h("b", {}, title), h("span", { class: status < 0 ? "" : `status s${status}` }, text));
    this.tip.hidden = false;
    const w = this.tip.offsetWidth;
    const hh = this.tip.offsetHeight;
    this.tip.style.transform = `translate(${Math.round(Math.max(8, Math.min(x + 16, this.W - w - 8)))}px, ${Math.round(y + 20 + hh > this.H ? Math.max(8, y - hh - 14) : y + 20)}px)`;
  }
  private hideTip(): void {
    this.tip.hidden = true;
  }

  private click(ev: PointerEvent): void {
    const hit = this.hit(ev);
    if (!hit.module) return;
    const c = hit.fn >= 0 ? cellRect(this.plan, hit.fn) : null;
    const finger = ev.pointerType === "touch" ? 22 : 7;
    const big = c && Math.min(c.w, c.h) * this.cam.k >= finger && c.w * c.h * this.cam.k ** 2 >= finger * finger * 1.4;
    if (hit.fn >= 0 && big) this.on.select(hit.fn);
    else if (hit.block && (Math.min(hit.block.w, hit.block.h) * this.cam.k > 34 || contains(this.framed(), hit.block.x, hit.block.y))) this.on.open({ module: hit.module, block: hit.block, fn: -1 });
    else this.on.open({ module: hit.module, block: null, fn: -1 });
    this.touchMode();
  }
  private framed(): Rect {
    const at = this.at();
    return at.module ?? { x: 0, y: 0, w: 0, h: 0 };
  }

  // ---------- keyboard ----------

  private setCursor(to: Focus, speak = true): void {
    this.cursor = to;
    this.marks.cursor = to.fn >= 0 ? cellRect(this.plan, to.fn) : (to.block ?? to.module);
    if (speak) this.live.textContent = this.describe(to);
    this.wake();
  }

  private describe(f: Focus): string {
    if (f.fn >= 0) return `${bareName(this.fw.name[f.fn])}. ${bytes(this.fw.size[f.fn])} at ${hex(this.fw.va[f.fn])}. ${STATUS_TEXT[this.fw.status[f.fn]]}. Press Enter to open the details.`;
    if (f.block) return `${f.block.name}. ${num(f.block.fns.length)} functions, ${bytes(f.block.bytes)}. Press Enter to zoom in.`;
    if (f.module) return `${f.module.label}, ${GROUP_LABEL[f.module.group]}. ${bytes(f.module.bytes)}, ${percent(f.module.matched, f.module.bytes, 0)} matched. Press Enter to zoom in.`;
    return "Whole chip.";
  }

  /** Nearest rectangle in a direction, preferring one that lies straight ahead. */
  private neighbour(from: Rect, list: { r: Rect; at: Focus }[], dx: number, dy: number): Focus | null {
    let best: Focus | null = null;
    let score = Number.POSITIVE_INFINITY;
    const cx = from.x + from.w / 2;
    const cy = from.y + from.h / 2;
    for (const { r, at } of list) {
      const ahead = dx ? dx * (r.x + r.w / 2 - cx) : dy * (r.y + r.h / 2 - cy);
      if (ahead <= 1e-3 || r === from) continue;
      const gap = dx ? (dx > 0 ? r.x - from.x - from.w : from.x - r.x - r.w) : dy > 0 ? r.y - from.y - from.h : from.y - r.y - r.h;
      const aside = dx ? Math.max(0, r.y - cy, cy - r.y - r.h) : Math.max(0, r.x - cx, cx - r.x - r.w);
      const s = Math.max(0, gap) + aside * 2.5 + ahead * 0.05;
      if (gap > -1e-2 && s < score) {
        score = s;
        best = at;
      }
    }
    return best;
  }

  private siblings(): { r: Rect; at: Focus }[] {
    const { module, block, fn } = this.cursor;
    if (block && fn >= 0) return block.fns.map((f) => ({ r: cellRect(this.plan, f), at: { module, block, fn: f } }));
    if (module && block) return module.classes.map((b) => ({ r: b, at: { module, block: b, fn: -1 } }));
    return this.plan.modules.map((m) => ({ r: m, at: { module: m, block: null, fn: -1 } }));
  }

  private keepInView(): void {
    const r = this.marks.cursor;
    if (!r) return;
    const k = this.goal.k;
    const x = (r.x + r.w / 2 - this.goal.x) * k;
    const y = (r.y + r.h / 2 - this.goal.y) * k;
    if (Math.abs(x) > this.W / 2 - 60 - this.inset.right || Math.abs(y) > this.H / 2 - 40) {
      this.roam();
      this.fly({ ...this.goal, x: r.x + r.w / 2 + this.inset.right / 2 / k, y: r.y + r.h / 2 });
    }
  }

  private key(ev: KeyboardEvent): void {
    if (ev.ctrlKey || ev.metaKey || ev.altKey) return;
    const dir: Record<string, [number, number]> = { ArrowLeft: [-1, 0], ArrowRight: [1, 0], ArrowUp: [0, -1], ArrowDown: [0, 1] };
    this.marks.focused = true;
    const d = dir[ev.key];
    if (d) {
      ev.preventDefault();
      if (ev.shiftKey) {
        this.roam();
        this.goal.x += (d[0] * this.W * 0.2) / this.goal.k;
        this.goal.y += (d[1] * this.H * 0.2) / this.goal.k;
        this.limit(this.goal);
        this.wake();
        return;
      }
      const from = this.marks.cursor ?? this.plan.modules[0];
      const next = this.neighbour(from, this.siblings(), d[0], d[1]);
      if (next) {
        this.setCursor(next);
        this.keepInView();
      }
      return;
    }
    if (ev.key === "+" || ev.key === "=") this.zoomBy(1.6);
    else if (ev.key === "-" || ev.key === "_") this.zoomBy(1 / 1.6);
    else if (ev.key === "0" || ev.key === "Home") this.on.open(NOWHERE);
    else if (ev.key === "Enter" || ev.key === " ") {
      const { module, block, fn } = this.cursor;
      if (fn >= 0) this.on.select(fn);
      else if (block) {
        const first = [...block.fns].sort((a, b) => this.fw.size[b] - this.fw.size[a])[0];
        this.setCursor({ module, block, fn: first });
        this.on.open({ module, block, fn: -1 });
      } else if (module) {
        this.setCursor({ module, block: module.classes[0], fn: -1 });
        this.on.open({ module, block: null, fn: -1 });
      } else this.setCursor({ module: this.plan.modules[0], block: null, fn: -1 });
    } else if (ev.key === "Escape" || ev.key === "Backspace") {
      const { module, block, fn } = this.cursor;
      if (this.marks.selected >= 0) this.on.select(-1);
      else if (fn >= 0 && module) {
        this.setCursor({ module, block, fn: -1 });
        this.on.open({ module, block: null, fn: -1 });
      } else if (block) {
        this.setCursor({ module, block: null, fn: -1 });
        this.on.open(NOWHERE);
      } else if (!this.isHome) this.on.open(NOWHERE);
      else return;
    } else return;
    ev.preventDefault();
  }
}
