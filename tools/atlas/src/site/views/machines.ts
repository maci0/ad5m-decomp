import type { Machine } from "../../schema";
import { type MachineEntry, SLICE_COLOR, SLICE_LABEL, loadIndex } from "../data";
import { type IconName, h, icon, num, plural } from "../dom";
import { NotFound, type View, chips, empty, field, lead } from "../ui";
import { KIND_TEXT } from "./machine";

const SLICE_ORDER = ["boot", "mcu", "printer", "ui", "network", "cloud"];

/** Machines as the blocks of a system diagram: slice, then feature, then the parts inside. */
export async function machines(params: string[]): Promise<View> {
  const index = await loadIndex();
  const all = index.machines;
  const slice = params[1];
  if (slice && !SLICE_LABEL[slice]) throw new NotFound(`There is no group of machines named "${slice}".`);
  const kids = new Map<string, MachineEntry[]>();
  for (const m of all) if (m.parent) kids.set(m.parent, [...(kids.get(m.parent) ?? []), m]);
  const ids = new Set(all.map((m) => m.id));
  let text = "";
  let kind = "all";
  let only = slice ?? "all";

  const link = (m: MachineEntry, head: boolean): HTMLElement => h("a", { href: `#/m/${m.id}`, class: head ? "feature" : "part-link", title: m.summary }, icon(m.kind as IconName, KIND_TEXT[m.kind]), h("span", {}, m.title), m.states ? h("small", {}, String(m.states)) : null);
  const box = h("div", { class: "floor" });
  const fill = (): void => {
    const words = text.toLowerCase().split(/\s+/).filter(Boolean);
    const hit = (m: MachineEntry): boolean => (kind === "all" || m.kind === kind) && words.every((w) => `${m.title} ${m.id} ${m.summary}`.toLowerCase().includes(w));
    const filtering = words.length > 0 || kind !== "all";
    const tree = (m: MachineEntry): HTMLElement[] =>
      (kids.get(m.id) ?? [])
        .filter((c) => c.subsystem === m.subsystem)
        .sort((a, b) => a.title.localeCompare(b.title))
        .map((c) => {
          const below = tree(c);
          return h("li", {}, link(c, false), below.length ? h("ul", {}, ...below) : null);
        });
    const sections = SLICE_ORDER.filter((s) => only === "all" || only === s).flatMap((s) => {
      const list = all.filter((m) => m.subsystem === s);
      const found = list.filter(hit);
      if (!found.length) return [];
      const overview = list.find((m) => m.level === 1);
      const tops = list.filter((m) => m !== overview && (m.parent === overview?.id || !m.parent || !ids.has(m.parent) || !list.some((x) => x.id === m.parent)));
      const cells = filtering
        ? found.sort((a, b) => a.title.localeCompare(b.title)).map((m) => h("li", { class: "cell" }, link(m, true), h("p", {}, m.summary)))
        : tops
            .sort((a, b) => (kids.get(b.id)?.length ?? 0) - (kids.get(a.id)?.length ?? 0) || a.title.localeCompare(b.title))
            .map((m) => {
              const below = tree(m);
              return h("li", { class: "cell" }, link(m, true), h("p", {}, m.summary), below.length ? h("ul", {}, ...below) : null);
            });
      return [
        h(
          "section",
          { class: "slice", style: `--c:${SLICE_COLOR[s]}` },
          h("header", {}, h("h2", {}, SLICE_LABEL[s]), h("p", {}, overview?.summary ?? ""), h("p", { class: "slice-go" }, overview ? h("a", { href: `#/m/${overview.id}` }, "Run the overview machine") : null, h("span", {}, plural(list.length, "machine")))),
          h("ul", { class: "cells" }, ...cells),
        ),
      ];
    });
    box.replaceChildren(...(sections.length ? sections : [empty("No machine matches", all.length ? "Remove a filter or use fewer words." : "No machines have been written yet.")]));
  };
  const input = h("input", { type: "search", placeholder: "Filter by name or behavior", spellcheck: "false" });
  input.addEventListener("input", () => {
    text = input.value;
    fill();
  });
  const present = SLICE_ORDER.filter((s) => all.some((m) => m.subsystem === s));
  const kindsUsed = (Object.keys(KIND_TEXT) as Machine["kind"][]).filter((k) => all.some((m) => m.kind === k));
  fill();
  return {
    title: slice ? SLICE_LABEL[slice] : "Machines",
    node: h(
      "div",
      { class: "page" },
      lead("Machines", `${num(index.counts.machines)} state machines read from the code, with ${num(index.counts.states)} states and ${num(index.counts.transitions)} transitions. Open one to run it. You can fire events, change inputs and see which line of code causes each step.`),
      h(
        "div",
        { class: "toolbar" },
        field("Filter machines", input),
        chips("Part of the printer", [{ id: "all", text: "All" }, ...present.map((s) => ({ id: s, text: SLICE_LABEL[s], color: SLICE_COLOR[s] }))], only, (v) => {
          only = v;
          history.replaceState(null, "", v === "all" ? "#/machines" : `#/machines/${v}`);
          fill();
        }),
      ),
      h("div", { class: "toolbar" }, h("span", { class: "note" }, "Kind"), chips("Kind of machine", [{ id: "all", text: "Any" }, ...kindsUsed.map((k) => ({ id: k as string, text: KIND_TEXT[k], count: all.filter((m) => m.kind === k).length }))], kind, (v) => {
        kind = v;
        fill();
      })),
      box,
    ),
  };
}
