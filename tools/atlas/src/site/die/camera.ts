import type { Camera } from "./gl";
import type { Rect } from "./layout";

export const easeOut = (t: number): number => (t >= 1 ? 1 : 1 - 2 ** (-10 * t));

/** Smooth zoom and pan between two views (van Wijk and Nuij). */
export function flight(from: Camera, to: Camera, width: number): { at: (t: number) => Camera; length: number } {
  const rho = 1.35;
  const w0 = width / from.k;
  const w1 = width / to.k;
  const dx = to.x - from.x;
  const dy = to.y - from.y;
  const d = Math.hypot(dx, dy);
  if (d < 1e-3 * Math.min(w0, w1)) {
    const S = Math.abs(Math.log(w1 / w0)) / rho;
    return { length: S, at: (t) => ({ x: from.x + dx * t, y: from.y + dy * t, k: from.k * (to.k / from.k) ** t }) };
  }
  const b = (w: number, sign: number): number => (w1 * w1 - w0 * w0 + sign * rho ** 4 * d * d) / (2 * w * rho * rho * d);
  const r0 = Math.asinh(-b(w0, 1));
  const r1 = Math.asinh(-b(w1, -1));
  const S = (r1 - r0) / rho;
  return {
    length: Math.abs(S),
    at: (t) => {
      if (t >= 1) return { ...to };
      const s = t * S;
      const u = (w0 / (rho * rho * d)) * (Math.cosh(r0) * Math.tanh(rho * s + r0) - Math.sinh(r0));
      return { x: from.x + u * dx, y: from.y + u * dy, k: (width / w0) * (Math.cosh(rho * s + r0) / Math.cosh(r0)) };
    },
  };
}

/** Camera that shows a rectangle inside a stage whose edges may be covered by panels. */
export function frame(r: Rect, width: number, height: number, inset: { top: number; right: number; bottom: number; left: number }, maxScale: number): Camera {
  const w = Math.max(40, width - inset.left - inset.right);
  const h = Math.max(40, height - inset.top - inset.bottom);
  const k = Math.min(w / r.w, h / r.h, maxScale);
  return { x: r.x + r.w / 2 + (inset.right - inset.left) / 2 / k, y: r.y + r.h / 2 + (inset.bottom - inset.top) / 2 / k, k };
}
