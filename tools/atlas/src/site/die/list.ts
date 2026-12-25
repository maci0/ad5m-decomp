import { type Firmware, GROUP_COLOR, LEGEND, STATUS_TEXT, bareName } from "../data";
import { breakable, bytes, h, hex, percent, plural } from "../dom";
import { swatch } from "../ui";
import type { Floorplan } from "./layout";

/** The same hierarchy as the chip, as nested lists. Branches are filled when they are opened. */
export function dieList(fw: Firmware, plan: Floorplan, numbers: Map<number, number>): HTMLElement {
  const branch = (title: Node, note: string, fill: () => Node[]): HTMLElement => {
    const box = h("ul");
    const d = h("details", {}, h("summary", {}, title, h("small", {}, note)), box);
    d.addEventListener("toggle", () => {
      if (d.open && !box.childElementCount) box.append(...fill());
    });
    return h("li", {}, d);
  };
  return h(
    "div",
    { class: "die-list" },
    ...LEGEND.map(([label, groups]) => {
      const modules = plan.modules.filter((m) => groups.includes(m.group) && m.bytes).sort((a, b) => (numbers.get(a.id) ?? 0) - (numbers.get(b.id) ?? 0));
      const total = modules.reduce((a, m) => a + m.bytes, 0);
      return h(
        "section",
        { "data-group": groups[0] },
        h("h2", {}, swatch(GROUP_COLOR[groups[0]]), label),
        h("p", { class: "note" }, `${plural(modules.length, "block")}, ${bytes(total)}, ${percent(modules.reduce((a, m) => a + m.matched, 0), total)} matched`),
        h(
          "ul",
          {},
          ...modules.map((m) =>
            branch(h("b", {}, m.label), `${bytes(m.bytes)}, ${percent(m.matched, m.bytes)} matched`, () =>
              m.classes.map((b) =>
                branch(h("code", {}, breakable(b.name)), `${plural(b.fns.length, "function")}, ${bytes(b.bytes)}`, () =>
                  [...b.fns]
                    .sort((x, y) => fw.size[y] - fw.size[x])
                    .map((f) => h("li", {}, h("a", { href: `#/fn/${hex(fw.va[f])}` }, breakable(bareName(fw.name[f]))), h("small", {}, `${bytes(fw.size[f])}, ${STATUS_TEXT[fw.status[f]].toLowerCase()}`))),
                ),
              ),
            ),
          ),
        ),
      );
    }),
  );
}
