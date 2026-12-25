import { loadAtlas } from "./load";

const [cmd, slice] = process.argv.slice(2);
if (cmd === "validate") {
  const atlas = loadAtlas();
  const shown = slice ? atlas.errors.filter((e) => e.includes(`/${slice}/`) || e.includes(`/${slice}.json`)) : atlas.errors;
  for (const e of shown) console.error(e);
  console.log(`${atlas.machines.length} machines, ${shown.length} errors`);
  process.exit(shown.length ? 1 : 0);
} else if (cmd === "build" || cmd === "check") {
  const { main } = await import("./build");
  await main(cmd);
} else if (cmd === "serve") {
  const { serve } = await import("./serve");
  serve();
} else {
  console.error("usage: cli.ts validate [slice] | check | build | serve");
  process.exit(2);
}
