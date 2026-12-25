import type { LoadError } from "./data";
import { type IconName, h, icon } from "./dom";
import { palette } from "./search";
import { NotFound, type Render, type View, empty } from "./ui";
import { classPage, classes } from "./views/classes";
import { coverage } from "./views/coverage";
import { functions } from "./views/functions";
import { graph } from "./views/graph";
import { home } from "./views/home";
import { machine } from "./views/machine";
import { machines } from "./views/machines";
import { memory } from "./views/memory";
import { curiosities, glossary, questions } from "./views/notes";
import { stack } from "./views/stack";

const PAGES: { id: string; title: string; note: string; icon: IconName; more?: boolean }[] = [
  { id: "", title: "Chip", note: "Map of every function in firmwareExe", icon: "chip" },
  { id: "machines", title: "Machines", note: "State machines you can run", icon: "fsm" },
  { id: "stack", title: "Stack", note: "All parts of the firmware, by layer", icon: "sequence" },
  { id: "memory", title: "Memory", note: "What is stored at each address", icon: "list" },
  { id: "classes", title: "Classes", note: "C++ classes and how they derive", icon: "dispatcher" },
  { id: "functions", title: "Functions", note: "Sortable table of all functions", icon: "list" },
  { id: "graph", title: "Graph", note: "Links between machines and functions", icon: "protocol" },
  { id: "coverage", title: "Coverage", note: "How much of the code is matched", icon: "check", more: true },
  { id: "curiosities", title: "Curiosities", note: "Bugs and oddities found in the code", icon: "flags", more: true },
  { id: "questions", title: "Open questions", note: "What has not been verified yet", icon: "search", more: true },
  { id: "glossary", title: "Glossary", note: "Terms used in the atlas", icon: "list", more: true },
];

const ROUTES: Record<string, Render> = { "": home, fn: home, block: home, machines, m: machine, stack, memory, classes, class: classPage, functions, graph, coverage, curiosities, questions, glossary };
/** Which menu entry a detail page belongs to. */
const PARENT: Record<string, string> = { fn: "", block: "", m: "machines", class: "classes" };

const main = document.getElementById("main") as HTMLElement;
const nav = document.getElementById("nav") as HTMLElement;
const find = document.getElementById("find") as HTMLButtonElement;
const burger = document.getElementById("burger") as HTMLButtonElement;

// ---------- header ----------

const href = (id: string): string => (id ? `#/${id}` : "#/");
const more = h("details", { class: "more" }, h("summary", {}, "More", icon("chevron")), h("div", {}, ...PAGES.filter((p) => p.more).map((p) => h("a", { href: href(p.id), "data-page": p.id }, h("b", {}, p.title), h("span", {}, p.note)))));
nav.append(...PAGES.filter((p) => !p.more).map((p) => h("a", { href: href(p.id), "data-page": p.id }, p.title)), more);
document.addEventListener("click", (ev) => {
  if (more.open && !(ev.target as Element).closest(".more > summary")) more.open = false;
});
more.addEventListener("keydown", (ev) => {
  if (ev.key !== "Escape") return;
  more.open = false;
  more.querySelector("summary")?.focus();
});

const sheet = h(
  "dialog",
  { class: "sheet", "aria-label": "Menu" },
  h("div", { class: "sheet-top" }, h("b", {}, "AD5M Atlas"), h("button", { type: "button", class: "btn square", "aria-label": "Close menu", onclick: () => sheet.close() }, icon("close"))),
  h("nav", { "aria-label": "All pages" }, ...PAGES.map((p) => h("a", { href: href(p.id), "data-page": p.id }, icon(p.icon), h("b", {}, p.title), h("span", {}, p.note)))),
);
document.body.append(sheet);
sheet.addEventListener("click", (ev) => {
  if (ev.target === sheet || (ev.target as Element).closest("a")) sheet.close();
});
burger.append(icon("menu"));
burger.addEventListener("click", () => sheet.showModal());

const search = palette(PAGES.map((p) => ({ title: p.title, note: p.note, href: href(p.id) })));
find.querySelector(".find-icon")?.append(icon("search"));
find.addEventListener("click", search.open);

const KEYS: [string, string][] = [
  ["/", "Open the search"],
  ["?", "Show this list"],
  ["g then c, m, s, y, l, f, g", "Go to Chip, Machines, Stack, Memory, Classes, Functions, Graph"],
  ["Arrow keys", "Move between blocks, classes or functions on the chip. Pan a diagram"],
  ["Enter", "Zoom in one level on the chip, or open the selected function"],
  ["Escape", "Zoom out one level on the chip, or close the details"],
  ["+  -  0", "Zoom in, zoom out, show everything"],
  ["1 to 9", "Fire the event with that number on a machine page"],
  ["Backspace", "Undo the last step on a machine page"],
];
const help = h(
  "dialog",
  { class: "help", "aria-label": "Keyboard shortcuts" },
  h("div", { class: "sheet-top" }, h("h2", {}, "Keyboard shortcuts"), h("button", { type: "button", class: "btn square", "aria-label": "Close", onclick: () => help.close() }, icon("close"))),
  h("dl", {}, ...KEYS.flatMap(([k, t]) => [h("dt", {}, h("kbd", {}, k)), h("dd", {}, t)])),
);
document.body.append(help);
help.addEventListener("click", (ev) => {
  if (ev.target === help) help.close();
});

const JUMP: Record<string, string> = { c: "", m: "machines", s: "stack", y: "memory", l: "classes", f: "functions", g: "graph" };
let pending = 0;
document.addEventListener("keydown", (ev) => {
  const t = ev.target as HTMLElement;
  if (ev.ctrlKey || ev.metaKey || ev.altKey || t.isContentEditable || /^(INPUT|SELECT|TEXTAREA)$/.test(t.tagName) || document.querySelector("dialog[open]")) return;
  if (ev.timeStamp - pending < 1200 && ev.key in JUMP) {
    pending = 0;
    ev.preventDefault();
    ev.stopImmediatePropagation();
    location.hash = href(JUMP[ev.key]);
  } else if (ev.key === "/") {
    ev.preventDefault();
    search.open();
  } else if (ev.key === "?") {
    ev.preventDefault();
    help.showModal();
  } else if (ev.key === "g") pending = ev.timeStamp;
});

// ---------- router ----------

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

let current: View | undefined;
let turn = 0;
let shown = "";

function problem(err: unknown): View {
  if (err instanceof NotFound)
    return {
      title: "Not found",
      node: h("div", { class: "page" }, empty(h("h1", {}, "Page not found"), err.message || "There is no page at this address. The link may be old or mistyped.", h("a", { class: "btn", href: "#/" }, icon("chip"), "Open the chip map"), h("button", { type: "button", class: "btn", onclick: search.open }, icon("search"), "Search the atlas"))),
    };
  console.error(err);
  const url = (err as LoadError).url;
  return {
    title: "Could not load",
    node: h(
      "div",
      { class: "page" },
      empty(h("h1", {}, "This page could not be loaded"), url ? `${(err as Error).message} Check the connection, then try again.` : "An error stopped this page. Reload the browser tab, then try again.", h("button", { type: "button", class: "btn primary", onclick: () => void route(true) }, icon("reset"), "Try again")),
    ),
  };
}

async function route(force = false): Promise<void> {
  const mine = ++turn;
  const { name, params, query } = parse(location.hash);
  const render = ROUTES[name];
  // Only a page that is slow to arrive shows a loading state.
  const wait = setTimeout(() => {
    if (mine === turn) main.replaceChildren(h("div", { class: "loading", role: "status" }, h("i", { "aria-hidden": "true" }), h("p", {}, name in PARENT || !name ? "Loading the function table" : "Loading")));
  }, main.childElementCount && main.dataset.ready ? 180 : 0);
  let view: View;
  try {
    if (!render) throw new NotFound();
    view = await render(params, query);
  } catch (err) {
    view = problem(err);
  }
  clearTimeout(wait);
  if (mine !== turn) {
    view.done?.();
    return;
  }
  const same = current?.node === view.node;
  if (!same) current?.done?.();
  current = view;
  main.dataset.ready = "true";
  if (main.firstChild !== view.node || main.childNodes.length !== 1) main.replaceChildren(view.node);
  document.title = view.title ? `${view.title} | AD5M Atlas` : "AD5M Atlas: a 3D printer's firmware, drawn as a chip";
  document.body.dataset.page = name || "home";
  const entry = PARENT[name] ?? name;
  for (const a of document.querySelectorAll<HTMLElement>("[data-page]:not(body)")) {
    if (a.dataset.page === entry) a.setAttribute("aria-current", "page");
    else a.removeAttribute("aria-current");
  }
  more.classList.toggle("here", PAGES.some((p) => p.more && p.id === entry));
  if (!same || force) {
    if (shown && shown !== location.hash) {
      scrollTo(0, 0);
      main.focus({ preventScroll: true });
    }
  }
  shown = location.hash || "#/";
}

addEventListener("hashchange", () => void route());
void route();
