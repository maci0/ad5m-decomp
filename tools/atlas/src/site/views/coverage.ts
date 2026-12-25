import type { Component } from "../../contract";
import { type Firmware, GROUP_COLOR, STATUS_DOC, bareName, isMatched, loadFirmware, loadStack } from "../data";
import { breakable, bytes, h, hex, icon, num, percent } from "../dom";
import { proofText, shareOf, sizeText } from "../strata";
import { type View, bar, chips, lead, levels, swatch } from "../ui";

type Row = { label: string; href: string; color: string; count: number; matched: number; bytes: number; exactBytes: number; matchedBytes: number };

function tally(fw: Firmware, key: (i: number) => number, row: (k: number) => Pick<Row, "label" | "href" | "color">): Row[] {
  const out = new Map<number, Row>();
  for (let i = 0; i < fw.count; i++) {
    const k = key(i);
    let r = out.get(k);
    if (!r) {
      r = { ...row(k), count: 0, matched: 0, bytes: 0, exactBytes: 0, matchedBytes: 0 };
      out.set(k, r);
    }
    r.count++;
    r.bytes += fw.size[i];
    if (fw.status[i] === 0) r.exactBytes += fw.size[i];
    if (isMatched(fw.status[i])) {
      r.matched++;
      r.matchedBytes += fw.size[i];
    }
  }
  return [...out.values()];
}

export async function coverage(): Promise<View> {
  const [fw, stack] = await Promise.all([loadFirmware(), loadStack()]);
  const t = fw.total;
  const modules = tally(fw, (i) => fw.module[i], (k) => ({ label: fw.modules[k].label, href: `#/block/${fw.modules[k].id}`, color: GROUP_COLOR[fw.modules[k].group] }));
  const unitModule = new Map<number, number>();
  for (let i = 0; i < fw.count; i++) if (fw.unit[i] >= 0 && !unitModule.has(fw.unit[i])) unitModule.set(fw.unit[i], fw.module[i]);
  const units = tally(fw, (i) => fw.unit[i], (k) => {
    const m = fw.modules[unitModule.get(k) ?? 0];
    return { label: k < 0 ? "No unit recorded" : fw.units[k], href: `#/block/${m.id}`, color: k < 0 ? "#a9808f" : GROUP_COLOR[m.group] };
  }).filter((r) => r.matchedBytes < r.bytes);
  const left = (r: Row): number => r.bytes - r.matchedBytes;
  const longest = Math.max(...modules.map((r) => r.bytes));

  const box = h("ol", { class: "cover" });
  const fill = (order: string): void => {
    const sorted = [...modules].sort(order === "left" ? (a, b) => left(b) - left(a) : order === "share" ? (a, b) => a.matchedBytes / a.bytes - b.matchedBytes / b.bytes : (a, b) => b.bytes - a.bytes);
    box.replaceChildren(
      ...sorted.map((r) =>
        h(
          "li",
          {},
          h("a", { href: r.href }, h("span", { class: "name" }, r.label), h("span", { class: "len", style: `--w:${Math.max(0.5, (r.bytes / longest) * 100).toFixed(2)}%` }, levels(r.exactBytes, r.matchedBytes - r.exactBytes, r.bytes, r.color)), h("b", {}, percent(r.matchedBytes, r.bytes)), h("small", {}, left(r) ? `${bytes(left(r))} left in ${num(r.count - r.matched)} ${r.count - r.matched === 1 ? "function" : "functions"}` : "all matched")),
        ),
      ),
    );
  };
  fill("left");
  const open = [...fw.va.keys()].filter((i) => !isMatched(fw.status[i]));
  const small = open.sort((a, b) => fw.size[a] - fw.size[b]).slice(0, 12);

  const sums = [0, 1, 2, 3].map((s) => {
    const list = [...fw.va.keys()].filter((i) => fw.status[i] === s);
    return { count: list.length, bytes: list.reduce((a, i) => a + fw.size[i], 0) };
  });
  const rest = { count: sums[2].count + sums[3].count, bytes: sums[2].bytes + sums[3].bytes };
  const parts = [
    { status: 0, name: "exact", href: "exact", ...sums[0] },
    { status: 1, name: "relocated", href: "reloc", ...sums[1] },
    { status: 3, name: "not matched", href: "unmatched", ...rest },
  ];
  const share = (n: number): string => percent(n, t.functionBytes);
  const three = h(
    "div",
    { class: "verdicts" },
    h("div", { class: "whole", role: "img", "aria-label": `Share of the bytes: ${parts.map((p) => `${share(p.bytes)} ${p.name}`).join(", ")}` }, ...parts.map((p) => h("i", { class: `fill f${p.status}`, style: `width:${((p.bytes / t.functionBytes) * 100).toFixed(3)}%` }))),
    h(
      "ul",
      {},
      ...parts.map((p) =>
        h(
          "li",
          {},
          h("a", { href: `#/functions?status=${p.href}` }, h("strong", {}, share(p.bytes)), h("span", {}, h("i", { class: `fill f${p.status}`, "aria-hidden": "true" }), p.name), h("small", {}, `${num(p.count)} functions, ${num(p.bytes)} bytes`)),
          h("p", {}, STATUS_DOC[p.status]),
        ),
      ),
    ),
  );

  return {
    title: "Coverage",
    node: h(
      "div",
      { class: "page" },
      lead("Coverage", `${num(t.matched)} of ${num(t.functions)} functions in firmwareExe match (${percent(t.matched, t.functions, 2)}). Together they hold ${num(t.matchedBytes)} of ${num(t.bytes)} bytes of code (${percent(t.matchedBytes, t.bytes, 2)}). The total includes ${num(t.bytes - t.functionBytes)} bytes of padding between functions.`),
      three,
      h("div", { class: "toolbar" }, h("h2", {}, "Blocks of firmwareExe"), chips("Order", [{ id: "left", text: "Most bytes left" }, { id: "size", text: "Largest" }, { id: "share", text: "Least matched" }], "left", fill)),
      h("p", { class: "note" }, "Longer bars mean more code. Solid parts are exact, ruled parts are relocated and hatched parts are not matched."),
      box,
      h(
        "div",
        { class: "two" },
        h(
          "section",
          {},
          h("h2", {}, "Original files with the most unmatched code"),
          h("table", { class: "rows", "aria-label": "Original files with the most unmatched code" }, h("thead", {}, h("tr", {}, h("th", { scope: "col" }, "File"), h("th", { scope: "col", class: "numeric" }, "Not matched"), h("th", { scope: "col", class: "numeric" }, "Bytes left"))), h("tbody", {}, ...units.sort((a, b) => left(b) - left(a)).slice(0, 14).map((r) => h("tr", {}, h("td", {}, swatch(r.color), " ", h("code", {}, breakable(r.label))), h("td", { class: "numeric" }, num(r.count - r.matched)), h("td", { class: "numeric" }, num(left(r))))))),
        ),
        h(
          "section",
          {},
          h("h2", {}, "Smallest unmatched functions"),
          h("table", { class: "rows", "aria-label": "Smallest unmatched functions" }, h("thead", {}, h("tr", {}, h("th", { scope: "col" }, "Function"), h("th", { scope: "col", class: "numeric" }, "Bytes"))), h("tbody", {}, ...small.map((i) => h("tr", {}, h("td", {}, h("a", { href: `#/fn/${hex(fw.va[i])}` }, h("code", {}, breakable(bareName(fw.name[i]))))), h("td", { class: "numeric" }, num(fw.size[i])))))),
          h("p", { class: "after" }, h("a", { class: "go", href: "#/functions?status=unmatched&sort=size&order=down" }, `See all ${num(open.length)} unmatched functions`, icon("right"))),
        ),
      ),
      h("h2", { class: "block-title" }, "All parts of the firmware"),
      h(
        "div",
        { class: "scroll-x", tabindex: 0, role: "region", "aria-label": "Components" },
        h(
          "table",
          { class: "rows", "aria-label": "Components" },
          h("thead", {}, h("tr", {}, ...["Component", "Size", "Matched", "Result"].map((x) => h("th", { scope: "col" }, x)))),
          h("tbody", {}, ...stack.map((c: Component) => h("tr", {}, h("td", {}, h("a", { href: `#/stack/${c.id}` }, c.name)), h("td", { class: "nowrap" }, sizeText(c)), h("td", { class: "barcell" }, c.proof === "source-built" ? "Not compared" : bar(shareOf(c), "#4fd6a0", proofText(c))), h("td", {}, proofText(c))))),
        ),
      ),
    ),
  };
}
