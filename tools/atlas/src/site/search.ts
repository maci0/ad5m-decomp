import type { Region } from "../contract";
import { GROUP_COLOR, SLICE_COLOR, SLICE_LABEL, bareName, loadClasses, loadCuriosities, loadFirmware, loadGlossary, loadIndex, loadMachines, loadStack, loadStorage } from "./data";
import { bytes, h, hex, icon } from "./dom";
import { slug, swatch } from "./ui";
import { MAP_TITLE, regionHref } from "./views/memory";

// The search dialog: one field over everything in the atlas that has a name or an address.

type Entry = { title: string; note: string; href: string; key: string; color?: string; code?: boolean };
type Section = { name: string; entries: Entry[]; limit: number };
type Place = { map: keyof typeof MAP_TITLE; region: Region };

let sections: Promise<Section[]> | undefined;
let places: Place[] = [];

async function build(pages: Entry[]): Promise<Section[]> {
  // A source that fails to load only leaves its section out.
  const or = <T>(p: Promise<T>, none: T): Promise<T> => p.catch(() => none);
  const [index, stack, classes, terms, storage, curiosities, machines] = await Promise.all([or(loadIndex(), null), or(loadStack(), []), or(loadClasses(), []), or(loadGlossary(), []), or(loadStorage(), null), or(loadCuriosities(), []), or(loadMachines(), [])]);
  places = storage ? (Object.keys(MAP_TITLE) as (keyof typeof MAP_TITLE)[]).flatMap((map) => storage[map].map((region) => ({ map, region }))) : [];
  const entry = (e: Omit<Entry, "key">, more = ""): Entry => ({ ...e, key: `${e.title} ${more}`.toLowerCase() });
  return [
    { name: "Pages", limit: 4, entries: pages },
    { name: "State machines", limit: 7, entries: (index?.machines ?? []).map((m) => entry({ title: m.title, note: SLICE_LABEL[m.subsystem] ?? m.subsystem, href: `#/m/${m.id}`, color: SLICE_COLOR[m.subsystem] }, `${m.id} ${m.summary}`)) },
    { name: "Memory", limit: 4, entries: places.map((p) => placeEntry(p)) },
    {
      name: "States and events",
      limit: 6,
      entries: machines.flatMap((m) => [
        ...m.states.map((x) => entry({ title: x.label, note: `State in ${m.title}`, href: `#/m/${m.id}?state=${x.id}`, color: SLICE_COLOR[m.subsystem] }, x.value)),
        ...m.events.map((x) => entry({ title: x.label, note: `Event in ${m.title}`, href: `#/m/${m.id}?event=${x.id}`, color: SLICE_COLOR[m.subsystem] }, x.id)),
      ]),
    },
    { name: "Stack", limit: 4, entries: stack.map((c) => entry({ title: c.name, note: c.layer.replace(/^L\d /, ""), href: `#/stack/${c.id}` }, `${c.file} ${c.id}`)) },
    { name: "Classes", limit: 5, entries: classes.map((c) => entry({ title: c.name, note: `${c.functions} functions`, href: `#/class/${encodeURIComponent(c.name)}`, code: true })) },
    { name: "Curiosities", limit: 4, entries: curiosities.map((c) => entry({ title: c.title, note: "", href: `#/curiosities?at=${slug(c.title)}` }, c.text)) },
    { name: "Glossary", limit: 3, entries: terms.map((t) => entry({ title: t.term, note: t.meaning, href: `#/glossary?q=${encodeURIComponent(t.term)}` })) },
  ];
}

function placeEntry({ map, region }: Place): Entry {
  const at = hex(region.start);
  return { title: region.name, note: `${MAP_TITLE[map]}, ${at}`, href: regionHref(map, region), key: `${region.name} ${at}`.toLowerCase() };
}

/** Lower is better; -1 means no match. */
function score(key: string, title: number, words: string[]): number {
  let s = 0;
  for (const w of words) {
    const at = key.indexOf(w);
    if (at < 0) return -1;
    const start = at === 0 || /[^a-z0-9]/.test(key[at - 1]);
    s += (start ? 0 : 4) + (at < title ? Math.min(at, 40) * 0.05 : 9);
  }
  return s + title * 0.01;
}

export function palette(pages: { title: string; note: string; href: string }[]): { open: () => void } {
  const input = h("input", { type: "search", placeholder: "Function, address, state, class", "aria-label": "Search the atlas", autocomplete: "off", spellcheck: "false", role: "combobox", "aria-expanded": "true", "aria-controls": "hits", "aria-autocomplete": "list" });
  const hits = h("div", { id: "hits", class: "hits", role: "listbox", "aria-label": "Results" });
  const note = h("p", { class: "hits-note", "aria-live": "polite" });
  const dialog = h(
    "dialog",
    { class: "palette", "aria-label": "Search" },
    h("div", { class: "palette-top" }, icon("search"), input, h("button", { type: "button", class: "btn square", "aria-label": "Close search", onclick: () => dialog.close() }, icon("close"))),
    hits,
    note,
  );
  document.body.append(dialog);
  let active = 0;
  let run = 0;
  const options = (): HTMLAnchorElement[] => [...hits.querySelectorAll<HTMLAnchorElement>("a")];
  const mark = (to: number): void => {
    const all = options();
    active = all.length ? (to + all.length) % all.length : 0;
    all.forEach((a, i) => {
      a.setAttribute("aria-selected", String(i === active));
      if (i === active) {
        a.scrollIntoView({ block: "nearest" });
        input.setAttribute("aria-activedescendant", a.id);
      }
    });
    if (!all.length) input.removeAttribute("aria-activedescendant");
  };
  const asPages = pages.map((p) => ({ ...p, key: `${p.title} ${p.note}`.toLowerCase() }));

  const show = async (): Promise<void> => {
    const mine = ++run;
    const text = input.value.trim().toLowerCase();
    sections ??= build(asPages);
    const all = await sections;
    if (mine !== run) return;
    const out: HTMLElement[] = [];
    let id = 0;
    const group = (name: string, list: Entry[], total: number): void => {
      if (!list.length) return;
      out.push(
        h(
          "section",
          { role: "group", "aria-label": name },
          h("h3", {}, name, total > list.length ? h("small", {}, `${list.length} of ${total.toLocaleString("en-US")}`) : null),
          ...list.map((e) =>
            h("a", { href: e.href, role: "option", id: `hit${id++}`, "aria-selected": "false", tabindex: -1 }, e.color ? swatch(e.color) : h("i", { class: "swatch none" }), e.code ? h("code", {}, e.title) : h("span", {}, e.title), h("small", {}, e.note)),
          ),
        ),
      );
    };
    if (!text) {
      group("Pages", asPages, asPages.length);
      note.textContent = "Type a name such as startCameraCmd, or an address such as 0x4914c or 0x02500400.";
    } else {
      const words = text.split(/\s+/);
      const va = /^(?:0x[0-9a-f]{1,9}|[0-9a-f]{4,9})$/.test(text) ? Number.parseInt(text.replace(/^0x/, ""), 16) : -1;
      for (const s of all) {
        if (s.name === "Memory" && va >= 0) {
          // An address finds the regions around it, the smallest first.
          const around = places.filter((p) => va === p.region.start || (va > p.region.start && va < p.region.start + p.region.size)).sort((a, b) => a.region.size - b.region.size);
          group(s.name, around.slice(0, s.limit).map(placeEntry), around.length);
          continue;
        }
        const found = s.entries.map((e) => [score(e.key, e.title.length, words), e] as const).filter(([v]) => v >= 0).sort((a, b) => a[0] - b[0]);
        group(s.name, found.slice(0, s.limit).map(([, e]) => e), found.length);
      }
      try {
        const fw = await loadFirmware();
        if (mine !== run) return;
        const found: [number, number][] = [];
        for (let i = 0; i < fw.count; i++) {
          if (va >= fw.va[i] && va < fw.va[i] + fw.size[i]) {
            found.push([-100, i]);
            continue;
          }
          const name = fw.lower[i];
          let ok = true;
          for (const w of words) if (!name.includes(w)) ok = false;
          if (!ok) continue;
          const last = words[words.length - 1];
          const at = name.indexOf(last);
          found.push([(at === 0 || name[at - 1] === ":" ? 0 : 5) + name.length * 0.02 + (fw.modules[fw.module[i]].group === "library" ? 3 : 0), i]);
        }
        found.sort((a, b) => a[0] - b[0]);
        group(
          "Functions",
          found.slice(0, 12).map(([, i]) => ({ title: bareName(fw.name[i]), note: `${hex(fw.va[i])}, ${bytes(fw.size[i])}`, href: `#/fn/${hex(fw.va[i])}`, key: "", color: GROUP_COLOR[fw.modules[fw.module[i]].group], code: true })),
          found.length,
        );
        if (found.length > 12) out.push(h("a", { class: "all", role: "option", id: `hit${id++}`, tabindex: -1, href: `#/functions?q=${encodeURIComponent(input.value.trim())}` }, h("i", { class: "swatch none" }), h("span", {}, `All ${found.length.toLocaleString("en-US")} functions in the table`)));
      } catch {
        out.push(h("p", { class: "note" }, "The function table could not be loaded."));
      }
      note.textContent = out.length ? "" : `Nothing matches "${input.value.trim()}". Try part of a class name, or an address in hexadecimal.`;
    }
    hits.replaceChildren(...out);
    mark(0);
  };
  input.addEventListener("input", () => void show());
  input.addEventListener("keydown", (ev) => {
    if (ev.key === "ArrowDown") mark(active + 1);
    else if (ev.key === "ArrowUp") mark(active - 1);
    else if (ev.key === "Enter") options()[active]?.click();
    else return;
    ev.preventDefault();
  });
  hits.addEventListener("click", (ev) => {
    if ((ev.target as Element).closest("a")) dialog.close();
  });
  dialog.addEventListener("click", (ev) => {
    if (ev.target === dialog) dialog.close();
  });
  return {
    open: () => {
      if (dialog.open) return;
      dialog.showModal();
      input.select();
      void show();
    },
  };
}
