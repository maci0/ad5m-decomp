import { statSync } from "node:fs";
import { join, resolve } from "node:path";
import { DIST } from "./build";

/** The file a request names, or undefined when it is missing or outside the site. */
export function fileFor(pathname: string, root = DIST): string | undefined {
  let path: string;
  try {
    path = decodeURIComponent(pathname);
  } catch {
    return undefined;
  }
  if (path.includes("\0")) return undefined;
  const file = resolve(root, `.${path.endsWith("/") ? `${path}index.html` : path}`);
  if (!file.startsWith(`${root}/`)) return undefined;
  return statSync(file, { throwIfNoEntry: false })?.isFile() ? file : undefined;
}

/** Serves dist on this computer only, for a look at the built site. */
export function serve(): void {
  const port = Number(process.env.PORT ?? 4173);
  const server = Bun.serve({
    hostname: "127.0.0.1",
    port,
    fetch(request) {
      const file = fileFor(new URL(request.url).pathname);
      return file ? new Response(Bun.file(file)) : new Response(Bun.file(join(DIST, "404.html")), { status: 404 });
    },
  });
  console.log(`http://127.0.0.1:${server.port}/`);
}
