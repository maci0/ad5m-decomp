import { h, icon, num, onResize } from "./dom";

// A table that only builds the rows in view, so that 19,000 rows scroll like twenty.

export type Column<T> = { id: string; title: string; width: string; cell: (row: T) => Node | string; compare?: (a: T, b: T) => number; numeric?: boolean; /** Hidden below this table width. */ from?: number };

/** Table width below which a row has two lines. */
export const NARROW = 460;

export class RowTable<T> {
  readonly el: HTMLElement;
  private readonly head: HTMLElement;
  private readonly body = h("div", { class: "vt-body", role: "rowgroup" });
  private readonly scroller: HTMLElement;
  private rows: T[] = [];
  private shown: Column<T>[] = [];
  private first = -1;
  private last = -1;
  private height = 0;
  private cursor = 0;

  constructor(
    label: string,
    private readonly columns: Column<T>[],
    private readonly href: (row: T) => string,
    private sort: { id: string; down: boolean },
    private readonly onsort: (s: { id: string; down: boolean }) => void,
  ) {
    this.head = h("div", { class: "vt-head", role: "row" });
    this.scroller = h("div", { class: "vt-scroll", tabindex: 0, role: "table", "aria-label": label }, h("div", { role: "rowgroup", class: "vt-headgroup" }, this.head), this.body);
    this.el = h("div", { class: "vt" }, this.scroller);
    this.scroller.addEventListener("scroll", () => this.draw(), { passive: true });
    this.scroller.addEventListener("keydown", (ev) => this.key(ev));
    onResize(() => this.layout()).observe(this.scroller);
  }

  set(rows: T[]): void {
    this.rows = rows;
    this.cursor = 0;
    this.scroller.scrollTop = 0;
    this.scroller.setAttribute("aria-rowcount", String(rows.length + 1));
    this.refresh();
  }

  setSort(s: { id: string; down: boolean }): void {
    this.sort = s;
    this.layout();
  }

  private layout(): void {
    const w = this.scroller.clientWidth;
    if (!w) return;
    // Without room for its own column, the status stands under the name, in a taller row.
    this.el.classList.toggle("narrow", w < NARROW);
    this.height = Number.parseFloat(getComputedStyle(this.scroller).getPropertyValue("--row")) || 40;
    this.shown = this.columns.filter((c) => !c.from || w >= c.from);
    this.scroller.style.setProperty("--cols", this.shown.map((c) => c.width).join(" "));
    this.head.replaceChildren(
      ...this.shown.map((c) => {
        const on = c.id === this.sort.id;
        return h(
          "span",
          { role: "columnheader", class: c.numeric ? "numeric" : "", "aria-sort": on ? (this.sort.down ? "descending" : "ascending") : "none" },
          c.compare
            ? h("button", { type: "button", onclick: () => this.onsort({ id: c.id, down: on ? !this.sort.down : !!c.numeric }) }, c.title, on ? h("i", { class: this.sort.down ? "sort down" : "sort" }, icon("chevron")) : null)
            : c.title,
        );
      }),
    );
    this.refresh();
  }

  private refresh(): void {
    this.first = -1;
    this.draw();
  }

  private draw(): void {
    if (!this.height) return;
    const top = this.scroller.scrollTop;
    const first = Math.max(0, Math.floor(top / this.height) - 8);
    const last = Math.min(this.rows.length, Math.ceil((top + this.scroller.clientHeight) / this.height) + 8);
    if (first === this.first && last === this.last) return;
    this.first = first;
    this.last = last;
    this.body.style.height = `${this.rows.length * this.height}px`;
    this.body.replaceChildren(
      ...this.rows.slice(first, last).map((row, i) =>
        h(
          "a",
          { role: "row", class: "vt-row", href: this.href(row), tabindex: -1, "aria-rowindex": first + i + 2, "data-i": first + i, style: `transform:translateY(${(first + i) * this.height}px)` },
          ...this.shown.map((c) => h("span", { role: "cell", class: c.numeric ? "numeric" : "" }, c.cell(row))),
        ),
      ),
    );
  }

  private key(ev: KeyboardEvent): void {
    const page = Math.max(1, Math.floor(this.scroller.clientHeight / this.height) - 2);
    const step: Record<string, number> = { ArrowDown: 1, ArrowUp: -1, PageDown: page, PageUp: -page, Home: -this.rows.length, End: this.rows.length };
    if (!(ev.key in step) || (ev.target as Element).closest("button")) return;
    ev.preventDefault();
    const inRow = document.activeElement?.closest(".vt-row") as HTMLElement | null;
    this.cursor = inRow ? Math.min(this.rows.length - 1, Math.max(0, Number(inRow.dataset.i) + step[ev.key])) : Math.min(this.rows.length - 1, Math.max(0, Math.ceil(this.scroller.scrollTop / this.height)));
    const y = this.cursor * this.height;
    const head = this.head.offsetHeight;
    if (y < this.scroller.scrollTop) this.scroller.scrollTop = y;
    else if (y + this.height + head > this.scroller.scrollTop + this.scroller.clientHeight) this.scroller.scrollTop = y + this.height + head - this.scroller.clientHeight;
    this.draw();
    this.body.querySelector<HTMLElement>(`[data-i="${this.cursor}"]`)?.focus({ preventScroll: true });
  }
}

export const countText = (n: number, all: number, what: string): string => (n === all ? `${num(all)} ${what}` : `${num(n)} of ${num(all)} ${what}`);
