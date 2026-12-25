import { type Firmware, GROUP_COLOR, STATUS_TEXT, bareName, isMatched, loadFirmware } from "../data";
import { h, hex, num } from "../dom";
import { type Column, NARROW, RowTable, countText } from "../table";
import { type View, empty, field, lead, select, statusTag, swatch } from "../ui";

const text = (a: string, b: string): number => (a < b ? -1 : a > b ? 1 : 0);

function columns(fw: Firmware): Column<number>[] {
  const cls = (i: number): string => (fw.cls[i] >= 0 ? fw.classes[fw.cls[i]] : "");
  const unit = (i: number): string => (fw.unit[i] >= 0 ? fw.units[fw.unit[i]] : "");
  const module = (i: number): string => fw.modules[fw.module[i]].label;
  return [
    { id: "va", title: "Address", width: "116px", from: 620, cell: (i) => h("code", {}, hex(fw.va[i])), compare: (a, b) => fw.va[a] - fw.va[b] },
    { id: "name", title: "Name", width: "minmax(0, 3fr)", cell: (i) => h("span", { class: "name" }, h("code", { title: fw.name[i] }, bareName(fw.name[i])), h("small", { class: "under" }, statusTag(fw.status[i]))), compare: (a, b) => text(fw.lower[a], fw.lower[b]) },
    { id: "size", title: "Bytes", width: "78px", numeric: true, cell: (i) => num(fw.size[i]), compare: (a, b) => fw.size[a] - fw.size[b] },
    { id: "status", title: "Status", width: "124px", from: NARROW, cell: (i) => statusTag(fw.status[i]), compare: (a, b) => fw.status[a] - fw.status[b] },
    { id: "module", title: "Block", width: "minmax(0, 1.5fr)", from: 820, cell: (i) => h("span", { class: "with-swatch" }, swatch(GROUP_COLOR[fw.modules[fw.module[i]].group]), h("span", { title: module(i) }, module(i))), compare: (a, b) => text(module(a), module(b)) },
    { id: "class", title: "Class", width: "minmax(0, 1.4fr)", from: 1120, cell: (i) => h("code", {}, cls(i)), compare: (a, b) => text(cls(a), cls(b)) },
    { id: "unit", title: "Original file", width: "minmax(0, 1fr)", from: 1280, cell: (i) => h("code", {}, unit(i)), compare: (a, b) => text(unit(a), unit(b)) },
  ];
}

export async function functions(_params: string[], query: URLSearchParams): Promise<View> {
  const fw = await loadFirmware();
  const cols = columns(fw);
  const state = { q: query.get("q") ?? "", status: query.get("status") ?? "all", block: query.get("block") ?? "all", sort: { id: query.get("sort") ?? "size", down: query.has("sort") ? query.get("order") === "down" : true } };
  if (!cols.some((c) => c.id === state.sort.id)) state.sort = { id: "size", down: true };
  const count = h("p", { class: "count", role: "status" });
  const none = h("div", { hidden: true }, empty("No function matches", "Check the spelling, or remove the status and block filters.", h("button", { type: "button", class: "btn", onclick: () => clear() }, "Remove filters")));
  const table = new RowTable<number>("Functions of firmwareExe", cols, (i) => `#/fn/${hex(fw.va[i])}`, state.sort, (s) => {
    state.sort = s;
    table.setSort(s);
    apply();
  });
  const input = h("input", { type: "search", placeholder: "Name, class or address", spellcheck: "false", value: state.q });
  const byLabel = [...fw.modules].sort((a, b) => a.label.localeCompare(b.label));
  const status = select("Status", [["all", "Any status"], ["matched", "Matched"], ["exact", STATUS_TEXT[0]], ["reloc", STATUS_TEXT[1]], ["unmatched", "Not matched yet"]], state.status, (v) => {
    state.status = v;
    apply();
  });
  const block = select("Block", [["all", "Any block"], ...byLabel.map((m): [string, string] => [m.id, m.label])], state.block, (v) => {
    state.block = v;
    apply();
  });
  const clear = (): void => {
    state.q = "";
    state.status = "all";
    state.block = "all";
    input.value = "";
    for (const el of [status, block]) (el.firstChild as HTMLSelectElement).value = "all";
    apply();
  };
  const apply = (): void => {
    const words = state.q.toLowerCase().split(/\s+/).filter(Boolean);
    const only = fw.modules.findIndex((m) => m.id === state.block);
    const va = words.length === 1 && /^0x[0-9a-f]{2,8}$/.test(words[0]) ? Number.parseInt(words[0], 16) : -1;
    const rows: number[] = [];
    for (let i = 0; i < fw.count; i++) {
      const s = fw.status[i];
      if (only >= 0 && fw.module[i] !== only) continue;
      if (state.status === "matched" ? !isMatched(s) : state.status === "unmatched" ? isMatched(s) : state.status === "exact" ? s !== 0 : state.status === "reloc" ? s !== 1 : false) continue;
      if (va >= 0) {
        if (va < fw.va[i] || va >= fw.va[i] + fw.size[i]) continue;
      } else if (!words.every((w) => fw.lower[i].includes(w))) continue;
      rows.push(i);
    }
    const compare = cols.find((c) => c.id === state.sort.id)?.compare;
    if (compare && !(state.sort.id === "va" && !state.sort.down)) rows.sort((a, b) => (state.sort.down ? -compare(a, b) : compare(a, b)) || a - b);
    table.set(rows);
    none.hidden = rows.length > 0;
    table.el.hidden = !rows.length;
    let bytes = 0;
    for (const i of rows) bytes += fw.size[i];
    count.textContent = `${countText(rows.length, fw.count, "functions")}, ${num(bytes)} bytes`;
    const q = new URLSearchParams();
    if (state.q) q.set("q", state.q);
    if (state.status !== "all") q.set("status", state.status);
    if (state.block !== "all") q.set("block", state.block);
    if (state.sort.id !== "size" || !state.sort.down) {
      q.set("sort", state.sort.id);
      if (state.sort.down) q.set("order", "down");
    }
    history.replaceState(null, "", `#/functions${q.size ? `?${q}` : ""}`);
  };
  let wait = 0;
  input.addEventListener("input", () => {
    clearTimeout(wait);
    wait = window.setTimeout(() => {
      state.q = input.value.trim();
      apply();
    }, 90);
  });
  apply();
  return {
    title: "Functions",
    node: h(
      "div",
      { class: "page table-page" },
      lead("Functions", `A match is exact or relocated. In an exact match, every byte is identical. A relocated match has the same instructions, but addresses are not compared, so a call target or text can still differ. The other ${num(fw.count - fw.total.matched)} functions have no matching source yet.`),
      h("div", { class: "toolbar" }, field("Filter functions", input), status, block, count),
      table.el,
      none,
    ),
    done: () => clearTimeout(wait),
  };
}
