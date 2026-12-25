import type { Graph } from "../../contract";
import { type Firmware, GROUP_COLOR, STATUS_DOC, STATUS_TEXT, bareName, connected, loadGraph, loadIndex, shortName } from "../data";
import { breakable, copyText, h, hex, icon, num, repoUrl } from "../dom";
import { iconButton, statusTag, swatch } from "../ui";

/** `inGraph`: the graph page shows the function, because calls lead from it to a machine. */
export type Relations = { machines: { id: string; title: string }[]; calls: number[]; callers: number[]; inGraph: boolean };

type Links = Map<number, Relations> & { note?: string };
let relations: Promise<Links> | undefined;

/** Machines that model a function and the calls between functions, from graph.json. */
function readLinks(g: Graph): Links {
  const out: Links = new Map();
  out.note = g.note;
  const fn = (i: number): number => (g.nodes[i].id.startsWith("f:") ? Number(g.nodes[i].id.slice(2)) : -1);
  const at = (f: number): Relations => {
    let r = out.get(f);
    if (!r) {
      r = { machines: [], calls: [], callers: [], inGraph: false };
      out.set(f, r);
    }
    return r;
  };
  for (const l of g.links) {
    const to = fn(l.to);
    if (l.kind === "models" && to >= 0) at(to).machines.push({ id: g.nodes[l.from].id.slice(2), title: g.nodes[l.from].label });
    else if (l.kind === "calls") {
      const from = fn(l.from);
      if (from < 0 || to < 0) continue;
      at(from).calls.push(to);
      at(to).callers.push(from);
    }
  }
  for (const n of connected(g).nodes) if (n.id.startsWith("f:")) at(Number(n.id.slice(2))).inGraph = true;
  return out;
}

/** What the call lists cannot promise. */
let callNote = "";
export function relationsOf(f: number): Promise<Relations | undefined> {
  relations ??= loadGraph().then(readLinks);
  relations.catch(() => {
    relations = undefined;
  });
  return relations.then((m) => {
    callNote = m.note ?? "";
    return m.get(f);
  });
}

export type InspectorEvents = { close: () => void; show: () => void; traces: (list: number[]) => void };

export function inspector(fw: Firmware, i: number, on: InspectorEvents): HTMLElement {
  const module = fw.modules[fw.module[i]];
  const status = fw.status[i];
  const cls = fw.cls[i] >= 0 ? fw.classes[fw.cls[i]] : "";
  const unit = fw.unit[i] >= 0 ? fw.units[fw.unit[i]] : "";
  const file = fw.file[i] >= 0 ? fw.files[fw.file[i]] : "";
  const siblings = cls ? (fw.byClass.get(cls) ?? []) : [];
  const k = siblings.indexOf(i);
  const link = (f: number): HTMLElement => h("a", { href: `#/fn/${hex(fw.va[f])}` }, h("code", {}, breakable(bareName(fw.name[f]))));
  const more = h("div", { class: "relations" });
  const row = (name: string, ...value: (Node | string)[]): Node[] => [h("dt", {}, name), h("dd", {}, ...value)];
  const step = (label: string, name: "left" | "right", to: number | undefined): HTMLElement =>
    to === undefined ? h("span", { class: "btn square off", "aria-hidden": "true" }, icon(name)) : h("a", { class: "btn square", href: `#/fn/${hex(fw.va[to])}`, "aria-label": label, title: label }, icon(name));

  relationsOf(i)
    .then(async (r) => {
      if (!r) return;
      if (r.inGraph) more.append(h("p", { class: "to-graph" }, h("a", { href: `#/graph?at=${hex(fw.va[i])}` }, icon("protocol"), "View in graph")));
      if (r.machines.length) {
        const known = new Set((await loadIndex()).machines.map((m) => m.id));
        more.append(h("h3", {}, "In state machines"), h("ul", {}, ...r.machines.map((m) => h("li", {}, known.has(m.id) ? h("a", { href: `#/m/${m.id}` }, m.title) : m.title))));
      }
      const calls = [...new Set(r.calls)].filter((f) => f !== i);
      const callers = [...new Set(r.callers)].filter((f) => f !== i);
      const list = (title: string, all: number[]): void => {
        if (!all.length) return;
        const shown = all.slice(0, 8);
        const ul = h("ul", {}, ...shown.map((f) => h("li", {}, link(f))));
        more.append(h("h3", {}, title), ul);
        if (all.length > shown.length) {
          const b = h("button", { type: "button", class: "textlink" }, `Show all ${num(all.length)}`);
          b.addEventListener("click", () => {
            ul.append(...all.slice(8).map((f) => h("li", {}, link(f))));
            b.remove();
          });
          more.append(b);
        }
      };
      list("Calls", calls);
      list("Called by", callers);
      if (calls.length || callers.length) more.append(h("p", { class: "note" }, callNote));
      on.traces(calls.slice(0, 60));
    })
    .catch(() => {
      more.replaceChildren(h("p", { class: "note" }, "The machines and calls could not be loaded. Check the connection, then select the function again."));
    });

  return h(
    "div",
    { class: "inspect" },
    h(
      "header",
      {},
      h("h2", { tabindex: -1 }, h("code", {}, breakable(shortName(fw.name[i])))),
      iconButton("Close details", "close", on.close),
    ),
    h("p", { class: "verdict" }, statusTag(status), h("b", {}, `${num(fw.size[i])} bytes`), h("span", {}, STATUS_DOC[status])),
    h("p", { class: "fullname" }, h("code", {}, breakable(fw.name[i]))),
    h(
      "dl",
      { class: "kv" },
      ...row("Address", h("code", {}, hex(fw.va[i]))),
      ...row("Block", h("a", { href: `#/block/${module.id}` }, swatch(GROUP_COLOR[module.group]), module.label)),
      ...(cls ? row("Class", h("a", { href: `#/class/${encodeURIComponent(cls)}` }, h("code", {}, breakable(cls)))) : []),
      ...(unit ? row("Original file", h("code", {}, breakable(unit))) : []),
      // The verdict above already says so when there is no matching source.
      ...(status < 2
        ? row(
            "Source",
            file
              ? h("a", { href: repoUrl(file), rel: "noopener", class: "ext" }, h("code", {}, breakable(file.split("/").pop() as string)), "\u2060", icon("out", "opens GitHub"))
              : "No source file is recorded for this match.",
          )
        : []),
    ),
    more,
    h(
      "footer",
      {},
      step("Previous function of the class", "left", k > 0 ? siblings[k - 1] : undefined),
      step("Next function of the class", "right", k >= 0 && k < siblings.length - 1 ? siblings[k + 1] : undefined),
      h("button", { type: "button", class: "btn", onclick: on.show }, icon("fit"), "Center"),
      h("button", { type: "button", class: "btn", onclick: () => void copyText(location.href, `Link to ${STATUS_TEXT[status].toLowerCase()} function copied.`.replace(/ (exact|relocated|stub|unmatched) /, " ")) }, icon("link"), "Copy link"),
    ),
  );
}
