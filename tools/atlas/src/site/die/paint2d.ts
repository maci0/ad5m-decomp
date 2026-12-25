import type { Camera, Renderer } from "./gl";
import { KIND, type Scene } from "./scene";

// Canvas 2D drawing of the die: the fallback without WebGL2, and the small maps on other pages.

let hatch: HTMLCanvasElement | undefined;
function hatchTile(): HTMLCanvasElement {
  if (hatch) return hatch;
  hatch = document.createElement("canvas");
  hatch.width = 8;
  hatch.height = 8;
  const c = hatch.getContext("2d") as CanvasRenderingContext2D;
  c.fillStyle = "#33252c";
  c.fillRect(0, 0, 8, 8);
  c.strokeStyle = "#8d7a80";
  c.lineWidth = 1.2;
  for (const o of [-8, 0, 8]) {
    c.beginPath();
    c.moveTo(o - 1, 9);
    c.lineTo(o + 9, -1);
    c.stroke();
  }
  return hatch;
}

/** `dim` tells which rectangles are drawn faded, by index in the scene. */
export function paint(ctx: CanvasRenderingContext2D, scene: Scene, cam: Camera, W: number, H: number, dim?: (i: number) => boolean): void {
  const pattern = ctx.createPattern(hatchTile(), "repeat") as CanvasPattern;
  ctx.fillStyle = "#0d060a";
  ctx.fillRect(0, 0, W, H);
  for (let i = 0; i < scene.count; i++) {
    const kind = scene.colors[i * 4 + 3];
    if (kind === KIND.straps) continue;
    let w = scene.rects[i * 4 + 2] * cam.k;
    let h = scene.rects[i * 4 + 3] * cam.k;
    const x = (scene.rects[i * 4] - cam.x) * cam.k + W / 2;
    const y = (scene.rects[i * 4 + 1] - cam.y) * cam.k + H / 2;
    if (x > W || y > H || x + w < 0 || y + h < 0) continue;
    if (kind === KIND.cell || kind === KIND.bare) {
      if (w > 3) w -= Math.min(1, w * 0.08);
      if (h > 3) h -= Math.min(1, h * 0.08);
    }
    ctx.globalAlpha = dim?.(i) ? 0.24 : 1;
    if (kind === KIND.bare && w > 3 && h > 3) ctx.fillStyle = pattern;
    else ctx.fillStyle = `rgb(${scene.colors[i * 4]} ${scene.colors[i * 4 + 1]} ${scene.colors[i * 4 + 2]})`;
    const cut = kind === KIND.cell && scene.params[i * 2 + 1] ? Math.min(Math.min(w, h) * 0.34, 15 * cam.k) : 0;
    if (cut > 1.2) {
      ctx.beginPath();
      ctx.moveTo(x, y);
      ctx.lineTo(x + w - cut, y);
      ctx.lineTo(x + w, y + cut);
      ctx.lineTo(x + w, y + h);
      ctx.lineTo(x, y + h);
      ctx.fill();
    } else ctx.fillRect(x, y, w, h);
  }
  ctx.globalAlpha = 1;
}

export function createPainter(canvas: HTMLCanvasElement, scene: Scene): Renderer {
  const ctx = canvas.getContext("2d") as CanvasRenderingContext2D;
  return {
    draw(cam, width, height, ratio) {
      const w = Math.round(width * ratio);
      const h = Math.round(height * ratio);
      if (canvas.width !== w || canvas.height !== h) {
        canvas.width = w;
        canvas.height = h;
      }
      paint(ctx, scene, { ...cam, k: cam.k * ratio }, w, h);
    },
    dispose() {},
  };
}
