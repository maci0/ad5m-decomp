---
name: Die Shot
description: The firmware drawn as a chip under a microscope
colors:
  substrate: "#1a0d14"
  substrate-deep: "#11080d"
  metal-1: "#2a1620"
  metal-2: "#3b2130"
  trace: "#5c394b"
  ink: "#fbeef0"
  ink-dim: "#cfb0ba"
  gold: "#f2bd4b"
  oxide-green: "#4fd6a0"
  oxide-blue: "#5fb4f0"
  oxide-magenta: "#f0689e"
  oxide-orange: "#f58a4c"
  oxide-lime: "#c3d95a"
  oxide-violet: "#b795f5"
  bare: "#8d7a80"
typography:
  display: "Anybody Variable (width axis 100 to 150, weight 700 to 850)"
  body: "Instrument Sans Variable"
  data: "Martian Mono Variable (code, addresses, byte counts only)"
---

# Die Shot

The firmware is a chip under a microscope. Functions are cells, modules are blocks, linked libraries are bond pads, calls are metal traces. Color follows the silicon oxide thickness chart: saturated interference color on dark red-violet silicon.

## Rules

- **Color means module or state.** Gold is the only interactive accent: links, focus, primary action, selection. Green means matched, orange means in progress, bare silicon with a diagonal hatch means unmatched. State always has a text label or pattern as well.
- **Module colors:** UI magenta, printer control orange, cloud and network blue, camera and media violet, storage and system lime, third-party libraries a dim metal tone, boot and firmware gold-brown `#c98f52`.
- **Type.** Display is Anybody, wide and heavy, sentence case, tracking no tighter than -0.03em, at most 6rem. Body is Instrument Sans at 16 to 18px, at most 70ch. Martian Mono is for addresses, code and byte counts only. Tabular numerals in tables.
- **Shape.** Corners are square or cut at 45 degrees like mask geometry, never pills. Hairlines are 1px `trace`. No nested cards. No side stripes thicker than 1px.
- **Depth** comes from metal layers (`substrate`, `metal-1`, `metal-2`), not from shadows or glow.
- **Banned:** gradient text, glass blur, colored halos, kickers or eyebrows above headings, section numbers, emoji or Unicode glyphs as icons, same-size icon cards, em dashes in text.
- **Motion.** One authored moment: zooming between chip, block and function. Exponential ease-out, 180 to 600 ms. `prefers-reduced-motion` gets instant state changes. Nothing important is hidden until animation runs.
- **Contrast.** Body text at least 4.5:1, large text and graphics 3:1.
- **Mark.** A square die with cut corner (pin 1), bond pads on its edges, and three stacked print layers inside. It must read at 16px.
- **Independence.** Never use FlashForge logos, artwork or product photos.
