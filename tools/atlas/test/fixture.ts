import type { Machine } from "../src/schema";

/** A small valid machine. Its citations point at lines of this repository's Makefile. */
export const door: Machine = {
  id: "door",
  title: "Door",
  level: 1,
  parent: "ad5m",
  subsystem: "ui",
  kind: "fsm",
  summary: "A door that jams after three pushes.",
  sources: [{ function: "check-env", file: "Makefile", basis: "source" }],
  variables: [
    { name: "key", role: "input", type: "bool", init: 0, doc: "Whether the visitor holds the key." },
    { name: "n", role: "internal", type: "int", init: 0, doc: "How often the door was opened." },
  ],
  events: [
    { id: "push", label: "push", doc: "Someone pushes the door." },
    { id: "lock", label: "lock", doc: "Someone turns the key." },
  ],
  initial: "closed",
  states: [
    { id: "closed", label: "Closed", doc: "The door is shut." },
    { id: "open", label: "Open", doc: "The door is open.", entry: ["n += 1"] },
    { id: "check", label: "Check", doc: "Decides whether the door jams.", kind: "choice" },
    { id: "jammed", label: "Jammed", doc: "The door no longer moves.", kind: "final" },
    { id: "locked", label: "Locked", doc: "The door is locked." },
  ],
  transitions: [
    { from: "closed", to: "locked", event: "lock", guard: "key", doc: "The key holder locks the door.", src: "Makefile:1" },
    { from: "closed", to: "open", event: "push", doc: "Someone pushes the door open.", src: "Makefile:1" },
    { from: "open", to: "check", event: "push", doc: "The door swings shut.", src: "Makefile:2" },
    { from: "check", to: "jammed", guard: "n >= 3", doc: "Worn hinges give out.", src: "Makefile:2" },
    { from: "check", to: "closed", doc: "The door closes normally.", src: "Makefile:2" },
    { from: "locked", to: "closed", event: "lock", guard: "key", doc: "The key holder unlocks it.", src: "Makefile:1" },
  ],
};

export const root: Machine = {
  ...structuredClone(door),
  id: "ad5m",
  title: "House",
  level: 0,
  parent: null,
  subsystem: "root",
  states: structuredClone(door.states).map((s) => (s.id === "open" ? { ...s, machine: "door" } : s)),
};
