import type { Scene } from "./scene";

export type Camera = { x: number; y: number; k: number };
export type Renderer = { draw: (cam: Camera, width: number, height: number, ratio: number) => void; dispose: () => void };

const VERTEX = `#version 300 es
layout(location=0) in vec4 a_rect;
layout(location=1) in vec4 a_color;
layout(location=2) in vec2 a_param;
uniform vec3 u_cam;   // centre in units, device pixels per unit
uniform vec2 u_size;  // device pixels
out vec2 v_p;         // position inside the rectangle, in units
flat out vec2 v_wh;
flat out vec2 v_at;
flat out vec3 v_color;
flat out int v_kind;
flat out vec2 v_param;
void main() {
  vec2 corner = vec2(gl_VertexID & 1, gl_VertexID >> 1);
  // One extra pixel on each side carries the antialiased edge.
  float m = 1.0 / u_cam.z;
  v_p = corner * (a_rect.zw + 2.0 * m) - m;
  v_wh = a_rect.zw;
  v_at = a_rect.xy;
  v_color = a_color.rgb;
  v_kind = int(a_color.a * 255.0 + 0.5);
  v_param = a_param;
  vec2 px = (a_rect.xy + v_p - u_cam.xy) * u_cam.z;
  gl_Position = vec4(px / (u_size * 0.5) * vec2(1.0, -1.0), 0.0, 1.0);
}`;

const FRAGMENT = `#version 300 es
precision highp float;
uniform vec3 u_cam;
uniform vec2 u_size;
in vec2 v_p;
flat in vec2 v_wh;
flat in vec2 v_at;
flat in vec3 v_color;
flat in int v_kind;
flat in vec2 v_param;
out vec4 o;

const vec3 SUB = vec3(0.102, 0.051, 0.078);
const vec3 DEEP = vec3(0.067, 0.031, 0.051);
const vec3 TRACE = vec3(0.361, 0.224, 0.294);
const vec3 GOLD = vec3(0.949, 0.741, 0.294);
const vec3 INK = vec3(0.984, 0.933, 0.941);
const vec3 BARE = vec3(0.553, 0.478, 0.502);

float hash(vec2 p) {
  uvec2 q = uvec2(ivec2(p)) * uvec2(1597334673u, 3812015801u);
  uint n = (q.x ^ q.y) * 1597334673u;
  n ^= n >> 15;
  return float(n) * (1.0 / 4294967296.0);
}
float noise(vec2 p) {
  vec2 i = floor(p), f = p - i;
  f = f * f * (3.0 - 2.0 * f);
  return mix(mix(hash(i), hash(i + vec2(1, 0)), f.x), mix(hash(i + vec2(0, 1)), hash(i + vec2(1, 1)), f.x), f.y);
}
// Share of this pixel covered by the interval a..b, in units along one axis.
float span(float x, float a, float b) {
  float k = u_cam.z;
  return clamp(min((b - x) * k, 0.5) - max((a - x) * k, -0.5), 0.0, 1.0);
}
float box(vec2 p, vec2 a, vec2 b) { return span(p.x, a.x, b.x) * span(p.y, a.y, b.y); }
// A line of the given width repeated at a pitch; fades to its average when too fine to draw.
float lines(float x, float pitch, float width) {
  float px = pitch * u_cam.z;
  float t = mod(x, pitch);
  float l = span(t, 0.0, width) + span(t, pitch, pitch + width);
  return mix(width / pitch, min(l, 1.0), smoothstep(2.0, 4.5, px));
}
float seen(float units, float from, float to) { return smoothstep(from, to, units * u_cam.z); }
// Signed distance to a rectangle with cut corners.
float chamfer(vec2 p, vec2 wh, float c) {
  vec2 q = abs(p - wh * 0.5) - wh * 0.5;
  return max(max(q.x, q.y), (q.x + q.y + c) * 0.7071);
}
float inside(float d) { return clamp(0.5 - d * u_cam.z, 0.0, 1.0); }
float ring(float d, float at, float w) { return clamp(0.5 - (abs(d + at) - w * 0.5) * u_cam.z, 0.0, 1.0) * min(1.0, w * u_cam.z); }

vec3 matched(vec2 w, vec3 c, float seed) {
  // Coarse to fine: macro style, placement tiles, cell rows and rails, gates, contacts.
  float far = 1.0 - seen(8.0, 6.0, 16.0);
  float big = smoothstep(16.0, 34.0, min(v_wh.x, v_wh.y));
  vec3 col = c;
  if (far * big > 0.0) {
    // Large functions look like the macros of a real chip: arrays, banks and random logic.
    float style = fract(seed * 7.13);
    float dark = 0.0;
    if (style < 0.26) dark = lines(v_p.x, 11.0, 3.6);
    else if (style < 0.5) dark = lines(v_p.y, 9.0, 3.0);
    else if (style < 0.72) dark = max(lines(v_p.x, 26.0, 3.2), lines(v_p.y, 13.0, 2.6) * 0.8);
    else dark = step(0.62, hash(floor(w / vec2(7.0, 5.0)) + 3.0)) * seen(5.0, 1.2, 2.4);
    col *= 1.0 - dark * 0.34 * far * big;
  }
  float light = (hash(floor(w / 24.0)) - 0.5) * 0.12 * seen(24.0, 3.0, 12.0) * (1.0 - seen(24.0, 90.0, 260.0));
  light += (hash(floor(w / vec2(12.0, 8.0)) + 7.0) - 0.5) * 0.24 * seen(8.0, 1.8, 6.0) * (1.0 - seen(8.0, 80.0, 200.0) * 0.6);
  light += (hash(floor(w / vec2(3.0, 4.0)) + 17.0) - 0.5) * 0.16 * seen(3.0, 0.9, 3.0) * (1.0 - seen(3.0, 20.0, 60.0));
  col *= 1.0 + light;
  float row = floor(w.y / 8.0);
  float detail = seen(8.0, 5.0, 14.0);
  // Diffusion wells, lighter and darker, in rows between the supply rails.
  float wy = mod(w.y, 8.0);
  float wells = span(wy, 1.6, 3.7) + span(wy, 4.6, 7.2);
  float wx = floor(w.x / 4.0);
  float on = step(0.22, hash(vec2(floor(wx / 3.0), row * 2.0 + step(4.0, wy))));
  col = mix(col, col * 0.62, (1.0 - wells * on) * 0.75 * detail);
  float gates = lines(w.x + 0.6, 4.0, 1.0) * step(0.3, hash(vec2(wx, row))) * span(wy, 1.2, 7.6);
  col = mix(col, mix(c, INK, 0.42), gates * 0.55 * detail);
  float rails = lines(w.y + 0.45, 8.0, 0.9);
  col = mix(col, mix(c, INK, 0.3), rails * mix(0.28, 0.75, detail));
  // One contact for every four units, which is four bytes of code.
  float near = seen(2.0, 5.0, 14.0);
  if (near > 0.0) {
    vec2 g = mod(w, 2.0) - 1.0;
    float bright = hash(floor(w / 2.0) + 31.0);
    float dotc = box(g, vec2(-0.42), vec2(0.42));
    float rim = box(g, vec2(-0.6), vec2(0.6));
    col = mix(col, c * 0.3, rim * 0.75 * near);
    col = mix(col, mix(mix(c, INK, 0.5), GOLD, bright * 0.7), dotc * near * (0.5 + 0.5 * bright));
  }
  return col;
}

vec3 bare(vec2 w, vec3 c) {
  float k = u_cam.z;
  vec3 ground = mix(SUB, c, 0.2) * (0.9 + 0.2 * noise(w / 9.0));
  // The hatch keeps its pitch on screen: one octave fades into the next while zooming.
  float want = log2(9.0 / k);
  float oct = floor(want);
  float f = want - oct;
  float pitch = exp2(oct);
  float s = (w.x + w.y) * 0.7071;
  float wpx = 1.5 / k;
  float a = abs(mod(s, pitch) - pitch * 0.5);
  float b = abs(mod(s, pitch * 2.0) - pitch * 0.5);
  float la = clamp((wpx * 0.5 - a) * k + 0.5, 0.0, 1.0);
  float lb = clamp((wpx * 0.5 - b) * k + 0.5, 0.0, 1.0);
  return mix(ground, c, mix(la, lb, smoothstep(0.35, 0.95, f)) * 0.8);
}

void main() {
  vec2 p = v_p, wh = v_wh, w = v_at + v_p;
  float k = u_cam.z;
  vec3 col = v_color;
  float a = 1.0;
  if (v_kind <= 1) {
    float gap = min(0.42, min(wh.x, wh.y) * 0.09);
    a = box(p, vec2(gap), wh - gap);
    float least = min(wh.x, wh.y) * k;
    // A relocated function lacks its top right corner.
    float cut = min(min(wh.x, wh.y) * 0.34, 15.0) * v_param.y;
    float slope = (wh.x - p.x + p.y - cut) * 0.7071;
    if (cut * k > 1.2) a *= clamp(slope * k + 0.5, 0.0, 1.0);
    if (a <= 0.0) discard;
    col = v_kind == 0 ? matched(w, col, v_param.x) : bare(w, col);
    // Edge of the etched step: lit from the top left.
    float e = max(1.0 / k, 0.18);
    float edge = smoothstep(5.0, 12.0, least);
    float hi = max(1.0 - span(p.x, gap + e, 1e6), 1.0 - span(p.y, gap + e, 1e6));
    float lo = max(1.0 - span(p.x, -1e6, wh.x - gap - e), 1.0 - span(p.y, -1e6, wh.y - gap - e));
    if (v_kind == 0) {
      col = mix(col, mix(v_color, INK, 0.4), hi * mix(0.22, 0.55, seen(1.0, 1.0, 6.0)) * edge);
      col = mix(col, v_color * 0.35, lo * 0.65 * edge);
    } else {
      col = mix(col, v_color, max(hi, lo) * 0.85 * smoothstep(3.0, 8.0, least));
    }
  } else if (v_kind == 2) {
    // Wiring channel: parallel traces, some of them stop at a via.
    bool vert = v_param.x > 0.5;
    float across = vert ? p.x : p.y, along = vert ? p.y : p.x;
    float width = vert ? wh.x : wh.y;
    a = box(p, vec2(0.0), wh);
    float n = floor(across / 3.0);
    float seg = floor(along / 90.0 + hash(vec2(n, v_param.y)) * 9.0);
    float h = hash(vec2(n + v_param.y * 13.0, seg));
    float l = lines(across + 0.7, 3.0, 1.3) * step(0.16, h) * step(1.5, across) * step(across, width - 1.5);
    vec3 metal = mix(TRACE, mix(GOLD, TRACE, 0.35), step(0.8, h));
    col = mix(DEEP, metal * (0.85 + 0.5 * h), l * 0.95);
  } else if (v_kind == 3) {
    a = box(p, vec2(0.6), wh - 0.6);
    vec2 g = mod(w, 4.0);
    float sq = box(g, vec2(0.8), vec2(3.2));
    col = mix(SUB, col, mix(0.36, sq, seen(4.0, 2.5, 6.0)) * 0.9);
  } else if (v_kind == 4) {
    a = box(p, vec2(0.0), wh);
    float d = -min(min(p.x, p.y), min(wh.x - p.x, wh.y - p.y));
    float g = ring(d, 1.6, 1.4) + ring(d, 4.4, 1.2) * 0.7;
    col = mix(col, v_color * 2.6 + 0.05, min(g, 1.0) * 0.8);
  } else if (v_kind == 5) {
    a = box(p, vec2(0.3), wh - 0.3);
    float d = -min(min(p.x, p.y), min(wh.x - p.x, wh.y - p.y));
    col = mix(col * 0.75, v_color * 2.2, ring(d, 0.8, 0.5) * 0.7);
  } else if (v_kind == 6) {
    a = box(p, vec2(0.0), wh);
    float brushed = noise(vec2(w.x / 40.0, w.y * 3.0));
    col = col * (0.82 + 0.3 * brushed * seen(1.0, 1.0, 4.0) + 0.1);
  } else if (v_kind == 7) {
    float d = chamfer(p, wh, 16.0);
    a = inside(d);
    vec2 q = p / wh - 0.5;
    // Bright metal in a passivation window, with the scratch the test needle left.
    float sheen = 0.78 + 0.3 * smoothstep(0.75, -0.6, q.x + q.y) + 0.06 * noise(w / 3.0) * seen(3.0, 2.0, 8.0);
    col = col * sheen;
    float turn = (hash(vec2(v_param.x, 3.0)) - 0.5) * 1.4;
    vec2 r = mat2(cos(turn), -sin(turn), sin(turn), cos(turn)) * (q + vec2(hash(vec2(v_param.x, 5.0)) - 0.5, hash(vec2(v_param.x, 8.0)) - 0.5) * 0.24);
    float scratch = smoothstep(1.0, 0.55, length(r / vec2(0.2, 0.055)));
    col = mix(col, col * 0.52, scratch * 0.8);
    col = mix(col, vec3(0.47, 0.32, 0.14), ring(d, 3.0, 3.0) * 0.8);
    col = mix(col, INK, ring(d, 5.4, 1.0) * 0.5);
  } else if (v_kind == 8) {
    float d = max(chamfer(p, wh, 0.0), (90.0 - p.x - p.y) * 0.7071);
    a = inside(d);
    float ringw = v_param.x;
    // Filler squares under the pads, as foundries add to keep the metal density even.
    vec2 g = mod(p, 12.0);
    float sq = box(g, vec2(3.4), vec2(8.6));
    col = mix(col * 0.92, TRACE * 0.5, mix(0.19, sq, seen(12.0, 3.0, 7.0)) * 0.55 * inside(d + 30.0));
    // Seal ring and saw edge.
    float s = ring(d, 9.0, 3.0) + ring(d, 15.0, 2.0) + ring(d, 20.0, 4.0);
    col = mix(col, mix(TRACE, GOLD, 0.22), min(s, 1.0) * 0.9);
    col = mix(col, INK * 0.5, ring(d, 1.6, 3.0) * 0.6);
    // Supply rings around the core.
    vec2 c = abs(p - wh * 0.5) - (wh * 0.5 - ringw);
    float e = max(c.x, c.y);
    if (e < 0.0) col = DEEP;
    float r = ring(e, -12.0, 9.0) + ring(e, -24.0, 9.0) + ring(e, -35.0, 5.0);
    float bright = 0.78 + 0.22 * noise(p / vec2(120.0));
    col = mix(col, mix(TRACE, GOLD, 0.42) * bright, min(r, 1.0) * 0.95);
  } else if (v_kind == 9) {
    a = box(p, vec2(0.0), wh);
    vec2 g = mod(p, 5.5);
    float via = box(g, vec2(1.6), vec2(3.9)) * seen(5.5, 4.0, 9.0);
    col = mix(col * 0.72, INK * 0.75, via * 0.55);
  }
  else if (v_kind == 10) {
    // Supply straps in the top metal, over everything in the block. They fade while zooming in.
    float strap = max(lines(w.x, 64.0, 4.0), lines(w.y, 92.0, 5.0));
    a = strap * box(p, vec2(5.0), wh - 5.0) * (1.0 - seen(8.0, 5.0, 13.0));
    col = mix(col, INK, 0.35);
    a *= 0.3;
  }
  // The microscope lights the middle of the field a little more than its edge.
  vec2 v = gl_FragCoord.xy / u_size - 0.5;
  col *= 1.06 - 0.42 * dot(v, v);
  o = vec4(col * a, a);
}`;

function compile(gl: WebGL2RenderingContext, type: number, text: string): WebGLShader {
  const sh = gl.createShader(type) as WebGLShader;
  gl.shaderSource(sh, text);
  gl.compileShader(sh);
  if (!gl.getShaderParameter(sh, gl.COMPILE_STATUS) && !gl.isContextLost()) throw new Error(gl.getShaderInfoLog(sh) ?? "shader failed to compile");
  return sh;
}

export function createGl(canvas: HTMLCanvasElement, scene: Scene): Renderer | null {
  const gl = canvas.getContext("webgl2", { alpha: false, antialias: false, powerPreference: "high-performance" });
  if (!gl) return null;
  const program = gl.createProgram() as WebGLProgram;
  gl.attachShader(program, compile(gl, gl.VERTEX_SHADER, VERTEX));
  gl.attachShader(program, compile(gl, gl.FRAGMENT_SHADER, FRAGMENT));
  gl.linkProgram(program);
  if (!gl.getProgramParameter(program, gl.LINK_STATUS)) throw new Error(gl.getProgramInfoLog(program) ?? "program failed to link");
  const vao = gl.createVertexArray();
  gl.bindVertexArray(vao);
  const attribute = (at: number, data: ArrayBufferView, size: number, type: number, normalized: boolean): WebGLBuffer => {
    const b = gl.createBuffer() as WebGLBuffer;
    gl.bindBuffer(gl.ARRAY_BUFFER, b);
    gl.bufferData(gl.ARRAY_BUFFER, data, gl.STATIC_DRAW);
    gl.enableVertexAttribArray(at);
    gl.vertexAttribPointer(at, size, type, normalized, 0, 0);
    gl.vertexAttribDivisor(at, 1);
    return b;
  };
  const buffers = [
    attribute(0, scene.rects.subarray(0, scene.count * 4), 4, gl.FLOAT, false),
    attribute(1, scene.colors.subarray(0, scene.count * 4), 4, gl.UNSIGNED_BYTE, true),
    attribute(2, scene.params.subarray(0, scene.count * 2), 2, gl.FLOAT, false),
  ];
  const uCam = gl.getUniformLocation(program, "u_cam");
  const uSize = gl.getUniformLocation(program, "u_size");
  return {
    draw(cam, width, height, ratio) {
      const w = Math.round(width * ratio);
      const h = Math.round(height * ratio);
      if (canvas.width !== w || canvas.height !== h) {
        canvas.width = w;
        canvas.height = h;
      }
      gl.viewport(0, 0, w, h);
      gl.clearColor(0.05, 0.022, 0.037, 1);
      gl.clear(gl.COLOR_BUFFER_BIT);
      gl.useProgram(program);
      gl.bindVertexArray(vao);
      gl.enable(gl.BLEND);
      gl.blendFunc(gl.ONE, gl.ONE_MINUS_SRC_ALPHA);
      gl.uniform3f(uCam, cam.x, cam.y, cam.k * ratio);
      gl.uniform2f(uSize, w, h);
      gl.drawArraysInstanced(gl.TRIANGLE_STRIP, 0, 4, scene.count);
    },
    dispose() {
      for (const b of buffers) gl.deleteBuffer(b);
      gl.deleteVertexArray(vao);
      gl.deleteProgram(program);
    },
  };
}
