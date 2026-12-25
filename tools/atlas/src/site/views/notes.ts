import { CURIOSITY_CATEGORIES } from "../../schema";
import { type MachineEntry, SLICE_COLOR, SLICE_LABEL, loadCuriosities, loadGlossary, loadIndex, loadMachines } from "../data";
import { type Child, REPO, h, icon, plural } from "../dom";
import { type View, chips, empty, external, field, lead, slug } from "../ui";
import { cite } from "./machine";

/** Icons, because color stands for a part of the system. */
const CATEGORY = {
  bug: { text: "Bug", many: "Bugs", icon: "bug" },
  security: { text: "Security", many: "Security", icon: "lock" },
  odd: { text: "Odd", many: "Odd", icon: "odd" },
  dead: { text: "Dead code", many: "Dead code", icon: "unused" },
} as const;

const evidence = (ref: string, revision: string): Child => (ref.startsWith("0x") ? h("a", { href: `#/fn/${ref}` }, h("code", {}, ref)) : cite(ref, revision));

export async function curiosities(_params: string[], query: URLSearchParams): Promise<View> {
  const [all, index] = await Promise.all([loadCuriosities(), loadIndex()]);
  const known = new Map(index.machines.map((m) => [m.id, m]));
  const list = h("ol", { class: "curios" });
  const asked = query.get("at");
  const show = (cat: string): void => {
    list.replaceChildren(
      ...all
        .filter((c) => cat === "all" || c.category === cat)
        .map((c) => {
          const kind = CATEGORY[c.category];
          const m = known.get(c.machine);
          return h(
            "li",
            { id: slug(c.title) },
            h("header", {}, h("h2", { tabindex: -1 }, c.title), h("p", { class: "tagline" }, icon(kind.icon), kind.text, m ? h("a", { href: `#/m/${m.id}` }, m.title) : null)),
            h("div", {}, h("p", {}, c.text), h("p", { class: "evidence" }, c.basis === "source" ? "Seen in " : "From the notes in ", ...c.evidence.flatMap((e, i) => [i ? ", " : "", evidence(e, index.revision)]))),
          );
        }),
    );
    history.replaceState(null, "", cat === "all" ? "#/curiosities" : `#/curiosities?kind=${cat}`);
  };
  const start = CURIOSITY_CATEGORIES.find((c) => c === query.get("kind")) ?? "all";
  if (all.length) show(start);
  const found = asked ? list.querySelector<HTMLElement>(`#${CSS.escape(asked)}`) : null;
  if (found) {
    history.replaceState(null, "", `#/curiosities?at=${asked}`);
    found.setAttribute("aria-current", "true");
    requestAnimationFrame(() => found.querySelector<HTMLElement>("h2")?.focus());
  }
  return {
    title: "Curiosities",
    node: h(
      "div",
      { class: "page" },
      lead("Curiosities", "Bugs, security problems, dead code and odd choices found while reading the firmware. Each entry links to the line or address that shows it. Nothing here was tried on a printer unless the text says so."),
      all.length ? h("div", { class: "toolbar" }, chips("Kind", [{ id: "all", text: "All", count: all.length }, ...CURIOSITY_CATEGORIES.map((c) => ({ id: c as string, text: CATEGORY[c].many, icon: CATEGORY[c].icon, count: all.filter((x) => x.category === c).length })).filter((c) => c.count)], start, show)) : empty("No curiosities yet", "None are recorded in the data of this build."),
      list,
    ),
  };
}

export async function questions(_params: string[], query: URLSearchParams): Promise<View> {
  const index = await loadIndex();
  const loaded = await loadMachines();
  const failed = index.machines.length - loaded.length;
  const notes = loaded.flatMap((x) => (x.notes?.length ? [{ m: index.machines.find((e) => e.id === x.id) as MachineEntry, notes: x.notes }] : []));
  const total = notes.reduce((a, n) => a + n.notes.length, 0);
  const slices = [...new Set(notes.map((n) => n.m.subsystem))];
  const sections = new Map(
    slices.map((s) => [
      s as string,
      h(
        "section",
        { class: "questions", style: `--c:${SLICE_COLOR[s]}` },
        h("h2", {}, SLICE_LABEL[s]),
        h("ul", {}, ...notes.filter((n) => n.m.subsystem === s).map((n) => h("li", {}, h("h3", {}, h("a", { href: `#/m/${n.m.id}` }, n.m.title)), h("ul", { class: "prose-list" }, ...n.notes.map((x) => h("li", {}, x)))))),
      ),
    ]),
  );
  const show = (part: string): void => {
    for (const [s, el] of sections) el.hidden = part !== "all" && part !== s;
    history.replaceState(null, "", part === "all" ? "#/questions" : `#/questions?part=${part}`);
  };
  const start = slices.find((s) => s === query.get("part")) ?? "all";
  if (total) show(start);
  const count = (s: string): number => notes.filter((n) => n.m.subsystem === s).reduce((a, n) => a + n.notes.length, 0);
  return {
    title: "Open questions",
    node: h(
      "div",
      { class: "page" },
      lead("Open questions", `${plural(total, "note")} on ${plural(notes.length, "machine")}, about things that were not verified or that the code alone cannot settle. If you can answer one and have a source for it, please `, external(`${REPO}/issues/new`, "tell us in the repository"), "."),
      failed ? h("p", { class: "note" }, `${plural(failed, "machine")} could not be loaded, so this list is incomplete. Reload the page to try again.`) : null,
      total ? null : empty("No open questions", "No machine has a note about something unverified."),
      total
        ? h(
            "div",
            { class: "toolbar" },
            chips("Part of the printer", [{ id: "all", text: "All", count: total }, ...slices.map((s) => ({ id: s as string, text: SLICE_LABEL[s], color: SLICE_COLOR[s], count: count(s) }))], start, show),
          )
        : null,
      ...sections.values(),
    ),
  };
}

export async function glossary(_params: string[], query: URLSearchParams): Promise<View> {
  const terms = [...(await loadGlossary())].sort((a, b) => a.term.localeCompare(b.term, "en", { sensitivity: "base" }));
  const list = h("dl", { class: "terms glossary" });
  const none = h("p", { class: "note", role: "status" });
  const input = h("input", { type: "search", placeholder: "Filter terms", spellcheck: "false", value: query.get("q") ?? "" });
  const show = (): void => {
    const q = input.value.trim().toLowerCase();
    const found = terms.filter((t) => `${t.term} ${t.meaning}`.toLowerCase().includes(q)).sort((a, b) => Number(b.term.toLowerCase().startsWith(q)) - Number(a.term.toLowerCase().startsWith(q)));
    // Two slices may explain the same word; both meanings stand under one heading.
    const byTerm = new Map<string, { term: string; meanings: string[] }>();
    for (const t of found) {
      const key = t.term.toLowerCase();
      const entry = byTerm.get(key);
      if (!entry) byTerm.set(key, { term: t.term, meanings: [t.meaning] });
      else if (!entry.meanings.includes(t.meaning)) entry.meanings.push(t.meaning);
    }
    list.replaceChildren(...[...byTerm.values()].flatMap((t) => [h("dt", {}, t.term), h("dd", {}, ...t.meanings.map((m) => h("p", {}, m)))]));
    none.textContent = found.length || !terms.length ? "" : `No term contains "${input.value.trim()}".`;
    history.replaceState(null, "", q ? `#/glossary?q=${encodeURIComponent(input.value.trim())}` : "#/glossary");
  };
  input.addEventListener("input", show);
  show();
  return { title: "Glossary", node: h("div", { class: "page" }, lead("Glossary", "Terms used in the code, in the printer and in this atlas."), terms.length ? h("div", { class: "toolbar" }, field("Filter terms", input)) : empty("No terms yet", "None are recorded in the data of this build."), none, list) };
}
