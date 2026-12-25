export type Child = Node | string | null | undefined | false;
export type Attrs = Record<string, string | number | boolean | ((e: never) => void) | undefined>;

export const REPO = "https://github.com/maci0/ad5m-decomp";
const SVG_NS = "http://www.w3.org/2000/svg";

function fill(el: Element, attrs: Attrs, kids: Child[]): void {
  for (const [k, v] of Object.entries(attrs)) {
    if (v === undefined || v === false) continue;
    if (typeof v === "function") el.addEventListener(k.slice(2), v as unknown as EventListener);
    else el.setAttribute(k, v === true ? "" : String(v));
  }
  for (const c of kids) if (c) el.append(c);
}

export function h<K extends keyof HTMLElementTagNameMap>(tag: K, attrs: Attrs = {}, ...kids: Child[]): HTMLElementTagNameMap[K] {
  const el = document.createElement(tag);
  fill(el, attrs, kids);
  return el;
}

export function s<K extends keyof SVGElementTagNameMap>(tag: K, attrs: Attrs = {}, ...kids: Child[]): SVGElementTagNameMap[K] {
  const el = document.createElementNS(SVG_NS, tag);
  fill(el, attrs, kids);
  return el;
}

// One icon set: 16 px grid, 1.5 px stroke, square caps, 45 degree cuts.
const ICONS = {
  search: "M7 2.5a4.5 4.5 0 1 0 0 9a4.5 4.5 0 0 0 0-9M10.3 10.3L14 14",
  plus: "M8 2.5v11M2.5 8h11",
  minus: "M2.5 8h11",
  fit: "M2.5 6V2.5H6M10 2.5h3.5V6M13.5 10v3.5H10M6 13.5H2.5V10",
  close: "M3.5 3.5l9 9M12.5 3.5l-9 9",
  menu: "M2 4h12M2 8h12M2 12h12",
  list: "M5.5 3.5H14M5.5 8H14M5.5 12.5H14M2 3.5h.5M2 8h.5M2 12.5h.5",
  chip: "M4.5 4.5h7v7h-7zM6.5 2v2.5M9.5 2v2.5M6.5 11.5V14M9.5 11.5V14M2 6.5h2.5M2 9.5h2.5M11.5 6.5H14M11.5 9.5H14",
  right: "M2.5 8h11M9 3.5L13.5 8L9 12.5",
  left: "M13.5 8h-11M7 3.5L2.5 8L7 12.5",
  down: "M8 2.5v11M3.5 9L8 13.5L12.5 9",
  out: "M6 3H3v10h10v-3M8.5 7.5L13.5 2.5M9.5 2.5h4v4",
  chevron: "M4 6l4 4l4-4",
  play: "M4.5 2.5v11l8-5.5z",
  pause: "M5 3v10M11 3v10",
  undo: "M6 3L2.5 6.5L6 10M3 6.5h6.5l3.5 3.5v3.5",
  reset: "M13 8a5 5 0 1 1-1.8-3.8M13 2v3.5H9.5",
  link: "M7 4.5L9 2.5h3l1.5 1.5v3L11.5 9M9 11.5L7 13.5H4L2.5 12V9L4.5 7M6 10l4-4",
  check: "M2.5 8.5l3.5 3.5l7.5-8",
  fsm: "M2 5.5h4v5H2zM10 5.5h4v5h-4zM6 7h4M6 9h4",
  sequence: "M2 2.5h5v3H2zM5 6.5h5v3H5zM9 10.5h5v3H9z",
  dispatcher: "M2 6.5h3v3H2zM5 8h3M8 3v10M8 3h6M8 8h6M8 13h6",
  lifecycle: "M4.5 2.5h7l2 2v7l-2 2h-7l-2-2v-3M2.5 11.5l0-3l-1.5 1.5M2.5 8.5L4 10",
  protocol: "M2 4.5h11M10.5 2L13 4.5M14 11.5H3M5.5 9L3 11.5",
  flags: "M3 14V2.5h9l-2 3l2 3H3",
  bug: "M5.5 5.5h5v6l-2.5 2l-2.5-2zM6 5.5L4.5 2.5M10 5.5L11.5 2.5M5.5 8.5H2M10.5 8.5H14M5.5 11L2.5 13M10.5 11L13.5 13",
  lock: "M3.5 7h9v6.5h-9zM5.5 7V4.5L7 2.5h2l1.5 2V7M8 9.5v2",
  odd: "M5 5.5V4l1.5-1.5h3L11 4v2L8 8.5V10M8 12.5v.5",
  unused: "M2.5 2.5h11v11h-11zM2.5 13.5l11-11",
  stop: "M5.5 2h5L14 5.5v5L10.5 14h-5L2 10.5v-5zM5.8 5.8l4.4 4.4M10.2 5.8l-4.4 4.4",
  warning: "M8 2l6.5 12h-13zM8 6.5V10M8 11.8v.4",
  depends: "M8 1.5L14.5 8L8 14.5L1.5 8zM8 5v3.5M8 10.5v.5",
  medium: "M2.5 2.5h11v11h-11zM5 8h6",
} as const;
export type IconName = keyof typeof ICONS;

export function icon(name: IconName, label?: string): SVGSVGElement {
  const el = s("svg", { class: "icon", viewBox: "0 0 16 16", ...(label ? { role: "img", "aria-label": label } : { "aria-hidden": "true" }) });
  el.append(s("path", { d: ICONS[name] }));
  return el;
}

export const num = (n: number): string => n.toLocaleString("en-US");
export const hex = (n: number, width = 8): string => `0x${n.toString(16).padStart(width, "0")}`;
export const plural = (n: number, one: string, many = `${one}s`): string => `${num(n)} ${n === 1 ? one : many}`;

export function percent(part: number, whole: number, digits = 1): string {
  if (!whole) return "0%";
  const scale = 10 ** digits;
  let p = Math.round((part / whole) * 100 * scale) / scale;
  // Never round unfinished work up to 100%.
  if (p >= 100 && part < whole) p = 100 - 1 / scale;
  return `${p.toFixed(digits).replace(/\.0+$/, "")}%`;
}

export function bytes(n: number): string {
  const units = ["B", "KiB", "MiB", "GiB"];
  let i = 0;
  let v = n;
  while (v >= 1024 && i < units.length - 1) {
    v /= 1024;
    i++;
  }
  return `${i && v < 100 ? v.toFixed(1).replace(/\.0$/, "") : num(Math.round(v))}\u00a0${units[i]}`;
}

/** Link to a repository path, `path:line` or a full URL. */
export function repoUrl(ref: string, revision = "main"): string {
  if (/^https:\/\//.test(ref)) return ref;
  const m = /^(.+?):(\d+)(?:-(\d+))?$/.exec(ref);
  const path = (m ? m[1] : ref).split("/").map(encodeURIComponent).join("/");
  return `${REPO}/blob/${encodeURIComponent(revision)}/${path}${m ? `#L${m[2]}${m[3] ? `-L${m[3]}` : ""}` : ""}`;
}

/** Lets long C++ names and paths wrap at their separators and between the words of a name. */
export function breakable(text: string): DocumentFragment {
  const f = document.createDocumentFragment();
  text.split(/(?<=::|[_/.,<]|\((?!\)))|(?<=[a-z\d])(?=[A-Z])/).forEach((part, i) => {
    if (i) f.append(h("wbr"));
    f.append(part);
  });
  return f;
}

/** An observer that calls back in the next frame, so that the callback may change sizes itself. */
export function onResize(run: () => void): ResizeObserver {
  let frame = 0;
  return new ResizeObserver((entries) => {
    if (!frame)
      frame = requestAnimationFrame(() => {
        frame = 0;
        if (entries[0].target.isConnected) run();
      });
  });
}

export const reducedMotion = (): boolean => matchMedia("(prefers-reduced-motion: reduce)").matches;

export function toast(text: string): void {
  const box = document.getElementById("toasts") as HTMLElement;
  const el = h("p", {}, text);
  box.replaceChildren(el);
  setTimeout(() => el.remove(), 6000);
}

export async function copyText(text: string, done: string): Promise<void> {
  try {
    await navigator.clipboard.writeText(text);
    toast(done);
  } catch {
    toast("The browser blocked clipboard access.");
  }
}
