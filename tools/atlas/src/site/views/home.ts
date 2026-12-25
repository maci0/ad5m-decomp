import type { Component, Library } from "../../contract";
import { type Firmware, GROUP_COLOR, LEGEND, STATUS_DOC, bareName, isMatched, loadFirmware, loadIndex, loadLibraries, loadStack } from "../data";
import { blockName } from "../die/layout";
import { DieView, type Focus } from "../die/view";
import { inspector } from "../die/inspector";
import { dieList } from "../die/list";
import { breakable, bytes, h, hex, icon, num, percent, reducedMotion, toast } from "../dom";
import { band, proofText, sizeText, thickness } from "../strata";
import { type View as Page, iconButton, levels, parse, setTitle, statusMark, swatch } from "../ui";

let page: { node: HTMLElement; go: (params: string[], query: URLSearchParams) => string; view: DieView } | undefined;

/** The chip stays alive while other pages are shown, so that coming back is instant. */
export async function home(params: string[], query: URLSearchParams): Promise<Page> {
  if (!page) {
    const [fw, libraries, stack] = await Promise.all([loadFirmware(), loadLibraries(), loadStack()]);
    page ??= create(fw, libraries, stack);
  }
  const { node, go, view } = page;
  view.setActive(true);
  return { title: go(params, query), node, done: () => view.setActive(false) };
}

const link = (params: string[]): string => `#/${params.map(encodeURIComponent).join("/")}`;

function create(fw: Firmware, libraries: Library[], stack: Component[]): NonNullable<typeof page> {
  const side = h("aside", { class: "inspector", "aria-label": "Selected function", hidden: true });
  const listBox = h("div", { class: "die-listbox", hidden: true });
  const crumbs = h("ol");
  const path = h("nav", { class: "path", "aria-label": "Place on the chip", hidden: true }, crumbs);
  const square = h("i");
  const area = h("span");
  const ruler = h("div", { class: "ruler", title: "Area on the chip is size in bytes" }, square, area);
  let selected = -1;
  let listed = false;
  /** Where the chip was before the list was opened. */
  let before = "#/";
  let shownAt: Focus | null = null;

  // The address, the page title and the breadcrumb all name the same place.
  const steps = (at: Focus): { text: string; params: string[] }[] => {
    const list = [{ text: "Whole chip", params: [] as string[] }];
    if (!at.module) return list;
    const id = fw.modules[at.module.id].id;
    list.push({ text: at.module.label, params: ["block", id] });
    if (at.block) list.push({ text: at.block.name, params: ["block", id, at.block.name] });
    if (at.fn >= 0) list.push({ text: bareName(fw.name[at.fn]).split("::").pop() as string, params: ["fn", hex(fw.va[at.fn])] });
    return list;
  };
  const address = (at: Focus): string => link(steps(at).at(-1)?.params ?? []);
  const titleOf = (at: Focus): string => (at.fn >= 0 ? bareName(fw.name[at.fn]) : [at.block?.name, at.module?.label].filter(Boolean).join(", "));

  const visit = (hash: string): void => {
    if ((location.hash || "#/") === hash) {
      const { params, query } = parse(hash);
      setTitle(go(params, query));
    } else location.hash = hash;
  };
  /** Changes the address without a new page or a camera move. */
  const settle = (at: Focus): void => {
    history.replaceState(null, "", address(at));
    setTitle(titleOf(at));
  };

  const view = new DieView(fw, libraries, {
    select: (f) => (f >= 0 ? visit(link(["fn", hex(fw.va[f])])) : close()),
    open: (at) => visit(address(at)),
    rest: (at) => {
      if (selected < 0 && !listed && node.isConnected) settle(at);
    },
    move: (at, k) => {
      if (!shownAt || at.module !== shownAt.module || at.block !== shownAt.block || at.fn !== shownAt.fn) {
        shownAt = at;
        const list = steps(at);
        path.hidden = list.length < 2;
        crumbs.replaceChildren(...list.map((s, i) => h("li", { class: s.params[0] === "fn" ? "fn" : undefined }, i < list.length - 1 ? h("a", { href: link(s.params) }, s.text) : h("span", { "aria-current": "page" }, s.text))));
      }
      // Scale square: the largest power of four that stays readable next to its label.
      let n = 1;
      while (Math.sqrt(n * 4) * k <= 30) n *= 4;
      const px = `${Math.round(Math.sqrt(n) * k)}px`;
      if (square.style.width !== px) square.style.width = px;
      const text = `${bytes(n)} of code`;
      if (area.textContent !== text) area.textContent = text;
    },
  });

  const close = (): void => {
    const at = view.leaveFunction();
    show(-1);
    history.pushState(null, "", address(at));
    setTitle(titleOf(at));
    view.el.focus({ preventScroll: true });
  };
  const show = (f: number): void => {
    selected = f;
    side.hidden = f < 0;
    if (f >= 0) {
      side.replaceChildren(inspector(fw, f, { close, show: () => view.select(f), traces: (list) => selected === f && view.setTraces(list) }));
      side.scrollTop = 0;
      view.say(`${bareName(fw.name[f])}. Details are open. Press Tab to go to them, Escape to close them.`);
    } else {
      side.replaceChildren();
    }
    view.select(f, f >= 0);
  };
  document.addEventListener("keydown", (ev) => {
    if (ev.key === "Escape" && selected >= 0 && side.contains(document.activeElement)) close();
  });

  const zoom = h("div", { class: "zoom", role: "group", "aria-label": "Zoom" }, iconButton("Zoom in", "plus", () => view.zoomBy(1.9)), iconButton("Zoom out", "minus", () => view.zoomBy(1 / 1.9)), iconButton("Show the whole chip", "fit", () => visit("#/")));
  const listButton = h("button", { type: "button", class: "btn", onclick: () => visit(listed ? before : "#/?view=list") }, icon("list"), "List");
  const setList = (on: boolean): void => {
    if (on && !listBox.childElementCount) listBox.append(dieList(fw, view.plan, numbers));
    listed = on;
    listBox.hidden = !on;
    view.el.hidden = on;
    zoom.hidden = on;
    listButton.replaceChildren(icon(on ? "chip" : "list"), on ? "Chip" : "List");
    stage.classList.toggle("as-list", on);
  };

  const poster = iconButton("Save the chip as a picture", "down", async () => {
    toast("Drawing the picture.");
    const blob = await view.picture(4800);
    if (!blob) {
      toast("The browser could not create the picture. Make the window smaller and try again.");
      return;
    }
    const url = URL.createObjectURL(blob);
    h("a", { href: url, download: "ad5m-firmware-die.png" }).click();
    setTimeout(() => URL.revokeObjectURL(url), 10_000);
  });

  const perBlock = fw.modules.map(() => ({ bytes: 0, matched: 0 }));
  const perStatus = [0, 0, 0, 0];
  for (let i = 0; i < fw.count; i++) {
    perStatus[fw.status[i]]++;
    const b = perBlock[fw.module[i]];
    b.bytes += fw.size[i];
    if (isMatched(fw.status[i])) b.matched += fw.size[i];
  }
  const groups = LEGEND.map(([label, members]) => {
    const blocks = [...fw.modules.keys()].filter((m) => members.includes(fw.modules[m].group) && perBlock[m].bytes);
    const sum = (key: "bytes" | "matched"): number => blocks.reduce((a, m) => a + perBlock[m][key], 0);
    return { label, members, blocks, color: GROUP_COLOR[members[0]], share: percent(sum("matched"), sum("bytes"), 0) };
  });
  /** On a small screen most names do not fit on the chip. There each block has a number, listed below the chip. */
  const numbers = new Map(groups.flatMap((g) => g.blocks).map((m, i) => [m, i + 1]));
  const small = matchMedia("(max-width: 900px)");
  const adapt = (): void => {
    view.setNumbers(small.matches ? numbers : null);
    // On a small screen the details follow the chip in the page, on a large one they lie on it.
    if (small.matches) stage.after(side);
    else stage.append(side);
  };
  small.addEventListener("change", adapt);

  const left = fw.total.functions - fw.total.matched;
  const toGroup = (g: (typeof groups)[number]): void => {
    if (listed) listBox.querySelector(`[data-group="${g.members[0]}"]`)?.scrollIntoView({ behavior: reducedMotion() ? "auto" : "smooth" });
    else view.showGroup(g.members);
  };
  const legend = h(
    "ul",
    { class: "legend", "aria-label": "Blocks by color, with the share of bytes matched" },
    ...groups.map((g) => h("li", { class: "group" }, h("button", { type: "button", title: `Go to ${g.label}`, onclick: () => toGroup(g) }, swatch(g.color), h("span", {}, g.label), h("b", {}, g.share)))),
    ...([0, 1, 3] as const).map((s) => h("li", {}, h("a", { href: `#/functions?status=${["exact", "reloc", "", "unmatched"][s]}`, title: STATUS_DOC[s] }, statusMark(s), h("span", {}, ["Exact", "Relocated", "", "Not matched"][s]), h("b", {}, num(s === 3 ? left : perStatus[s]))))),
  );
  const blockKey = h(
    "section",
    { class: "blockkey", "aria-label": "Blocks by number" },
    h("p", { class: "note" }, "The numbers on the chip stand for these blocks. The percentage is the share of bytes matched."),
    ...groups.map((g) =>
      h(
        "div",
        { style: `--c:${g.color}` },
        h("h2", {}, h("button", { type: "button", title: `Go to ${g.label}`, onclick: () => toGroup(g) }, swatch(g.color), h("span", {}, g.label), h("b", {}, g.share))),
        h("ul", {}, ...g.blocks.map((m) => h("li", {}, h("a", { href: link(["block", fw.modules[m].id]) }, h("b", {}, String(numbers.get(m))), " ", fw.modules[m].label)))),
      ),
    ),
  );

  const stage = h("div", { class: "stage" }, view.el, path, listBox, side);
  const hero = h(
    "section",
    { class: "hero", "aria-label": "Map of the firmware" },
    stage,
    h(
      "div",
      { class: "databar" },
      h(
        "div",
        { class: "pitch" },
        h("h1", {}, "A 3D printer's firmware, drawn as a chip"),
        h(
          "p",
          {},
`This is firmwareExe, the touchscreen program of the FlashForge Adventurer 5M Pro, release 5.2.0. Each of its ${num(fw.total.functions)} functions is a cell, sized by its code. Whole cells match our source exactly: every byte is identical. Cells with a cut corner have the same instructions, but addresses are not compared, so a call target or text can still differ. Hatched cells have no matching source yet.`,
        ),
      ),
      blockKey,
      legend,
      h(
        "div",
        { class: "instruments" },
        ruler,
        h(
          "div",
          { class: "controls" },
          zoom,
          listButton,
          poster,
        ),
      ),
      h("p", { id: "die-help", class: "sr-only" }, "Arrow keys move between blocks, Enter zooms in from block to class to function and opens the details, Escape goes back out. Plus and minus zoom, zero shows the whole chip, Shift with an arrow key pans. The List button shows the same functions as nested lists."),
    ),
  );

  adapt();
  view.setInset(() => ({ top: path.offsetHeight, right: small.matches ? 0 : side.offsetWidth }));

  const node = h("div", { class: "home" }, hero, story(fw, stack, () => visit("#/")));
  /** Shows the place that an address names. Returns the page title. */
  const go = ([kind, a, b]: string[], query: URLSearchParams): string => {
    const list = !kind && query.get("view") === "list";
    if (!list) before = location.hash || "#/";
    if (!list && listed) setList(false);
    if (kind === "fn") {
      const f = fw.byVa.get(Number(a));
      if (f !== undefined) {
        show(f);
        toStage();
        return bareName(fw.name[f]);
      }
      toast(`No function starts at ${a}.`);
    }
    if (selected >= 0) show(-1);
    if (kind === "block") {
      const m = fw.modules.find((q) => q.id === a);
      if (m && (!b || [...fw.va.keys()].some((i) => fw.modules[fw.module[i]] === m && blockName(fw, i) === b))) {
        view.whenReady(() => (b ? view.showClass(a, b) : view.showModule(a)));
        toStage();
        return b ? `${b}, ${m.label}` : m.label;
      }
      toast(`There is no block named ${b ?? a}.`);
    }
    if (list) {
      view.whenReady(() => setList(true));
      return "List of functions";
    }
    view.fit();
    return "";
  };
  const toStage = (): void => {
    if (scrollY > 40) scrollTo({ top: 0, behavior: reducedMotion() ? "auto" : "smooth" });
  };
  return { node, go, view };
}

// ---------- the story below the chip ----------

function story(fw: Firmware, stack: Component[], toChip: () => void): HTMLElement {
  const t = fw.total;
  const open = [...fw.va.keys()].filter((i) => !isMatched(fw.status[i])).sort((a, b) => fw.size[b] - fw.size[a]);
  const openBytes = open.reduce((a, i) => a + fw.size[i], 0);
  const mean = (sum: number, n: number): string => bytes(Math.round(sum / n));
  const byId = new Map(stack.map((c) => [c.id, c]));
  const chain = ["boot0", "op-tee", "u-boot", "linux", "ffstartup", "firmware-exe", "mcu-mainboard", "mcu-eboard"].map((id) => byId.get(id)).filter((c): c is Component => !!c);
  const largest = open.slice(0, 12);

  const machineCount = h("span", {}, "State machines");
  loadIndex()
    .then((x) => {
      machineCount.textContent = `${num(x.counts.machines)} state machines`;
    })
    .catch(() => {});

  return h(
    "div",
    { class: "story" },
    h(
      "section",
      { class: "chapter" },
      h("div", { class: "say" }, h("h2", {}, "What runs in the printer"), h("p", {}, "Start at the bottom. After power on, the processor loads boot0, and from there each program starts the next one up to firmwareExe, which runs the touchscreen. The top two programs run on the motion boards. Only firmwareExe still has unmatched functions.")),
      h(
        "ol",
        { class: "bootchain" },
        ...chain.map((c) =>
          h("li", {}, band(c, thickness(c, 54, 108), h("strong", {}, c.name), h("span", { class: "what" }, c.doc), h("span", { class: "size" }, sizeText(c)), h("span", { class: "proof" }, proofText(c)))),
        ),
      ),
      h("p", { class: "after" }, h("a", { class: "go", href: "#/stack" }, `See all ${num(stack.length)} parts of the firmware`, icon("right"))),
    ),
    h(
      "section",
      { class: "chapter" },
      h(
        "div",
        { class: "say" },
        h("h2", {}, "How much is matched"),
        h("p", {}, `We have matching source for ${percent(t.matched, t.functions, 0)} of the functions in firmwareExe, but only for ${percent(t.matchedBytes, t.bytes, 0)} of its bytes. The functions without a match are long. They average ${mean(openBytes, open.length)}, compared with ${mean(t.functionBytes - openBytes, t.matched)} for the matched ones.`),
      ),
      h(
        "div",
        { class: "measure" },
        ...([
          ["functions", t.matched, t.functions, t.exact],
          ["bytes of code", t.matchedBytes, t.bytes, t.exactBytes],
        ] as const).map(([name, part, whole, same]) =>
          h("div", {}, h("p", {}, h("strong", {}, percent(part, whole)), h("span", {}, `${num(part)} of ${num(whole)} ${name} matched, ${num(same)} of them exact`)), levels(same, part - same, whole, "#4fd6a0")),
        ),
        h("p", { class: "note legend-line" }, ...([0, 1, 3] as const).flatMap((s) => [h("span", { class: "key" }, h("i", { class: `fill f${s}`, "aria-hidden": "true" }), `${["Exact", "Relocated", "", "Not matched"][s]}: ${STATUS_DOC[s]}`), " "])),
      ),
      h("p", { class: "after" }, h("a", { class: "go", href: "#/coverage" }, "See the coverage of each block", icon("right"))),
    ),
    h(
      "section",
      { class: "chapter wide" },
      h("div", { class: "say" }, h("h2", {}, "The largest unmatched functions"), h("p", {}, `These ${largest.length} functions hold ${percent(largest.reduce((a, i) => a + fw.size[i], 0), openBytes, 0)} of the unmatched bytes. All squares share one scale, so twice the area means twice the code.`)),
      h(
        "ul",
        { class: "bare-cells" },
        ...largest.map((i) => {
          const side = Math.sqrt(fw.size[i] / fw.size[largest[0]]) * 100;
          return h("li", {}, h("a", { href: `#/fn/${hex(fw.va[i])}`, style: `--side:${side.toFixed(1)}%;--c:${GROUP_COLOR[fw.modules[fw.module[i]].group]}` }, h("i", { "aria-hidden": "true" }), h("code", {}, breakable(bareName(fw.name[i]))), h("span", {}, `${num(fw.size[i])} B`)));
        }),
      ),
    ),
    h(
      "section",
      { class: "chapter wide" },
      h("div", { class: "say" }, h("h2", {}, "More in the atlas")),
      h(
        "ul",
        { class: "next" },
        ...([
          ["#/machines", machineCount, "Diagrams of how the printer boots, prints, homes its axes and talks to the cloud. You can run each one step by step."],
          ["#/memory", "Memory maps", "What sits at each address of the eMMC storage, the main processor and the motion boards."],
          ["#/functions?status=unmatched", "Unmatched functions", `${num(open.length)} functions still need matching source. Sort them by size or filter them by block.`],
          ["#/curiosities", "Curiosities", "Bugs and oddities found while reading the code, each with a link to the line that shows it."],
        ] as const).map(([href, title, text]) => h("li", {}, h("a", { href }, h("strong", {}, title), h("span", {}, text), icon("right")))),
      ),
      h("p", { class: "after" }, h("button", { type: "button", class: "go", onclick: () => { scrollTo({ top: 0, behavior: reducedMotion() ? "auto" : "smooth" }); toChip(); } }, "Back to the chip", icon("chip"))),
    ),
  );
}
