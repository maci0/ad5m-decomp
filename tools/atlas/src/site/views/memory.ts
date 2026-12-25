import type { Region, Storage } from "../../contract";
import { loadStorage } from "../data";
import { type IconName, bytes, h, hex, icon, onResize, reducedMotion, s } from "../dom";
import { NotFound, type View, button, iconButton, lead, slug } from "../ui";

// Two rulers side by side: the strip on the left is true to scale, the rows on the right are readable,
// and the fans between them show how much each region was stretched or squeezed.

type MapId = keyof Storage;
type Window = { from: number; to: number };
type MapInfo = { title: string; intro: string; address: (n: number) => string; short: (n: number) => string; steps: number[]; views: (all: Region[]) => [string, Window][] };

const KIND: Record<string, { text: string; color: string }> = {
  boot: { text: "Boot", color: "#c98f52" },
  firmware: { text: "Firmware", color: "#b795f5" },
  filesystem: { text: "File system", color: "#c3d95a" },
  table: { text: "Table", color: "#f2bd4b" },
  rom: { text: "ROM", color: "#ab8f9a" },
  flash: { text: "Flash", color: "#c98f52" },
  sram: { text: "On-chip RAM", color: "#4fd6a0" },
  dram: { text: "DRAM", color: "#5fb4f0" },
  peripheral: { text: "Device registers", color: "#f58a4c" },
  core: { text: "Processor core", color: "#f0689e" },
};
const end = (r: Region): number => r.start + r.size;
const span = (list: Region[]): Window => ({ from: Math.min(...list.map((r) => r.start)), to: Math.max(...list.map(end)) });
const pow = (from: number, to: number): number[] => Array.from({ length: to - from + 1 }, (_, i) => 2 ** (from + i));

export const MAP_TITLE: Record<MapId, string> = { emmc: "eMMC storage", host: "Main processor", mcu: "Motion boards" };
export const regionHref = (map: MapId, r: Region): string => `#/memory/${map}?region=${slug(r.name)}`;

/** What the brick safety tiers of docs/board-notes/partition-map.md mean for somebody who writes to a region. */
const RISK: Record<string, { text: string; icon: IconName; doc: string }> = {
  "hard-brick tier": { text: "Very high", icon: "stop", doc: "After a bad write the printer may not start. The only repair is an eMMC reader, with the case open." },
  "boot-critical": { text: "High", icon: "warning", doc: "A damaged kernel or device tree can stop both the start and the USB recovery." },
  conditional: { text: "Depends on the file", icon: "depends", doc: "A change can be undone while SSH or the stock updater still works. Broken start scripts can require an eMMC reader." },
  medium: { text: "Medium", icon: "medium", doc: "The recorded normal start does not need this partition." },
  "safe tier": { text: "Low", icon: "check", doc: "The start does not need it, but user data can be lost." },
};

const MAPS: Record<MapId, MapInfo> = {
  emmc: {
    title: MAP_TITLE.emmc,
    intro: "The storage chip of the printer, 7.28 GiB from the first sector to the backup partition table. All of the boot chain sits in the first 1.5 percent of it.",
    address: (n) => hex(n, 9),
    short: (n) => bytes(n),
    steps: pow(9, 31),
    views: (all) => {
      const root = all.find((r) => r.name.endsWith("rootfs"));
      return root ? [["Boot chain only", { from: 0, to: root.start }]] : [];
    },
  },
  host: {
    title: MAP_TITLE.host,
    intro: "What the Allwinner T113-S3 finds at each address: its ROM and internal RAM, the registers of its devices, and 128 MB of DRAM.",
    address: (n) => hex(n),
    short: (n) => hex(n),
    steps: pow(8, 30),
    views: (all) => [
      ["ROM and internal RAM", span(all.filter((r) => r.kind === "rom" || r.kind === "sram"))],
      ["Device registers", span(all.filter((r) => r.kind === "peripheral"))],
      ["DRAM", span(all.filter((r) => r.kind === "dram"))],
    ],
  },
  mcu: {
    title: MAP_TITLE.mcu,
    intro: "Both boards carry a Nationstech N32G455 microcontroller, so they share one address map. Only the contents of flash differ.",
    address: (n) => hex(n),
    short: (n) => hex(n),
    steps: pow(8, 30),
    views: (all) => [
      ["Flash", span(all.filter((r) => r.kind === "flash"))],
      ["Device registers", span(all.filter((r) => r.kind === "peripheral"))],
      ["Processor core", span(all.filter((r) => r.kind === "core"))],
    ],
  },
};

export async function memory(params: string[], query: URLSearchParams): Promise<View> {
  const storage = await loadStorage();
  const id = (params[1] ?? "emmc") as MapId;
  const info = MAPS[id];
  if (!info) throw new NotFound(`There is no memory map named "${id}".`);
  const chart = map(info, storage[id], query.get("region"));
  const tabs = h("nav", { class: "tabs", "aria-label": "Memory maps" }, ...(Object.keys(MAPS) as MapId[]).map((k) => h("a", { href: `#/memory/${k}`, "aria-current": k === id ? "page" : undefined }, MAPS[k].title)));
  // On a phone the row scrolls sideways; bring the open tab to its middle.
  requestAnimationFrame(() => {
    const open = tabs.querySelector<HTMLElement>("[aria-current]");
    if (open) tabs.scrollLeft = open.offsetLeft - tabs.offsetLeft - (tabs.clientWidth - open.offsetWidth) / 2;
  });
  return {
    title: info.title,
    node: h(
      "div",
      { class: "page memory" },
      lead("Memory", info.intro),
      tabs,
      chart.node,
    ),
    done: chart.done,
  };
}

function map(info: MapInfo, regions: Region[], asked: string | null): { node: HTMLElement; done: () => void } {
  const all = [...regions].sort((a, b) => a.start - b.start || b.size - a.size);
  const whole = span(all);
  let view: Window = { ...whole };
  let goal: Window = { ...whole };
  let frame = 0;
  const color = (r: Region): string => KIND[r.kind]?.color ?? "#ab8f9a";
  const tiers = all.some((r) => r.tier);

  const rows = all.map((r) => {
    const row = h(
      "li",
      { class: `region${r.used ? "" : " idle"}${r.size ? "" : " point"}`, style: `--c:${color(r)};--tall:${r.size ? Math.round(Math.max(0, Math.log2(r.size) - 8) * 1.6) : 0}px` },
      h("i", { class: "block", "aria-hidden": "true" }),
      h("div", { class: "what" }, h("h3", {}, r.name), h("p", {}, r.doc)),
      h("div", { class: "where" }, h("code", {}, info.address(r.start)), h("span", {}, r.size ? bytes(r.size) : "Size not recorded")),
      h("div", { class: "kind" }, h("span", {}, KIND[r.kind]?.text ?? r.kind, r.used ? "" : ", not used"), r.tier ? h("small", { class: "risk", title: RISK[r.tier]?.doc }, icon(RISK[r.tier]?.icon ?? "depends"), `Write risk: ${(RISK[r.tier]?.text ?? r.tier).toLowerCase()}`) : null),
    );
    if (r.size) {
      const b = iconButton(`Zoom the scale to ${r.name}`, "plus", () => {
        const pad = r.size * 0.25;
        set({ from: r.start - pad, to: end(r) + pad });
      });
      b.classList.add("zoom-to");
      row.append(b);
    } else row.append(h("span"));
    return row;
  });
  const list = h("ol", { class: "regions" }, ...rows);
  const wanted = asked ? rows[all.findIndex((r) => slug(r.name) === asked)] : undefined;
  if (wanted) {
    wanted.setAttribute("aria-current", "true");
    wanted.tabIndex = -1;
    requestAnimationFrame(() => {
      wanted.scrollIntoView({ block: "center" });
      wanted.focus({ preventScroll: true });
    });
  }
  const svg = s("svg", { class: "scale", tabindex: 0, role: "group", "aria-label": "Scale strip. Up and down arrows move, plus and minus zoom, zero shows the whole map." });
  const over = h("i", { class: "over-window" });
  const overview = h("div", { class: "overview", "aria-hidden": "true" }, ...all.filter((r) => r.size).map((r) => h("i", { style: `left:${pct(r.start)};width:${((r.size / (whole.to - whole.from)) * 100).toFixed(4)}%;background:${color(r)}` })), over);
  const range = h("output", { class: "range" });
  function pct(n: number): string {
    return `${(((n - whole.from) / (whole.to - whole.from)) * 100).toFixed(4)}%`;
  }

  // ---------- window ----------

  const minimum = 512;
  const clamp = (w: Window): Window => {
    const full = whole.to - whole.from;
    const size = Math.min(full, Math.max(minimum, w.to - w.from));
    const mid = (w.from + w.to) / 2;
    const from = Math.min(whole.to - size, Math.max(whole.from, mid - size / 2));
    return { from, to: from + size };
  };
  const set = (w: Window, now = false): void => {
    goal = clamp(w);
    if (now || reducedMotion()) view = { ...goal };
    if (!frame) frame = requestAnimationFrame(tick);
  };
  const zoom = (f: number, at = 0.5): void => {
    const size = goal.to - goal.from;
    const pin = goal.from + size * at;
    set({ from: pin - size * f * at, to: pin + size * f * (1 - at) });
  };
  const slide = (f: number): void => {
    const d = (goal.to - goal.from) * f;
    set({ from: goal.from + d, to: goal.to + d });
  };
  const tick = (): void => {
    frame = 0;
    const f = 0.2;
    view.from += (goal.from - view.from) * f;
    view.to += (goal.to - view.to) * f;
    const size = goal.to - goal.from;
    if (Math.abs(view.from - goal.from) + Math.abs(view.to - goal.to) < size * 0.001) view = { ...goal };
    else frame = requestAnimationFrame(tick);
    draw();
  };

  // ---------- drawing ----------

  const draw = (): void => {
    const width = svg.clientWidth;
    const size = view.to - view.from;
    // A row stays while its region touches the window.
    all.forEach((r, i) => {
      rows[i].hidden = !(end(r) >= view.from && r.start <= view.to && (r.size === 0 || Math.min(end(r), view.to) - Math.max(r.start, view.from) > 0));
    });
    const height = list.offsetHeight;
    if (!width || !height) return;
    svg.setAttribute("viewBox", `0 0 ${width} ${height}`);
    svg.style.height = `${height}px`;
    const wide = width > 150;
    const x0 = wide ? 78 : 2;
    const x1 = x0 + (wide ? 54 : 26);
    const y = (n: number): number => ((n - view.from) / size) * height;
    const cut = (v: number): number => Math.min(height, Math.max(0, v));
    const out: Node[] = [s("rect", { class: "gap", x: x0, y: 0, width: x1 - x0, height })];
    if (wide) {
      const step = info.steps.find((v) => size / v <= Math.max(3, height / 90)) ?? size;
      for (let n = Math.ceil(view.from / step) * step; n <= view.to; n += step) {
        const yy = y(n);
        out.push(s("line", { class: "tick", x1: x0 - 6, x2: x0, y1: yy, y2: yy }));
        if (yy > 7 && yy < height - 4) out.push(s("text", { class: "tick-text", x: x0 - 10, y: yy + 3.5 }, info.short(n)));
      }
    }
    all.forEach((r, i) => {
      const row = rows[i];
      if (row.hidden) return;
      const block = row.firstElementChild as HTMLElement;
      const top = block.offsetTop;
      const low = top + block.offsetHeight;
      const a = cut(y(r.start));
      const b = cut(Math.max(y(end(r)), y(r.start) + 1));
      const mid = (x1 + width) / 2;
      const c = color(r);
      if (r.size) {
        out.push(s("path", { class: "fan", fill: c, d: `M${x1},${a} C${mid},${a} ${mid},${top} ${width},${top} V${low} C${mid},${low} ${mid},${b} ${x1},${b} Z` }));
        out.push(s("rect", { class: r.used ? "true" : "true idle", x: x0, y: a, width: x1 - x0, height: b - a, fill: c }));
      } else {
        const m = (top + low) / 2;
        out.push(s("path", { class: "lead-line", stroke: c, d: `M${x1},${a} C${mid},${a} ${mid},${m} ${width},${m}` }));
        out.push(s("path", { fill: c, d: `M${x0 + 4},${a} L${x1},${a - 4} V${a + 4} Z` }));
      }
    });
    svg.replaceChildren(...out);
    over.style.left = pct(view.from);
    over.style.width = `${((size / (whole.to - whole.from)) * 100).toFixed(4)}%`;
    // The end of the movement, written once: a screen reader speaks every change of an output.
    const says = `${info.address(Math.round(goal.from))} to ${info.address(Math.round(goal.to))}, ${bytes(Math.round(goal.to - goal.from))}`;
    if (range.textContent !== says) range.textContent = says;
  };

  // ---------- input ----------

  svg.addEventListener(
    "wheel",
    (ev) => {
      if (!ev.ctrlKey && document.activeElement !== svg) return;
      ev.preventDefault();
      const r = svg.getBoundingClientRect();
      zoom(Math.exp(Math.max(-120, Math.min(120, ev.deltaY)) * 0.003), (ev.clientY - r.top) / r.height);
    },
    { passive: false },
  );
  let grip: { y: number; from: Window } | null = null;
  svg.addEventListener("pointerdown", (ev) => {
    grip = { y: ev.clientY, from: { ...goal } };
    svg.setPointerCapture(ev.pointerId);
  });
  svg.addEventListener("pointermove", (ev) => {
    if (!grip) return;
    const d = ((grip.y - ev.clientY) / svg.clientHeight) * (grip.from.to - grip.from.from);
    set({ from: grip.from.from + d, to: grip.from.to + d }, true);
  });
  const drop = (): void => {
    grip = null;
  };
  svg.addEventListener("pointerup", drop);
  svg.addEventListener("pointercancel", drop);
  svg.addEventListener("keydown", (ev) => {
    if (ev.key === "ArrowUp") slide(-0.15);
    else if (ev.key === "ArrowDown") slide(0.15);
    else if (ev.key === "+" || ev.key === "=") zoom(0.7);
    else if (ev.key === "-") zoom(1 / 0.7);
    else if (ev.key === "0") set(whole);
    else return;
    ev.preventDefault();
  });
  const watch = onResize(draw);
  watch.observe(list);
  watch.observe(svg);

  const kinds = [...new Set(all.map((r) => r.kind))];
  const node = h(
    "section",
    { class: `memmap${tiers ? " with-tiers" : ""}`, "aria-label": info.title },
    h(
      "div",
      { class: "toolbar" },
      iconButton("Zoom in", "plus", () => zoom(0.6)),
      iconButton("Zoom out", "minus", () => zoom(1 / 0.6)),
      button("Whole map", "fit", () => set(whole)),
      ...info.views(all).map(([text, w]) => button(text, null, () => set({ from: w.from, to: w.to + (w.to - w.from) * 0.02 }))),
    ),
    overview,
    range,
    h("h2", { class: "sr-only" }, "Regions"),
    h("div", { class: "memgrid" }, svg, list),
    h(
      "div",
      { class: "note mem-key" },
      h("p", {}, "The strip on the left is true to scale. The rows beside it are enlarged so that every name can be read."),
      ...kinds.flatMap((k) => [h("span", { class: "key" }, h("i", { class: "swatch", style: `--c:${KIND[k]?.color ?? "#ab8f9a"}`, "aria-hidden": "true" }), KIND[k]?.text ?? k), " "]),
      tiers
        ? h(
            "dl",
            { class: "risks" },
            ...Object.entries(RISK)
              .filter(([k]) => all.some((r) => r.tier === k))
              .flatMap(([, r]) => [h("dt", {}, icon(r.icon), `Write risk: ${r.text.toLowerCase()}`), h("dd", {}, r.doc)]),
          )
        : null,
      all.some((r) => !r.size) ? h("span", { class: "key" }, icon("left"), "Only the start address is recorded") : null,
    ),
  );
  return {
    node,
    done: () => {
      cancelAnimationFrame(frame);
      watch.disconnect();
    },
  };
}
