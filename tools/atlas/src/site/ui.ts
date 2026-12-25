import { STATUS_TEXT } from "./data";
import { type Child, type IconName, h, icon, percent } from "./dom";

// Small pieces shared by the pages.

export type View = { title: string; node: Node; done?: () => void };
export type Render = (params: string[], query: URLSearchParams) => Promise<View> | View;

export class NotFound extends Error {}

/** Splits an address such as `#/block/wifi?x=1` into its parts. */
export function parse(hash: string): { name: string; params: string[]; query: URLSearchParams } {
  const [path, query = ""] = hash.replace(/^#\/?/, "").split("?");
  const params = path.split("/").filter(Boolean).map((p) => {
    try {
      return decodeURIComponent(p);
    } catch {
      return p;
    }
  });
  return { name: params[0] ?? "", params, query: new URLSearchParams(query) };
}

/** A name as part of an address: lower case, with a hyphen for everything that is not a letter or digit. */
export const slug = (text: string): string => text.toLowerCase().replace(/[^a-z0-9]+/g, "-").replace(/^-|-$/g, "");

export function setTitle(title: string): void {
  document.title = title ? `${title} | AD5M Atlas` : "AD5M Atlas: a 3D printer's firmware, drawn as a chip";
}

export const swatch = (color: string, bare = false): HTMLElement => h("i", { class: bare ? "swatch bare" : "swatch", style: `--c:${color}`, "aria-hidden": "true" });

export const statusMark = (status: number): HTMLElement => h("i", { class: `mark s${status}`, "aria-hidden": "true" });
export const statusTag = (status: number): HTMLElement => h("span", { class: "status" }, statusMark(status), STATUS_TEXT[status]);

export function button(text: string, name: IconName | null, onclick: (e: MouseEvent) => void, attrs: Record<string, string | boolean> = {}): HTMLButtonElement {
  return h("button", { type: "button", class: "btn", onclick, ...attrs }, name && icon(name), text);
}
export function iconButton(label: string, name: IconName, onclick: (e: MouseEvent) => void, attrs: Record<string, string | boolean> = {}): HTMLButtonElement {
  return h("button", { type: "button", class: "btn square", "aria-label": label, title: label, onclick, ...attrs }, icon(name));
}

export const external = (href: string, ...kids: Child[]): HTMLElement => h("a", { href, rel: "noopener", class: "ext" }, ...kids, "\u2060", icon("out", "opens GitHub"));

/** Page heading with an introduction. */
export function lead(title: string, ...text: Child[]): HTMLElement {
  return h("header", { class: "lead" }, h("h1", {}, title), text.length ? h("p", { class: "intro" }, ...text) : null);
}

export function trail(...items: [string, string][]): HTMLElement {
  return h(
    "nav",
    { class: "trail", "aria-label": "Path" },
    h("ol", {}, ...items.map(([text, href]) => h("li", {}, h("a", { href }, text)))),
  );
}

/** A bar whose length is a share; the rest is drawn as bare silicon. */
export function bar(share: number, color: string, label: string): HTMLElement {
  return h("span", { class: "bar", role: "img", "aria-label": label }, h("i", { style: `width:${(share * 100).toFixed(2)}%;--c:${color}` }));
}

/** A bar in two levels: exact code solid, relocated code ruled, the rest bare. */
export function levels(exact: number, reloc: number, whole: number, color: string): HTMLElement {
  const w = (n: number): string => `width:${((n / whole) * 100).toFixed(2)}%;--c:${color}`;
  const label = `${percent(exact, whole)} exact, ${percent(reloc, whole)} relocated, ${percent(whole - exact - reloc, whole)} not matched`;
  return h("span", { class: "bar", role: "img", "aria-label": label, title: label }, h("i", { style: w(exact) }), h("i", { class: "reloc", style: w(reloc) }));
}

export function chips<T extends string>(label: string, options: { id: T; text: string; count?: number; color?: string; icon?: IconName }[], value: T, onchange: (v: T) => void): HTMLElement {
  const box = h("div", { class: "chips", role: "group", "aria-label": label });
  for (const o of options) {
    const b = h("button", { type: "button", class: "chip", "aria-pressed": String(o.id === value) }, o.color ? swatch(o.color) : null, o.icon ? icon(o.icon) : null, o.text, o.count === undefined ? null : h("small", {}, o.count.toLocaleString("en-US")));
    b.addEventListener("click", () => {
      for (const x of box.children) x.setAttribute("aria-pressed", String(x === b));
      onchange(o.id);
    });
    box.append(b);
  }
  return box;
}

export function field(label: string, input: HTMLElement, name: IconName = "search"): HTMLElement {
  return h("label", { class: "field" }, h("span", { class: "sr-only" }, label), icon(name), input);
}

export function empty(title: string | HTMLElement, text: string, ...actions: Child[]): HTMLElement {
  return h("div", { class: "empty" }, h("i", { class: "empty-die", "aria-hidden": "true" }), h("div", {}, typeof title === "string" ? h("h2", {}, title) : title, h("p", {}, text), actions.length ? h("div", { class: "actions" }, ...actions) : null));
}

export function select(label: string, options: [string, string][], value: string, onchange: (v: string) => void): HTMLElement {
  const el = h("select", { "aria-label": label }, ...options.map(([v, t]) => h("option", { value: v, selected: v === value }, t)));
  el.addEventListener("change", () => onchange(el.value));
  return h("span", { class: "select" }, el, icon("chevron"));
}
