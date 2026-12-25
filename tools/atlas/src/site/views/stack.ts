import type { Component } from "../../contract";
import { loadStack } from "../data";
import { h, icon, num, plural, repoUrl } from "../dom";
import { LAYER_COLOR, layerIndex, layerName, proofText, shareOf, sizeText } from "../strata";
import { NotFound, type View, bar, external, iconButton, lead } from "../ui";

// The storage of the printer cut open like a wafer: programs are metal lines, the boot side is at the bottom,
// and the two microcontrollers are dies of their own, wired to the main processor.

const LAYER_DOC = [
  "The first sectors of the eMMC. The boot ROM looks for boot0 here.",
  "Everything between the boot ROM and the kernel. OP-TEE runs in the secure world next to Linux.",
  "The kernel, its driver module, and the partitions that U-Boot reads.",
  "The root file system and the programs that run the printer.",
];
const PROOF_DOC: Record<Component["proof"], [title: string, text: string]> = {
  identical: ["Every byte is identical", "The rebuilt file and the stock file are the same."],
  "source-built": ["Built from source", "It is built from source, but its bytes were not compared with the stock file."],
  partial: ["Unfinished", "Some bytes still differ or are missing."],
};

/** Where else in the atlas a component appears. */
function elsewhere(c: Component): [string, string][] {
  const out: [string, string][] = [];
  if (c.id === "firmware-exe") out.push(["#/", "Open the chip map"], ["#/coverage", "Show its coverage by block"]);
  if (c.id === "op-tee" || c.id === "dsp") out.push(["#/memory/host", "Show its memory map"]);
  if (/\(p\d/.test(c.file) || c.id === "reserved-gpt" || c.id === "disk-image") out.push(["#/memory/emmc", "Show it on the eMMC map"]);
  if (layerIndex(c) === 4) out.push(["#/memory/mcu", "Show its memory map"], ["#/machines/mcu", "Show its state machines"]);
  if (layerIndex(c) < 2) out.push(["#/machines/boot", "Show the boot state machines"]);
  return out;
}

function line(c: Component): HTMLElement {
  const share = shareOf(c);
  return h(
    "a",
    { class: `line ${c.proof}${c.used ? "" : " idle"}`, href: `#/stack/${c.id}`, "data-id": c.id, style: `--share:${(share * 100).toFixed(1)}%` },
    h("strong", {}, c.name),
    h("span", { class: "size" }, sizeText(c)),
    h("span", { class: "proof" }, c.proof === "identical" ? "Identical" : c.proof === "source-built" ? "Built from source" : proofText(c), c.used ? "" : ", not used"),
    h("i", { "aria-hidden": "true" }),
  );
}

type Page = { node: HTMLElement; show: (id: string | undefined) => string };
let page: Page | undefined;

function build(all: Component[]): Page {
  const byLayer = [0, 1, 2, 3, 4].map((l) => all.filter((c) => layerIndex(c) === l));
  const panel = h("aside", { class: "part-panel", "aria-live": "polite", "aria-label": "Details" });
  const layer = (l: number): HTMLElement =>
    h(
      "section",
      { class: "stratum", style: `--c:${LAYER_COLOR[l]}` },
      h("header", {}, h("h2", {}, layerName(byLayer[l][0])), h("p", {}, LAYER_DOC[l])),
      h("div", { class: "lines" }, ...byLayer[l].map(line)),
    );
  const board = (title: string, wire: string, parts: Component[]): HTMLElement => h("div", { class: "island" }, h("h3", {}, title), h("div", { class: "lines" }, ...parts.map(line)), h("p", { class: "wire" }, wire));
  const pick = (id: string): Component => byLayer[4].find((c) => c.id === id) as Component;
  const cut = h(
    "div",
    { class: "cut" },
    h(
      "section",
      { class: "islands", style: `--c:${LAYER_COLOR[4]}` },
      h("header", {}, h("h2", {}, layerName(byLayer[4][0])), h("p", {}, "Two boards, each with its own processor. The main processor talks to them over serial links.")),
      board("Mainboard", "UART5, 230400 baud", [pick("mcu-mainboard")]),
      board("Extruder board", "UART1, 230400 baud", [pick("mcu-eboard"), pick("eboard-iap")]),
    ),
    layer(3),
    layer(2),
    layer(1),
    layer(0),
    h("p", { class: "silicon" }, h("strong", {}, "Allwinner T113-S3"), " The boot ROM in the processor loads boot0 from the eMMC."),
  );
  const order = [...byLayer[0], ...byLayer[1], ...byLayer[2], ...byLayer[3], ...byLayer[4]];

  const sizes = all.map((c) => c.bytes).filter(Boolean);
  const legend = (): Node[] => [
    h("h2", {}, "How to read the blocks"),
    h("p", {}, `Each block is one file or partition of the stock firmware, with its size. The blocks are equally wide, because the largest is about ${num(Math.round(Math.max(...sizes) / Math.min(...sizes) / 1e6))} million times the size of the smallest. The stripe at the foot of a block shows how much of it the rebuild reproduces.`),
    h(
      "dl",
      { class: "proofs" },
      ...(Object.keys(PROOF_DOC) as Component["proof"][]).flatMap((p) => [
        h("dt", {}, h("i", { class: `line-key ${p}`, "aria-hidden": "true" }), PROOF_DOC[p][0], h("b", {}, num(all.filter((c) => c.proof === p).length))),
        h("dd", {}, PROOF_DOC[p][1]),
      ]),
      h("dt", {}, h("i", { class: "line-key idle", "aria-hidden": "true" }), "Not used", h("b", {}, num(all.filter((c) => !c.used).length))),
      h("dd", {}, "In the image, but not needed by the printer."),
    ),
  ];
  const detail = (c: Component): Node[] => {
    const i = order.indexOf(c);
    const go = (d: number, label: string, name: "left" | "right"): HTMLElement => {
      const to = order[i + d];
      const b = iconButton(to ? `${label}: ${to.name}` : label, name, () => {
        location.hash = `#/stack/${to.id}`;
      });
      b.disabled = !to;
      return b;
    };
    const share = shareOf(c);
    return [
      h("header", {}, h("h2", {}, c.name), h("a", { class: "btn square", href: "#/stack", "aria-label": "Close", title: "Close" }, icon("close"))),
      h("p", {}, c.doc),
      c.proof === "source-built" ? h("p", { class: "verdict-line" }, h("i", { class: "line-key source-built", "aria-hidden": "true" }), PROOF_DOC["source-built"][1]) : h("div", { class: "verdict-line" }, bar(share, "#4fd6a0", proofText(c)), h("span", {}, proofText(c))),
      h(
        "dl",
        { class: "kv" },
        h("dt", {}, "Layer"),
        h("dd", {}, layerName(c)),
        h("dt", {}, "File"),
        h("dd", {}, h("code", {}, c.file)),
        h("dt", {}, "Size"),
        h("dd", {}, c.bytes ? `${sizeText(c)} (${num(c.bytes)} bytes)` : "Size not recorded"),
        ...(c.functions ? [h("dt", {}, "Functions"), h("dd", {}, `${num(c.functions.matched)} of ${num(c.functions.total)} match`)] : []),
        h("dt", {}, "Built with"),
        h("dd", {}, c.toolchain),
        h("dt", {}, "Used"),
        h("dd", {}, c.used ? "Yes" : "No, nothing on the printer needs it"),
      ),
      h("ul", { class: "links" }, h("li", {}, external(repoUrl(c.link), "How it is rebuilt")), ...elsewhere(c).map(([href, text]) => h("li", {}, h("a", { href }, text)))),
      h("footer", {}, go(-1, "Previous part", "left"), go(1, "Next part", "right"), h("span", { class: "note" }, `Part ${i + 1} of ${num(order.length)}`)),
    ];
  };

  const same = all.filter((c) => c.proof === "identical").length;
  const node = h(
    "div",
    { class: "page stack-page" },
    lead("Stack", `The stock firmware is ${plural(all.length, "part")}, from the first sectors of the eMMC to the two motion boards. For ${num(same)} of them, every byte of the rebuild is identical.`),
    h("div", { class: "cut-layout" }, cut, panel),
  );
  const show = (id: string | undefined): string => {
    const c = id ? all.find((x) => x.id === id) : undefined;
    if (id && !c) throw new NotFound(`The stack has no part named "${id}".`);
    panel.replaceChildren(...(c ? detail(c) : legend()));
    panel.classList.toggle("open", !!c);
    cut.classList.toggle("focused", !!c);
    for (const a of cut.querySelectorAll<HTMLElement>(".line")) {
      if (a.dataset.id === id) a.setAttribute("aria-current", "true");
      else a.removeAttribute("aria-current");
    }
    return c?.name ?? "Stack";
  };
  return { node, show };
}

export async function stack(params: string[]): Promise<View> {
  if (!page) {
    page = build(await loadStack());
  }
  return { title: page.show(params[1]), node: page.node };
}
