import type { Component } from "../../contract";
import { type Firmware, GROUP_COLOR, LEGEND, STATUS_DOC, bareName, isMatched, loadFirmware, loadIndex, loadLibraries, loadStack } from "../data";
import { type DieView, DieView as View } from "../die/view";
import { inspector } from "../die/inspector";
import { dieList } from "../die/list";
import { breakable, bytes, h, hex, icon, num, percent, reducedMotion, toast } from "../dom";
import { band, proofText, sizeText, thickness } from "../strata";
import { type View as Page, iconButton, levels, statusMark, swatch } from "../ui";


let page: { node: HTMLElement; go: (params: string[], query: URLSearchParams) => void; view: DieView } | undefined;

/** The chip stays alive while other pages are shown, so that coming back is instant. */
export async function home(params: string[], query: URLSearchParams): Promise<Page> {
  if (!page) {
    const [fw, libraries, stack] = await Promise.all([loadFirmware(), loadLibraries(), loadStack()]);
    page ??= create(fw, libraries, stack);
  }
  const p = page;
  p.view.setActive(true);
  queueMicrotask(() => p.go(params, query));
  return { title: "", node: p.node, done: () => p.view.setActive(false) };
}

function create(fw: Firmware, libraries: Parameters<typeof makeView>[1], stack: Component[]): NonNullable<typeof page> {
  const side = h("aside", { class: "inspector", "aria-label": "Selected function", hidden: true });
  const listBox = h("div", { class: "die-listbox", hidden: true });
  const path = h("p", { class: "path", hidden: true });
  const ruler = h("div", { class: "ruler", title: "Area on the chip is size in bytes" }, h("i"), h("span"));
  let selected = -1;

  const view = makeView(fw, libraries, {
    select: (f) => {
      location.hash = f >= 0 ? `#/fn/${hex(fw.va[f])}` : "#/";
    },
    move: (at, k) => {
      const parts = [at.module?.label, at.block?.name, at.fn >= 0 ? bareName(fw.name[at.fn]).split("::").pop() : undefined].filter((t): t is string => !!t);
      const text = ["Whole chip", ...parts].join("\0");
      if (path.dataset.at !== text) {
        path.dataset.at = text;
        path.hidden = !parts.length;
        const steps: (() => void)[] = [() => view.fit(), () => at.module && view.showRect(at.module, 16), () => at.block && view.showRect(at.block, 40, 14)];
        path.replaceChildren(
          ...(parts.length ? ["Whole chip", ...parts] : ["Whole chip"]).map((t, i, all) =>
            i < all.length - 1 && i < 3 ? h("button", { type: "button", onclick: () => steps[i]() }, t) : h("span", {}, t),
          ),
        );
      }
      // Scale square: the largest power of four that stays readable next to its label.
      let n = 1;
      while (Math.sqrt(n * 4) * k <= 30) n *= 4;
      const side = Math.sqrt(n) * k;
      (ruler.firstElementChild as HTMLElement).style.cssText = `width:${side}px;height:${side}px`;
      (ruler.lastElementChild as HTMLElement).textContent = `${bytes(n)} of code`;
    },
  });

  const close = (): void => {
    location.hash = "#/";
    view.el.focus({ preventScroll: true });
  };
  const show = (f: number): void => {
    selected = f;
    side.hidden = f < 0;
    if (f >= 0) {
      side.replaceChildren(inspector(fw, f, { close, show: () => view.select(f), traces: (list) => selected === f && view.setTraces(list) }));
      side.scrollTop = 0;
      view.setInset(() => (innerWidth >= 900 ? { right: side.offsetWidth } : { top: path.offsetHeight, bottom: side.offsetHeight }));
    } else {
      side.replaceChildren();
      view.setInset(() => ({}));
    }
    view.select(f, f >= 0);
  };
  document.addEventListener("keydown", (ev) => {
    if (ev.key === "Escape" && selected >= 0 && side.contains(document.activeElement)) close();
  });

  const listButton = h("button", { type: "button", class: "btn", "aria-pressed": "false" }, icon("list"), "List");
  const setList = (on: boolean): void => {
    if (on && !listBox.childElementCount) listBox.append(dieList(fw, view.plan));
    listBox.hidden = !on;
    view.el.hidden = on;
    listButton.setAttribute("aria-pressed", String(on));
    stage.classList.toggle("as-list", on);
  };
  listButton.addEventListener("click", () => setList(listBox.hidden));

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

  const perGroup = LEGEND.map(([label, groups]) => ({ label, groups, bytes: 0, matched: 0 }));
  const perStatus = [0, 0, 0, 0];
  for (let i = 0; i < fw.count; i++) {
    perStatus[fw.status[i]]++;
    const g = perGroup.find((x) => x.groups.includes(fw.modules[fw.module[i]].group));
    if (!g) continue;
    g.bytes += fw.size[i];
    if (isMatched(fw.status[i])) g.matched += fw.size[i];
  }
  const left = fw.total.functions - fw.total.matched;
  const legend = h(
    "ul",
    { class: "legend", "aria-label": "Blocks by color, with the share of bytes matched" },
    ...perGroup.map((g) => h("li", {}, h("button", { type: "button", title: `Zoom to ${g.label}`, onclick: () => view.showGroup(g.groups) }, swatch(GROUP_COLOR[g.groups[0]]), h("span", {}, g.label), h("b", {}, percent(g.matched, g.bytes, 0))))),
    ...([0, 1, 3] as const).map((s) => h("li", {}, h("a", { href: `#/functions?status=${["exact", "reloc", "", "unmatched"][s]}`, title: STATUS_DOC[s] }, statusMark(s), h("span", {}, ["Exact", "Relocated", "", "Not matched"][s]), h("b", {}, num(s === 3 ? left : perStatus[s]))))),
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
      legend,
      h(
        "div",
        { class: "instruments" },
        ruler,
        h(
          "div",
          { class: "controls" },
          iconButton("Zoom in", "plus", () => view.zoomBy(1.9)),
          iconButton("Zoom out", "minus", () => view.zoomBy(1 / 1.9)),
          iconButton("Show the whole chip", "fit", () => view.fit()),
          listButton,
          poster,
        ),
      ),
      h("p", { id: "die-help", class: "sr-only" }, "Arrow keys move between blocks, Enter zooms in from block to class to function and opens the details, Escape goes back out. Plus and minus zoom, zero shows the whole chip, Shift with an arrow key pans. The List button shows the same functions as nested lists."),
    ),
  );

  const node = h("div", { class: "home" }, hero, story(fw, stack, view));
  const go = (params: string[], query: URLSearchParams): void => {
    const [kind, a, b] = params;
    if (kind === "fn") {
      const f = fw.byVa.get(Number(a));
      if (f === undefined) {
        show(-1);
        toast(`No function starts at ${a}.`);
      } else {
        setList(false);
        show(f);
        toStage();
      }
      return;
    }
    show(-1);
    if (kind === "block") {
      setList(false);
      view.whenReady(() => {
        const found = b ? view.showClass(a, b) : view.showModule(a);
        if (!found) toast(`There is no block named ${b ?? a}.`);
      });
      toStage();
    } else if (query.get("view") === "list") view.whenReady(() => setList(true));
  };
  const toStage = (): void => {
    if (scrollY > 40) scrollTo({ top: 0, behavior: reducedMotion() ? "auto" : "smooth" });
  };
  return { node, go, view };
}

function makeView(fw: Firmware, libraries: ConstructorParameters<typeof View>[1], on: ConstructorParameters<typeof View>[2]): DieView {
  return new View(fw, libraries, on);
}

// ---------- the story below the chip ----------

function story(fw: Firmware, stack: Component[], view: DieView): HTMLElement {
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
      h("p", { class: "after" }, h("button", { type: "button", class: "go", onclick: () => { scrollTo({ top: 0, behavior: reducedMotion() ? "auto" : "smooth" }); view.fit(); } }, "Back to the chip", icon("chip"))),
    ),
  );
}
