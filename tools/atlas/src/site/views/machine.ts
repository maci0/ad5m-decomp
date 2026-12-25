import type { Curiosity, Machine, State, Transition, Variable } from "../../schema";
import { Sim, type Step } from "../../sim";
import { type MachineEntry, SLICE_COLOR, SLICE_LABEL, loadCuriosities, loadDrawing, loadIndex, loadMachine } from "../data";
import { type Child, type IconName, breakable, copyText, h, icon, num, onResize, plural, reducedMotion, repoUrl, s } from "../dom";
import { NotFound, type View, button, iconButton, trail } from "../ui";

export const KIND_TEXT: Record<Machine["kind"], string> = { fsm: "State machine", sequence: "Sequence", dispatcher: "Dispatcher", lifecycle: "Lifecycle", protocol: "Protocol", flags: "Flags" };

type Frame = { state: string; env: Record<string, number>; token: string; steps: Step[]; error?: string };
type Pick = { state: string } | { edge: number } | null;

const byName = (m: Machine): Map<string, Variable> => new Map(m.variables.map((v) => [v.name, v]));
export const valueText = (v: Variable, n: number): string => v.values?.[String(n)] ?? (v.type === "bool" ? (n ? "yes" : "no") : num(n));

/** Link to the cited line, with the file name as text. */
export const cite = (ref: string, revision: string): HTMLElement => h("a", { href: repoUrl(ref, revision), rel: "noopener", class: "ext cite", title: ref }, h("code", {}, breakable(ref.split("/").pop() as string)), "\u2060", icon("out", "opens GitHub"));

export async function machine(params: string[], query: URLSearchParams): Promise<View> {
  const id = params[1] ?? "";
  const index = await loadIndex();
  const entry = index.machines.find((x) => x.id === id);
  if (!entry) throw new NotFound(`There is no machine named "${id}".`);
  const [m, drawing, curios] = await Promise.all([loadMachine(id), loadDrawing(id).catch(() => ""), loadCuriosities().catch((): Curiosity[] => [])]);
  const known = new Map(index.machines.map((x) => [x.id, x]));
  const path: MachineEntry[] = [];
  for (let p = entry.parent ? known.get(entry.parent) : undefined; p && path.length < 6; p = p.parent ? known.get(p.parent) : undefined) path.unshift(p);
  const color = SLICE_COLOR[m.subsystem] ?? "#f2bd4b";
  const bench = m.states.length ? workbench(m, drawing, known, index.revision, query) : null;
  const children = index.machines.filter((x) => x.parent === id);
  const own = curios.filter((c) => c.machine === id || c.machines?.includes(id));
  const node = h(
    "article",
    { class: "page machine", style: `--c:${color}` },
    trail(["Machines", "#/machines"], ...path.map((p): [string, string] => [p.title, `#/m/${p.id}`])),
    h(
      "header",
      { class: "lead" },
      h("h1", {}, m.title),
      h("p", { class: "facts" }, h("span", {}, icon(m.kind as IconName), KIND_TEXT[m.kind]), h("span", {}, SLICE_LABEL[m.subsystem] ?? m.subsystem), m.states.length ? h("span", {}, `${plural(m.states.length, "state")}, ${plural(m.transitions.length, "transition")}`) : null, h("a", { href: `#/graph?at=${id}` }, icon("protocol"), "View in graph")),
      h("p", { class: "intro" }, m.summary),
    ),
    bench?.node,
    children.length ? h("section", { class: "part" }, h("h2", { class: "block-title" }, "Machines inside this one"), h("ul", { class: "machine-list" }, ...children.map(machineRow))) : null,
    m.states.length ? tables(m, known, index.revision) : null,
    m.notes?.length ? h("section", { class: "part" }, h("h2", { class: "block-title" }, "Open questions"), h("ul", { class: "prose-list" }, ...m.notes.map((n) => h("li", {}, n)))) : null,
    m.findings?.length ? h("section", { class: "part" }, h("h2", { class: "block-title" }, "Findings"), h("ul", { class: "prose-list" }, ...m.findings.map((n) => h("li", {}, n)))) : null,
    own.length ? h("section", { class: "part" }, h("h2", { class: "block-title" }, "Curiosities"), h("ul", { class: "prose-list" }, ...own.map((c) => h("li", {}, h("strong", {}, `${c.title}.`), " ", c.text)))) : null,
    h(
      "section",
      { class: "part" },
      h("h2", { class: "block-title" }, "Sources"),
      h(
        "ul",
        { class: "sources" },
        ...m.sources.map((x) =>
          h("li", {}, h("code", {}, breakable(x.function)), h("span", {}, x.va && x.file?.includes("firmwareexe") ? h("a", { href: `#/fn/${x.va}` }, "On the chip") : null, x.file ? cite(x.file, index.revision) : null), h("small", {}, x.basis === "source" ? "code" : "notes")),
        ),
      ),
    ),
  );
  return { title: m.title, node, done: bench?.done };
}

export function machineRow(e: MachineEntry): HTMLElement {
  return h("li", {}, h("a", { href: `#/m/${e.id}`, style: `--c:${SLICE_COLOR[e.subsystem] ?? "#f2bd4b"}` }, icon(e.kind as IconName, KIND_TEXT[e.kind]), h("strong", {}, e.title), h("span", {}, e.summary), e.states ? h("small", {}, plural(e.states, "state")) : null));
}

function tables(m: Machine, known: Map<string, MachineEntry>, revision: string): HTMLElement {
  const label = new Map(m.states.map((x) => [x.id, x.label]));
  const events = new Map(m.events.map((e) => [e.id, e.label]));
  return h(
    "section",
    { class: "part wide" },
    h("h2", { class: "block-title" }, "All transitions"),
    h(
      "div",
      { class: "scroll-x", tabindex: 0, role: "region", "aria-label": "Transitions" },
      h(
        "table",
        // The rows turn into blocks on a phone; the roles keep them a table for screen readers.
        { class: "rows transitions", role: "table", "aria-label": "Transitions" },
        h("thead", { role: "rowgroup" }, h("tr", { role: "row" }, ...["From", "Trigger", "To", "What happens", "Line"].map((t) => h("th", { scope: "col", role: "columnheader" }, t)))),
        h(
          "tbody",
          { role: "rowgroup" },
          ...m.transitions.map((t) =>
            h(
              "tr",
              { role: "row" },
              h("td", { role: "cell" }, t.from === "*" ? "Any state" : label.get(t.from)),
              h("td", { role: "cell" }, t.event ? events.get(t.event) : "Immediately", t.guard ? h("code", { class: "guard" }, `if ${t.guard}`) : null),
              h("td", { role: "cell" }, t.to === "*" ? "Stays" : label.get(t.to)),
              h("td", { role: "cell" }, t.doc ?? "", t.calls?.length ? h("small", {}, "Calls ", h("code", {}, breakable(t.calls.join(", ")))) : null),
              h("td", { role: "cell" }, t.src ? cite(t.src, revision) : null),
            ),
          ),
        ),
      ),
    ),
    h("h2", { class: "block-title" }, "What the states mean"),
    h("dl", { class: "terms" }, ...m.states.flatMap((x) => [h("dt", {}, x.label, x.value ? h("code", {}, ` ${x.value}`) : null), h("dd", {}, x.doc ?? "", x.machine && known.has(x.machine) ? h("span", {}, " ", h("a", { href: `#/m/${x.machine}` }, `Opens: ${known.get(x.machine)?.title}`)) : null)])),
  );
}

// ---------- diagram and simulator ----------

function workbench(m: Machine, drawing: string, known: Map<string, MachineEntry>, revision: string, query: URLSearchParams): { node: HTMLElement; done: () => void } {
  const sim = new Sim(m);
  const vars = byName(m);
  const states = new Map(m.states.map((x) => [x.id, x]));
  const events = new Map(m.events.map((e) => [e.id, e]));
  const label = (id: string): string => (id === "*" ? "any state" : (states.get(id)?.label ?? id));
  let frames: Frame[] = [];
  let at = 0;
  let pick: Pick = null;
  let timer = 0;
  let changed = new Set<string>();

  const after = (state: string): string[] => m.transitions.filter((t) => t.from === state).map((t) => t.to);
  const snapshot = (token: string, steps: Step[] = [], error?: string): Frame => ({ state: sim.state, env: { ...sim.env }, token, steps, error });
  const restore = (): void => {
    sim.state = frames[at].state;
    sim.env = { ...frames[at].env };
  };
  const push = (f: Frame): void => {
    frames = [...frames.slice(0, at + 1), f].slice(-400);
    at = frames.length - 1;
  };

  // ---------- actions ----------

  const fire = (event: string | undefined): boolean => {
    const before = { ...sim.env };
    const r = sim.fire(event);
    if (!r.steps.length && !r.error) return false;
    changed = new Set(Object.keys(sim.env).filter((k) => sim.env[k] !== before[k]));
    push(snapshot(event ?? "-", r.steps, r.error));
    pick = null;
    update(true);
    return r.steps.length > 0;
  };
  const setInput = (name: string, value: number): void => {
    const v = vars.get(name);
    if (!v || !Number.isFinite(value)) return;
    const n = Math.min(v.max ?? 2147483647, Math.max(v.min ?? -2147483648, Math.trunc(value)));
    if (sim.env[name] === n) return;
    sim.env[name] = n;
    changed = new Set([name]);
    const last = frames[at];
    // Several changes of one input in a row count as one step.
    if (at > 0 && last.token.startsWith(`${name}:`) && at === frames.length - 1) frames[at] = snapshot(`${name}:${n}`);
    else push(snapshot(`${name}:${n}`));
    update();
  };
  const go = (to: number): void => {
    stop();
    at = Math.min(frames.length - 1, Math.max(0, to));
    restore();
    changed = new Set();
    pick = null;
    update(true);
  };
  const reset = (): void => {
    stop();
    sim.reset();
    frames = [snapshot("")];
    at = 0;
    pick = null;
    changed = new Set();
    update(true);
  };
  const stop = (): void => {
    clearInterval(timer);
    timer = 0;
    play.replaceChildren(icon("play"), "Run");
    play.setAttribute("aria-pressed", "false");
  };
  const auto = (): void => {
    const ready = sim.availableEvents().filter((e) => e.enabled);
    if (sim.enabled(undefined) >= 0) fire(undefined);
    else if (ready.length) fire(ready[Math.floor(Math.random() * ready.length)].id);
    else stop();
  };

  // ---------- diagram ----------

  const canvas = h("div", { class: "diagram", tabindex: 0, role: "group", "aria-label": `Diagram of ${m.title}. Arrow keys pan, plus and minus zoom.` });
  const pan = diagram(canvas, drawing, label, (p) => {
    pick = p;
    update();
  }, (child) => {
    if (known.has(child)) location.hash = `#/m/${child}`;
  });

  // ---------- panel ----------

  const now = h("section", { class: "now", "aria-live": "polite" });
  const eventBox = h("div", { class: "events live-only" });
  const varBox = h("div", { class: "vars" });
  const wave = h("div", { class: "wave", tabindex: 0, role: "group", "aria-label": "Timing diagram of the run" });
  const log = h("ol", { class: "log" });
  const back = iconButton("Step back (Backspace)", "undo", () => go(at - 1));
  const play = button("Run", "play", () => {
    if (timer) {
      stop();
      return;
    }
    play.replaceChildren(icon("pause"), "Pause");
    play.setAttribute("aria-pressed", "true");
    timer = window.setInterval(auto, 850);
    auto();
  });
  play.title = "Fire a random possible event about once a second";
  const panel = h(
    "aside",
    { class: "panel", "aria-label": "Simulator" },
    now,
    h("div", { class: "drive" }, back, play, iconButton("Start over", "reset", reset), button("Copy link", "link", () => void copyText(location.href, "Link to this run copied."))),
    h("h2", { class: "live-only" }, "Events"),
    eventBox,
    m.variables.length ? h("h2", {}, "Variables") : null,
    varBox,
  );

  const describe = (): Child[] => {
    if (pick && "edge" in pick) {
      const t = m.transitions[pick.edge];
      return [
        h("h2", {}, t.to === "*" ? `${label(t.from)}: stays` : `${label(t.from)} to ${label(t.to)}`),
        h("p", {}, t.doc ?? ""),
        h("p", { class: "why" }, t.event ? `On "${events.get(t.event)?.label ?? t.event}"` : "Follows immediately", t.guard ? h("code", {}, `if ${t.guard}`) : null, ...(t.actions ?? []).map((a) => h("code", {}, a))),
        t.src ? h("p", {}, cite(t.src, revision)) : null,
      ];
    }
    const id = pick ? pick.state : sim.state;
    const x = states.get(id) as State;
    return [
      h("h2", {}, pick && id !== sim.state ? x.label : h("span", { class: "live" }, x.label), x.value ? h("code", {}, x.value) : null),
      h("p", {}, x.doc ?? ""),
      x.machine && known.has(x.machine) ? h("p", {}, h("a", { href: `#/m/${x.machine}` }, `Open ${known.get(x.machine)?.title}`)) : null,
      pick && id !== sim.state
        ? h("p", {}, button("Continue from here", "right", () => {
            sim.state = id;
            push(snapshot(`@${id}`));
            pick = null;
            update();
          }))
        : null,
    ];
  };

  const order = m.events.map((e) => e.id);
  const eventButtons = new Map(
    m.events.map((e, i) => [
      e.id,
      h("button", { type: "button", class: "event", title: e.doc ?? "", "aria-keyshortcuts": i < 9 ? String(i + 1) : undefined, onclick: () => { stop(); fire(e.id); } }, i < 9 ? h("kbd", { "aria-hidden": "true" }, String(i + 1)) : h("span"), h("span", {}, e.label), " ", h("small", {})),
    ]),
  );
  const autoButton = h("button", { type: "button", class: "event auto", hidden: true, onclick: () => fire(undefined) }, icon("right"), h("span", {}, "Continue"), h("small", {}, "follows immediately"));
  eventBox.append(autoButton, ...eventButtons.values());
  if (!m.events.length) eventBox.append(h("p", { class: "note" }, "This machine has no outside events. Each step follows the one before it."));

  const readouts = new Map<string, (n: number) => void>();
  for (const v of m.variables) {
    const cell = h("div", { class: "var", title: v.doc ?? "" }, h("code", {}, breakable(v.name)));
    if (v.role === "input") {
      if (v.type === "bool") {
        const box = h("input", { type: "checkbox", "aria-label": v.name });
        box.addEventListener("change", () => setInput(v.name, box.checked ? 1 : 0));
        const text = h("span");
        cell.append(h("label", { class: "switch" }, box, h("i", { "aria-hidden": "true" }), text));
        readouts.set(v.name, (n) => {
          box.checked = n !== 0;
          text.textContent = valueText(v, n);
        });
      } else if (v.values) {
        const el = h("select", { "aria-label": v.name }, ...Object.entries(v.values).map(([k, t]) => h("option", { value: k }, t)));
        el.addEventListener("change", () => setInput(v.name, Number(el.value)));
        cell.append(h("span", { class: "select" }, el, icon("chevron")));
        readouts.set(v.name, (n) => {
          el.value = String(n);
        });
      } else {
        const el = h("input", { type: "number", "aria-label": v.name, min: v.min, max: v.max, step: 1 });
        el.addEventListener("change", () => setInput(v.name, Number(el.value)));
        cell.append(h("span", { class: "stepper" }, iconButton(`Decrease ${v.name}`, "minus", () => setInput(v.name, sim.env[v.name] - 1)), el, iconButton(`Increase ${v.name}`, "plus", () => setInput(v.name, sim.env[v.name] + 1))));
        readouts.set(v.name, (n) => {
          el.value = String(n);
        });
      }
      cell.classList.add("input");
    } else {
      // An output speaks up on every change; the panel above already says what happened.
      const out = h("output", { "aria-live": "off" });
      cell.append(out);
      readouts.set(v.name, (n) => {
        out.textContent = valueText(v, n);
      });
    }
    cell.append(h("p", {}, v.doc ?? ""));
    cell.dataset.name = v.name;
    varBox.append(cell);
  }

  const tokenText = (f: Frame): string => {
    if (!f.token) return "Start";
    if (f.token === "-") return "Continue";
    if (f.token.startsWith("@")) return "Jump";
    const [name, value] = f.token.split(":");
    if (value !== undefined) return `${name} = ${valueText(vars.get(name) as Variable, Number(value))}`;
    return events.get(f.token)?.label ?? f.token;
  };

  const update = (follow = false): void => {
    const f = frames[at];
    // A screen reader speaks this panel when it changes, so it is only written when it says something new.
    const says = h("div", {}, ...describe(), f.error ? h("p", { class: "error" }, f.error) : null);
    if (says.innerHTML !== now.innerHTML) now.replaceChildren(...says.childNodes);
    const available = new Map(sim.availableEvents().map((e) => [e.id, e.enabled]));
    for (const [id, b] of eventButtons) {
      const state = available.get(id);
      b.disabled = !state;
      (b.lastElementChild as HTMLElement).textContent = state ? label(m.transitions[sim.enabled(id)].to === "*" ? sim.state : m.transitions[sim.enabled(id)].to) : state === false ? "condition not met" : "not in this state";
    }
    autoButton.hidden = sim.enabled(undefined) < 0;
    for (const [name, set] of readouts) set(sim.env[name]);
    for (const el of varBox.children) el.classList.toggle("changed", changed.has((el as HTMLElement).dataset.name ?? ""));
    back.disabled = at === 0;
    const seen = new Set(frames.slice(0, at + 1).flatMap((x) => [x.state, ...x.steps.map((y) => y.from)]));
    const can = new Set<number>();
    for (const e of [undefined, ...order]) {
      const i = sim.enabled(e);
      if (i >= 0) can.add(i);
    }
    pan.mark(sim.state, seen, can, new Set(sim.blocked()), new Set(f.steps.map((x) => x.index)), pick);
    if (follow) pan.follow(sim.state, after(sim.state));
    drawWave(wave, m, frames, at, label, tokenText, go);
    log.replaceChildren(
      ...frames
        .slice(1, at + 1)
        .reverse()
        .slice(0, 60)
        .map((x, i) =>
          h(
            "li",
            {},
            h("span", { class: "n" }, String(at - i)),
            h("div", {}, h("strong", {}, tokenText(x)), ...x.steps.map((y) => stepLine(y.transition, y, label, revision)), x.error ? h("p", { class: "error" }, x.error) : null),
          ),
        ),
    );
    logBox.hidden = at === 0;
    share();
  };

  const share = (): void => {
    const run = frames.slice(1, at + 1).map((x) => x.token).join(".");
    const parts = [run && `run=${encodeURIComponent(run).replace(/%3A/g, ":").replace(/%40/g, "@")}`, pick && "state" in pick && `state=${pick.state}`].filter(Boolean);
    history.replaceState(null, "", `#/m/${m.id}${parts.length ? `?${parts.join("&")}` : ""}`);
  };

  const logBox = h("section", { class: "logbox" }, h("h2", {}, "History"), log);
  const node = h("section", { class: "bench", "aria-label": "Interactive diagram" }, canvas, panel, wave, logBox);

  // ---------- start: replay a shared run ----------

  frames = [snapshot("")];
  for (const token of (query.get("run") ?? "").split(".").filter(Boolean).slice(0, 400)) {
    if (token.startsWith("@") && states.has(token.slice(1))) {
      sim.state = token.slice(1);
      push(snapshot(token));
    } else if (token.includes(":")) {
      const [name, value] = token.split(":");
      if (!vars.has(name) || !/^-?\d+$/.test(value)) continue;
      sim.env[name] = Number(value) | 0;
      push(snapshot(token));
    } else if (token === "-" || events.has(token)) {
      const r = sim.fire(token === "-" ? undefined : token);
      if (r.steps.length) push(snapshot(token, r.steps, r.error));
    }
  }
  const keys = (ev: KeyboardEvent): void => {
    const t = ev.target as HTMLElement;
    if (ev.ctrlKey || ev.metaKey || ev.altKey || /^(INPUT|SELECT|TEXTAREA)$/.test(t.tagName) || document.querySelector("dialog[open]")) return;
    if (/^[1-9]$/.test(ev.key) && order[Number(ev.key) - 1]) {
      stop();
      if (sim.enabled(order[Number(ev.key) - 1]) >= 0) fire(order[Number(ev.key) - 1]);
    } else if (ev.key === "Backspace") go(at - 1);
    else return;
    ev.preventDefault();
  };
  document.addEventListener("keydown", keys);
  // A link can point to a state, or to an event: then the first transition that answers it is shown.
  const wanted = query.get("state") ?? "";
  const edge = m.transitions.findIndex((t) => t.event && t.event === query.get("event"));
  if (states.has(wanted) && wanted !== sim.state) pick = { state: wanted };
  else if (edge >= 0) pick = { edge };
  requestAnimationFrame(() => {
    const first = pick ? ("state" in pick ? pick.state : m.transitions[pick.edge].from) : sim.state;
    pan.open(first, after(first));
    update();
    if (pick) canvas.scrollIntoView({ block: "center" });
  });
  return {
    node,
    done: () => {
      clearInterval(timer);
      document.removeEventListener("keydown", keys);
      pan.done();
    },
  };
}

function stepLine(t: Transition, step: Step, label: (id: string) => string, revision: string): HTMLElement {
  return h(
    "p",
    {},
    h("span", { class: "hop" }, step.from === step.to ? `${label(step.from)}: stays. ` : `${label(step.from)} to ${label(step.to)}. `),
    t.doc ?? "",
    t.calls?.length ? h("span", { class: "calls" }, " Calls ", h("code", {}, breakable(t.calls.join(", "))), ".") : null,
    t.returns ? h("span", {}, " Returns ", h("code", {}, t.returns), ".") : null,
    t.src ? h("span", {}, " ", cite(t.src, revision)) : null,
  );
}

type Box = { x: number; y: number; w: number; h: number };
type Pan = {
  /** `next` lists the states that can follow: the view shows them too where it can. */
  open: (state: string, next: string[]) => void;
  follow: (state: string, next: string[]) => void;
  mark: (now: string, seen: Set<string>, can: Set<number>, blocked: Set<number>, took: Set<number>, pick: Pick) => void;
  done: () => void;
};

/** Puts the generated drawing on the page and adds pan, zoom and selection. */
function diagram(canvas: HTMLElement, drawing: string, label: (id: string) => string, onpick: (p: Pick) => void, onopen: (child: string) => void): Pan {
  const none: Pan = { open: () => {}, follow: () => {}, mark: () => {}, done: () => {} };
  const doc = new DOMParser().parseFromString(drawing, "image/svg+xml");
  if (!drawing || doc.querySelector("parsererror")) {
    canvas.append(h("p", { class: "note" }, "The drawing could not be loaded. The simulator and the table below still work."));
    return none;
  }
  const svg = document.importNode(doc.documentElement, true) as unknown as SVGSVGElement;
  svg.querySelector("style")?.remove();
  svg.querySelector(".fa-header")?.remove();
  svg.querySelector(".fa-bg")?.remove();
  for (const a of ["width", "height", "aria-labelledby", "role"]) svg.removeAttribute(a);
  svg.setAttribute("aria-hidden", "false");
  const [bx, by, bw, bh] = (svg.getAttribute("data-body") ?? "0 0 100 100").split(" ").map(Number);
  const home: Box = { x: bx, y: by, w: bw, h: bh };
  let view: Box = { ...home };
  let goal: Box = { ...home };
  let frame = 0;
  canvas.append(svg);
  // Self transitions are written inside the box of their state, which turns light when it is the current one.
  let owner: string | null = null;
  const stays: { el: Element; owner: string | null }[] = [];
  for (const el of svg.querySelectorAll(".fa-state, .fa-stay")) {
    if (el.classList.contains("fa-stay")) stays.push({ el, owner });
    else owner = el.getAttribute("data-state");
  }
  const apply = (): void => svg.setAttribute("viewBox", `${view.x} ${view.y} ${view.w} ${view.h}`);
  const tick = (): void => {
    frame = 0;
    const f = reducedMotion() ? 1 : 0.24;
    let rest = 0;
    for (const k of ["x", "y", "w", "h"] as const) {
      view[k] += (goal[k] - view[k]) * f;
      rest = Math.max(rest, Math.abs(goal[k] - view[k]));
    }
    if (rest < 0.4) view = { ...goal };
    else frame = requestAnimationFrame(tick);
    apply();
  };
  const ease = (): void => {
    if (!frame) frame = requestAnimationFrame(tick);
  };
  const scaleOf = (b: Box): number => canvas.clientWidth / b.w;
  const boxAt = (k: number, cx: number, cy: number): Box => ({ x: cx - canvas.clientWidth / k / 2, y: cy - canvas.clientHeight / k / 2, w: canvas.clientWidth / k, h: canvas.clientHeight / k });
  const fitScale = (): number => Math.min(1.35, (canvas.clientWidth - 24) / home.w, (canvas.clientHeight - 24) / home.h);
  const fit = (): void => {
    goal = boxAt(fitScale(), home.x + home.w / 2, home.y + home.h / 2);
    ease();
  };
  const zoom = (f: number, px = 0.5, py = 0.5): void => {
    const k = Math.min(3, Math.max(Math.min(fitScale(), 0.5), scaleOf(goal) * f));
    const w = canvas.clientWidth / k;
    const hh = canvas.clientHeight / k;
    goal = { x: goal.x + (goal.w - w) * px, y: goal.y + (goal.h - hh) * py, w, h: hh };
    ease();
  };
  const group = (id: string): SVGGraphicsElement | null => svg.querySelector(`.fa-state[data-state="${CSS.escape(id)}"]`);
  const boxOf = (g: SVGGraphicsElement): Box => {
    const b = g.getBBox();
    const t = (svg.querySelector(".fa-body") as SVGGElement).transform.baseVal.consolidate()?.matrix;
    return { x: b.x + (t?.e ?? 0), y: b.y + (t?.f ?? 0), w: b.width, h: b.height };
  };
  /** The view at scale k that holds a state and, beside it, the most states. The next ones count more. */
  const around = (id: string, next: string[], k: number): Box | null => {
    const g = group(id);
    if (!g) return null;
    const own = boxOf(g);
    const w = canvas.clientWidth / k;
    const hh = canvas.clientHeight / k;
    const clamp = (v: number, from: number, size: number, span: number): number => (size <= span ? from + (size - span) / 2 : Math.min(Math.max(v, from), from + size - span));
    const y = clamp(own.y + own.h / 2 - hh / 2, home.y, home.h, hh);
    const gap = 14 / k;
    const row = [...svg.querySelectorAll<SVGGraphicsElement>(".fa-state")]
      .map((el) => ({ ...boxOf(el), worth: el === g ? 0 : next.includes(el.getAttribute("data-state") as string) ? 4 : 1 }))
      .filter((b) => b.y >= y && b.y + b.h <= y + hh);
    let best = clamp(own.x + own.w / 2 - w / 2, home.x, home.w, w);
    let most = -1;
    for (const at of [best, ...row.flatMap((b) => [b.x - gap, b.x + b.w + gap - w])]) {
      const x = clamp(at, home.x, home.w, w);
      const inside = row.filter((b) => b.x >= x && b.x + b.w <= x + w);
      const worth = inside.reduce((a, b) => a + b.worth, 0);
      if (worth <= most || own.x < x || own.x + own.w > x + w) continue;
      most = worth;
      const from = Math.min(own.x, ...inside.map((b) => b.x));
      const to = Math.max(own.x + own.w, ...inside.map((b) => b.x + b.w));
      best = clamp((from + to - w) / 2, home.x, home.w, w);
    }
    return { x: best, y, w, h: hh };
  };

  canvas.addEventListener(
    "wheel",
    (ev) => {
      // The page scrolls until the reader has taken hold of the diagram.
      if (!ev.ctrlKey && document.activeElement !== canvas) return;
      ev.preventDefault();
      const r = canvas.getBoundingClientRect();
      zoom(Math.exp(-Math.max(-120, Math.min(120, ev.deltaY)) * 0.003), (ev.clientX - r.left) / r.width, (ev.clientY - r.top) / r.height);
    },
    { passive: false },
  );
  const fingers = new Map<number, { x: number; y: number }>();
  let grip: { x: number; y: number; moved: boolean; box: Box; pinch: number } | null = null;
  const mid = (): { x: number; y: number; d: number } => {
    const [a, b] = [...fingers.values()];
    return b ? { x: (a.x + b.x) / 2, y: (a.y + b.y) / 2, d: Math.hypot(a.x - b.x, a.y - b.y) } : { ...a, d: 0 };
  };
  canvas.addEventListener("pointerdown", (ev) => {
    if (ev.button > 0 || (ev.target as Element).closest("button")) return;
    fingers.set(ev.pointerId, { x: ev.clientX, y: ev.clientY });
    const p = mid();
    grip = { x: p.x, y: p.y, moved: fingers.size > 1, box: { ...goal }, pinch: p.d };
  });
  canvas.addEventListener("pointermove", (ev) => {
    const f = fingers.get(ev.pointerId);
    if (!f || !grip) return;
    f.x = ev.clientX;
    f.y = ev.clientY;
    const p = mid();
    if (!grip.moved && Math.hypot(p.x - grip.x, p.y - grip.y) < 4) return;
    if (!grip.moved) canvas.setPointerCapture(ev.pointerId);
    grip.moved = true;
    canvas.classList.add("dragging");
    const r = canvas.getBoundingClientRect();
    const k0 = r.width / grip.box.w;
    const k = Math.min(3, Math.max(0.2, k0 * (grip.pinch && p.d ? p.d / grip.pinch : 1)));
    const ux = grip.box.x + (grip.x - r.left) / k0;
    const uy = grip.box.y + (grip.y - r.top) / k0;
    goal = { x: ux - (p.x - r.left) / k, y: uy - (p.y - r.top) / k, w: r.width / k, h: r.height / k };
    view = { ...goal };
    apply();
  });
  const release = (ev: PointerEvent): void => {
    if (!fingers.delete(ev.pointerId) || fingers.size) return;
    const was = grip;
    grip = null;
    canvas.classList.remove("dragging");
    if (!was || was.moved || ev.type === "pointercancel") return;
    const t = document.elementFromPoint(ev.clientX, ev.clientY);
    const edge = t?.closest(".fa-edge[data-edge]");
    const state = t?.closest(".fa-state");
    if (edge) onpick({ edge: Number(edge.getAttribute("data-edge")) });
    else if (state) onpick({ state: state.getAttribute("data-state") as string });
    else onpick(null);
  };
  canvas.addEventListener("pointerup", release);
  canvas.addEventListener("pointercancel", release);
  canvas.addEventListener("dblclick", (ev) => {
    const child = (ev.target as Element).closest(".fa-state")?.getAttribute("data-child");
    if (child) onopen(child);
  });
  canvas.addEventListener("keydown", (ev) => {
    const dir: Record<string, [number, number]> = { ArrowLeft: [-1, 0], ArrowRight: [1, 0], ArrowUp: [0, -1], ArrowDown: [0, 1] };
    const d = dir[ev.key];
    if (d) {
      goal = { ...goal, x: goal.x + d[0] * goal.w * 0.15, y: goal.y + d[1] * goal.h * 0.15 };
      ease();
    } else if (ev.key === "+" || ev.key === "=") zoom(1.25);
    else if (ev.key === "-") zoom(0.8);
    else if (ev.key === "0") fit();
    else return;
    ev.preventDefault();
  });
  for (const g of svg.querySelectorAll<SVGGElement>(".fa-state")) {
    const id = g.getAttribute("data-state") as string;
    g.setAttribute("tabindex", "0");
    g.setAttribute("role", "button");
    g.setAttribute("aria-label", `State ${label(id)}`);
    g.addEventListener("keydown", (ev) => {
      if (ev.key !== "Enter" && ev.key !== " ") return;
      ev.preventDefault();
      onpick({ state: id });
    });
  }
  canvas.append(
    h(
      "ul",
      { class: "diagram-key", "aria-label": "Lines in the diagram" },
      ...(["can", "blocked", "took"] as const).map((k) => h("li", {}, s("svg", { class: "icon", viewBox: "0 0 26 8", "aria-hidden": "true" }, s("g", { class: `fa-edge ${k}` }, s("path", { class: "fa-line", d: "M0,4 H26" }))), { can: "Possible now", blocked: "Condition not met", took: "Taken in the last step" }[k])),
    ),
  );
  canvas.append(h("div", { class: "diagram-tools" }, iconButton("Zoom in", "plus", () => zoom(1.3)), iconButton("Zoom out", "minus", () => zoom(1 / 1.3)), iconButton("Show the whole diagram", "fit", fit)));
  const watch = onResize(() => {
    const k = scaleOf(goal);
    if (canvas.clientWidth && Number.isFinite(k)) {
      goal = boxAt(view.w === home.w ? fitScale() : canvas.clientWidth / goal.w, goal.x + goal.w / 2, goal.y + goal.h / 2);
      view = { ...goal };
      apply();
    }
  });
  // Paper gets the whole drawing, whatever part is on the screen.
  canvas.style.setProperty("--ratio", String(home.w / home.h));
  const onPrint = (): void => svg.setAttribute("viewBox", `${home.x} ${home.y} ${home.w} ${home.h}`);
  addEventListener("beforeprint", onPrint);
  addEventListener("afterprint", apply);
  return {
    open: (state, next) => {
      // A drawing too large to read as a whole opens at reading size on its current state.
      const k = fitScale();
      goal = (k < 0.8 && around(state, next, Math.max(0.92, k))) || boxAt(k, home.x + home.w / 2, home.y + home.h / 2);
      view = { ...goal };
      apply();
      watch.observe(canvas);
    },
    follow: (id, next) => {
      const g = group(id);
      if (!g) return;
      const b = boxOf(g);
      const gap = 14 / scaleOf(goal);
      if (b.x >= goal.x + gap && b.x + b.w <= goal.x + goal.w - gap && b.y >= goal.y + gap && b.y + b.h <= goal.y + goal.h - gap) return;
      goal = around(id, next, scaleOf(goal)) ?? goal;
      ease();
    },
    mark: (now, seen, can, blocked, took, pick) => {
      for (const g of svg.querySelectorAll(".fa-state")) {
        const id = g.getAttribute("data-state") as string;
        g.classList.toggle("now", id === now);
        g.classList.toggle("seen", seen.has(id) && id !== now);
        g.classList.toggle("sel", !!pick && "state" in pick && pick.state === id);
        g.setAttribute("aria-current", String(id === now));
      }
      for (const s of stays) s.el.classList.toggle("held", s.owner === now);
      for (const g of svg.querySelectorAll(".fa-edge[data-edge]")) {
        const i = Number(g.getAttribute("data-edge"));
        g.classList.toggle("can", can.has(i));
        g.classList.toggle("blocked", blocked.has(i));
        g.classList.toggle("took", took.has(i));
        g.classList.toggle("sel", !!pick && "edge" in pick && pick.edge === i);
      }
    },
    done: () => {
      cancelAnimationFrame(frame);
      watch.disconnect();
      removeEventListener("beforeprint", onPrint);
      removeEventListener("afterprint", apply);
    },
  };
}

/** The run as a logic analyzer shows it: the state as a bus, flags as levels, numbers as buses. */
function drawWave(box: HTMLElement, m: Machine, frames: Frame[], at: number, label: (id: string) => string, token: (f: Frame) => string, go: (i: number) => void): void {
  const COL = 118;
  const ROW = 30;
  const HEAD = 34;
  const from = Math.max(0, frames.length - 80);
  const shown = frames.slice(from);
  const lines = [null, ...m.variables];
  const W = Math.max(shown.length * COL, 10);
  const H = HEAD + lines.length * ROW + 8;
  const svg = s("svg", { width: W, height: H, viewBox: `0 0 ${W} ${H}`, class: "wave-svg" });
  shown.forEach((f, i) => {
    const x = i * COL;
    const on = from + i === at;
    const g = s("g", { class: `tick${on ? " on" : ""}${from + i > at ? " ahead" : ""}`, tabindex: 0, role: "button", "aria-label": `Step ${from + i}: ${token(f)}, then ${label(f.state)}` });
    g.append(s("rect", { class: "col", x, y: 0, width: COL, height: H }), s("line", { x1: x + 0.5, x2: x + 0.5, y1: 22, y2: H }));
    const text = token(f);
    g.append(s("text", { x: x + 7, y: 16 }, text.length > 17 ? `${text.slice(0, 16)}…` : text));
    const pickIt = (): void => go(from + i);
    g.addEventListener("click", pickIt);
    g.addEventListener("keydown", (ev) => {
      if (ev.key !== "Enter" && ev.key !== " ") return;
      ev.preventDefault();
      pickIt();
    });
    svg.append(g);
  });
  lines.forEach((v, r) => {
    const top = HEAD + r * ROW + 5;
    const low = top + ROW - 11;
    const value = (f: Frame): string | number => (v ? f.env[v.name] : f.state);
    if (v?.type === "bool") {
      let d = "";
      shown.forEach((f, i) => {
        const y = value(f) ? top + 1 : low - 1;
        const x = i * COL;
        d += i ? ` L${x + 4},${y} H${x + COL}` : `M0,${y} H${COL}`;
      });
      svg.append(s("path", { class: "level", d }));
      return;
    }
    let i = 0;
    while (i < shown.length) {
      let j = i;
      while (j + 1 < shown.length && value(shown[j + 1]) === value(shown[i])) j++;
      const a = i * COL + (i ? 1 : -8);
      const b = (j + 1) * COL + (j === shown.length - 1 ? 8 : 1);
      const my = (top + low) / 2;
      const room = Math.floor((b - a - 18) / 7);
      const text = v ? valueText(v, shown[i].env[v.name]) : label(shown[i].state);
      svg.append(
        s("path", { class: v ? "bus" : "bus state", d: `M${a},${my} L${a + 5},${top} H${b - 5} L${b},${my} L${b - 5},${low} H${a + 5} Z` }),
        s("text", { class: "bus-text", x: Math.max(a, 0) + 11, y: my + 4 }, text.length > room ? `${text.slice(0, Math.max(1, room - 1))}…` : text),
      );
      i = j + 1;
    }
  });
  const x = (at - from + 1) * COL - 1;
  if (at >= from) svg.append(s("path", { class: "head", d: `M${x},0 V${H} M${x - 6},0 H${x + 6} L${x},7 Z` }));
  const names = h("div", { class: "wave-names", style: `padding-top:${HEAD}px` }, ...lines.map((v) => h("span", { title: v?.doc ?? "" }, v ? v.name : "state")));
  const view = h("div", { class: "wave-scroll" }, svg);
  box.replaceChildren(names, view);
  view.scrollLeft = Math.max(0, x - view.clientWidth + COL * 0.7);
}
