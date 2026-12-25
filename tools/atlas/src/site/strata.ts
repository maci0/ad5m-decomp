import type { Component } from "../contract";
import { bytes, h, num, percent } from "./dom";

// The firmware stack as a cut through the chip: one band per component, boot ROM side at the bottom.

export const LAYER_COLOR = ["#c98f52", "#d3ad6b", "#c3d95a", "#f0689e", "#f58a4c"];
export const layerIndex = (c: Component): number => Number(/^L(\d)/.exec(c.layer)?.[1] ?? 0);
export const layerName = (c: Component): string => c.layer.replace(/^L\d\s+/, "");

export function proofText(c: Component): string {
  if (c.proof === "identical") return "Every byte is identical";
  if (c.proof === "source-built") return "Built from source, bytes not compared";
  if (c.functions && c.functions.matched === c.functions.total) return `${num(c.functions.total)} of ${num(c.functions.total)} functions match`;
  return c.bytes && c.matchedBytes ? `${percent(c.matchedBytes, c.bytes)} of bytes matched` : "Unfinished";
}
export const sizeText = (c: Component): string => (c.bytes ? bytes(c.bytes) : "size not recorded");

/** Band height: grows with the logarithm of the size, so that 9 KiB and 6 GiB fit in one drawing. */
export const thickness = (c: Component, low: number, high: number): number => {
  const v = c.bytes ? Math.log2(c.bytes) : 12;
  return Math.round(low + ((Math.min(33, Math.max(11, v)) - 11) / 22) * (high - low));
};

export function shareOf(c: Component): number {
  if (c.proof === "identical") return 1;
  if (c.functions && c.functions.matched === c.functions.total) return 1;
  return c.bytes ? c.matchedBytes / c.bytes : 0;
}

export function band(c: Component, height: number, ...kids: Node[]): HTMLElement {
  const share = shareOf(c);
  return h(
    "a",
    {
      class: `band ${c.proof}${c.used ? "" : " idle"}`,
      href: `#/stack/${c.id}`,
      style: `--h:${height}px;--c:${LAYER_COLOR[layerIndex(c)]};--share:${(share * 100).toFixed(1)}%`,
    },
    h("span", { class: "fillbar", "aria-hidden": "true" }),
    ...kids,
  );
}
