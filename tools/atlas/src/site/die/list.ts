import type { ModuleGroup } from "../../contract";
import { type Firmware, GROUP_COLOR, GROUP_LABEL, STATUS_TEXT, bareName } from "../data";
import { bytes, h, hex, num, percent } from "../dom";
import { swatch } from "../ui";
import type { Floorplan } from "./layout";

/** The same hierarchy as the chip, as nested lists. Branches are filled when they are opened. */
export function dieList(fw: Firmware, plan: Floorplan): HTMLElement {
  const branch = (title: Node[], note: string, fill: () => Node[]): HTMLElement => {
    const box = h("ul");
    const d = h("details", {}, h("summary", {}, ...title, h("small", {}, note)), box);
    d.addEventListener("toggle", () => {
      if (d.open && !box.childElementCount) box.append(...fill());
    });
    return h("li", {}, d);
  };
  const text = (t: string): Node => document.createTextNode(t);
  const groups = [...new Set(plan.modules.map((m) => m.group))] as ModuleGroup[];
  return h(
    "div",
    { class: "die-list" },
    h(
      "ul",
      {},
      ...groups.map((g) => {
        const modules = plan.modules.filter((m) => m.group === g);
        const total = modules.reduce((a, m) => a + m.bytes, 0);
        return branch([swatch(GROUP_COLOR[g]), text(GROUP_LABEL[g])], `${num(modules.length)} ${modules.length === 1 ? "block" : "blocks"}, ${bytes(total)}, ${percent(modules.reduce((a, m) => a + m.matched, 0), total)} matched`, () =>
          modules.map((m) =>
            branch([text(m.label)], `${bytes(m.bytes)}, ${percent(m.matched, m.bytes)} matched`, () =>
              m.classes.map((b) =>
                branch([h("code", {}, b.name)], `${num(b.fns.length)} functions, ${bytes(b.bytes)}`, () =>
                  [...b.fns]
                    .sort((x, y) => fw.size[y] - fw.size[x])
                    .map((f) => h("li", {}, h("a", { href: `#/fn/${hex(fw.va[f])}` }, bareName(fw.name[f])), h("small", {}, `${bytes(fw.size[f])}, ${STATUS_TEXT[fw.status[f]].toLowerCase()}`))),
                ),
              ),
            ),
          ),
        );
      }),
    ),
  );
}
