"""firmwareExe match figures, read from the Rebrew ledger."""

from __future__ import annotations

import json
import re
from dataclasses import dataclass
from functools import cache

from .kit import REPO

LAB = REPO / "lab" / "firmwareexe-rebrew"
# .symtab totals, see lab/firmwareexe-rebrew/README.md
TOTAL_FUNCTIONS = 18_989
TOTAL_BYTES = 3_559_576

ROW = re.compile(r'^\["FIRMWAREEXE\.0x([0-9a-f]+)"\]\n((?:(?!\[).*\n)*)', re.M)
SIZE = re.compile(r"^size = (\d+)$", re.M)
STATUS = re.compile(r'^status = "(\w+)"$', re.M)


@cache
def matched() -> dict[int, int]:
    """Address to size of every function whose status is EXACT or RELOC."""
    found = {}
    for address, row in ROW.findall((LAB / "rebrew-functions.toml").read_text(encoding="utf-8")):
        status, size = STATUS.search(row), SIZE.search(row)
        if status and size and status[1] in ("EXACT", "RELOC"):
            found[int(address, 16)] = int(size[1])
    return found


def matched_functions() -> int:
    return len(matched())


def matched_bytes() -> int:
    return sum(matched().values())


@dataclass(frozen=True)
class Unit:
    """One original source file of firmwareExe."""

    name: str
    group: str  # ModuleGroup in tools/atlas/src/contract.ts
    size: int
    open: int  # bytes of functions that do not match yet


MODULE = re.compile(r'\{ id: "[\w-]+",.*? group: "(\w+)",.*?units: \[([^\]]*)\]')
COVERAGE = re.compile(r"^\s*\d+/\d+\s+[\d,]+\s+([\d,]+)\s+(\S.*)$", re.M)
# Entries read `// ADDRESS: 0x..` or `// VA 0x.. (..)`, then the symbol and the demangled name with its size.
SKELETON = re.compile(
    r"^\s*// (?:ADDRESS:|VA)\s+(?:FIRMWAREEXE\s+)?0x([0-9a-f]+).*\n"
    r"\s*// S(?:YMBOL:|ymbol)\s+\S+\n\s*// D(?:EMANGLED:|emangled)\s.*?\((\d+) B\)\s*$",
    re.M,
)


def groups() -> dict[str, str]:
    """Source file to module group, from the table the site uses."""
    table = (REPO / "tools" / "atlas" / "src" / "modules.ts").read_text(encoding="utf-8")
    return {unit: group for group, names in MODULE.findall(table) for unit in re.findall(r'"([^"]+)"', names)}


def open_functions() -> dict[int, tuple[str, int]]:
    """Address to (source file, size) of functions without a match."""
    found = {}
    for path in sorted((LAB / "skeletons").glob("*.cpp")):
        for address, size in SKELETON.findall(path.read_text(encoding="utf-8")):
            found[int(address, 16) & ~1] = (path.name, int(size))
    by_class = {path.stem.lower(): path.name for path in sorted((LAB / "skeletons").glob("*.cpp"))}
    for entry in json.loads((LAB / "metadata" / "classes-rtti.json").read_text(encoding="utf-8")):
        name = entry["name"].split("::")[-1].lower()
        for address, size, _symbol, _name in entry["methods"]:
            if size and name in by_class:
                found.setdefault(address, (by_class[name], size))
    return {address: row for address, row in found.items() if address not in matched()}


def units() -> list[Unit]:
    group_of = groups()
    left: dict[str, int] = {}
    for name, size in open_functions().values():
        left[name] = left.get(name, 0) + size
    rows = []
    for size, name in COVERAGE.findall((LAB / "metadata" / "tu-coverage.txt").read_text(encoding="utf-8")):
        base = name.removeprefix("moc_")
        group = (
            "library"
            if base.endswith((".cc", ".c"))
            else group_of.get(base, "library" if base == "tinyxml2.cpp" else "system")
        )
        total = int(size.replace(",", ""))
        rows.append(Unit(name, group, total, min(left.get(name, 0), total)))
    return rows
