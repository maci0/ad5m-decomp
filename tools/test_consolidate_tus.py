"""Unit tests for the TU consolidation planner in tools/cpp_elf_import.py.

Synthetic ``TranslationUnit`` / source / toml fixtures only: no firmware
binary, no toolchain, no rebrew invocation. Pins the safety rules from the
consolidation review: moc separation, -O0/-O2 refusal, duplicate-VA and
unbound detection, target naming, and rehome-command emission.
"""

from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

import pytest

REPO_ROOT = Path(__file__).resolve().parents[1]
TOOL = REPO_ROOT / "tools" / "cpp_elf_import.py"

# pyelftools ships with the system python3 but not the project venv;
# mirror tests/release/test_cpp_elf_import.py: fall back gracefully.
try:
    import elftools  # noqa: F401
except ImportError:
    sys.path.insert(0, "/usr/lib/python3/dist-packages")
import importlib.util

_spec = importlib.util.spec_from_file_location("cpp_elf_import", TOOL)
assert _spec is not None and _spec.loader is not None
mod = importlib.util.module_from_spec(_spec)
sys.modules[_spec.name] = mod  # dataclasses look the module up while it loads
_spec.loader.exec_module(mod)

O2 = "-march=armv7-a -O2"
O0 = "-march=armv7-a -O0"


def _fn(va: int, size: int, symbol: str, status: str = "RELOC") -> mod.TUFunction:
    return mod.TUFunction(va=va, size=size, symbol=symbol, demangled=symbol, status=status)


def _tu(file: str, fns: list[mod.TUFunction]) -> mod.TranslationUnit:
    return mod.TranslationUnit(file=file, functions=list(fns))


class TestTargetNaming:
    def test_class_tu_lowercases_stock_name(self):
        assert mod.target_filename_for_tu("mainWindow.cpp") == "mainwindow.cpp"
        assert mod.target_filename_for_tu("SerialObject.cpp") == "serialobject.cpp"
        assert mod.target_filename_for_tu("/some/path/settings.cpp") == "settings.cpp"

    def test_cc_extension_preserved(self):
        assert mod.target_filename_for_tu("Utils.cc") == "utils.cc"
        assert mod.target_filename_for_tu("OssClient.cc") == "ossclient.cc"

    def test_moc_tu_snake_cased_and_separate(self):
        assert mod.target_filename_for_tu("moc_mainWindow.cpp") == "moc_main_window.cpp"
        assert mod.target_filename_for_tu("moc_appClient.cpp") == "moc_app_client.cpp"
        assert mod.is_moc_tu("moc_mainWindow.cpp")
        assert not mod.is_moc_tu("mainWindow.cpp")
        # moc target never collapses into the class TU
        assert mod.target_filename_for_tu("moc_mainWindow.cpp") != mod.target_filename_for_tu("mainWindow.cpp")

    def test_batch_detection(self):
        assert mod.is_batch_source("ff_batch11_moreinfo.cpp")
        assert mod.is_batch_source("lib_batch9_oss_client.cpp")
        assert not mod.is_batch_source("main_window.cpp")
        assert not mod.is_batch_source("moc_main_window.cpp")


class TestNearMissVisibility:
    def test_thumb_cleared_status_key_and_stub_top_level_wins(self, tmp_path: Path):
        # Odd Thumb VA keys must clear like load_rebrew_rows/extract_tus,
        # else a RELOC row silently downgrades to UNMATCHED. A STUB top
        # row with an EXACT nested verification stays STUB until
        # `rebrew test` promotes it (never hand-edit the toml here).
        p = tmp_path / "t.toml"
        p.write_text(
            '["FIRMWAREEXE.0x00001001"]\nstatus = "RELOC"\nkind = "FUNCTION"\n'
            '["FIRMWAREEXE.0x00002000"]\nstatus = "STUB"\nkind = "FUNCTION"\n'
            '["FIRMWAREEXE.0x00002000".verification]\nstatus = "EXACT"\n',
            encoding="utf-8",
        )
        st = mod.load_rebrew_statuses(p)
        assert st[0x1000] == ("RELOC", "FUNCTION")
        assert st[0x2000] == ("STUB", "FUNCTION")

    def test_odd_address_kept_without_thumb(self, tmp_path: Path):
        p = tmp_path / "t.toml"
        p.write_text('["SAMPLE.0x00401159"]\nstatus = "EXACT"\n', encoding="utf-8")
        assert list(mod.load_rebrew_statuses(p, thumb=False)) == [0x401159]

    def test_near_miss_counts_and_skeleton_exclusion(self, tmp_path: Path):
        tu = mod.TranslationUnit(file="x.cpp", functions=[
            mod.TUFunction(va=0x1000, size=100, symbol="a", status="SIZE_MISMATCH"),
            mod.TUFunction(va=0x2000, size=50, symbol="b", status="RELOC"),
            mod.TUFunction(va=0x3000, size=10, symbol="c", status="UNMATCHED"),
        ])
        assert (tu.matched_count, tu.matched_bytes) == (1, 50)
        assert (tu.near_miss_count, tu.near_miss_bytes) == (1, 100)
        # Near misses already have a measured body: no duplicate anchor.
        assert mod.emit_tu_skeletons([tu], tmp_path, "FIRMWAREEXE") == 1
        txt = (tmp_path / "x.cpp").read_text(encoding="utf-8")
        assert "0x00001000" not in txt and "0x00003000" in txt


class TestNormalizeCflags:
    def test_include_roots_dropped(self):
        a = mod.normalize_cflags(f"{O2} -I../../build/qt/include -I../../build/qt/include/QtCore")
        b = mod.normalize_cflags(f"{O2} -I../../build/qt/include")
        assert a == b == O2

    def test_empty_falls_back_to_default(self):
        assert mod.normalize_cflags("", O2) == O2
        assert mod.opt_level(mod.normalize_cflags("", O0)) == "-O0"

    def test_opt_level(self):
        assert mod.opt_level(O2) == "-O2"
        assert mod.opt_level(O0) == "-O0"
        assert mod.opt_level("") == "(default)"


class TestParseSourceBindings:
    def test_anchors_symbols_and_duplicates(self, tmp_path: Path):
        (tmp_path / "ff_batch1_a.cpp").write_text(
            "// ADDRESS: 0x00001000\n// SYMBOL: _ZN3Foo3barEv\nint Foo::bar() { return 1; }\n",
            encoding="utf-8",
        )
        (tmp_path / "ff_batch1_b.cpp").write_text(
            "// ADDRESS: 0x00001000\nint Foo::bar_dup() { return 2; }\n"
            "// ADDRESS: FIRMWAREEXE 0x00002000\nint baz() { return 3; }\n",
            encoding="utf-8",
        )
        bindings = mod.parse_source_bindings(tmp_path)
        assert bindings[0x1000].source_file == "ff_batch1_a.cpp|ff_batch1_b.cpp"
        assert bindings[0x1000].symbol == "_ZN3Foo3barEv"
        assert bindings[0x2000].source_file == "ff_batch1_b.cpp"

    def test_missing_dir_is_empty(self, tmp_path: Path):
        assert mod.parse_source_bindings(tmp_path / "nope") == {}


class TestBuildPlans:
    def _bindings(self, mapping: dict[int, str]) -> dict[int, mod.SourceBinding]:
        return {va: mod.SourceBinding(va=va, source_file=f) for va, f in mapping.items()}

    def test_batch_functions_movable_to_class_target(self):
        tu = _tu("wifiinfo.cpp", [_fn(0x1000, 0x10, "_ZN4Wifi3fooEv"), _fn(0x1010, 0x10, "_ZN4Wifi3barEv")])
        bindings = self._bindings({0x1000: "wifi_info.cpp", 0x1010: "ff_batch11_print_wifi.cpp"})
        rows = {0x1000: {"cflags": O2, "file": "src/firmwareexe/wifi_info.cpp"},
                0x1010: {"cflags": O2, "file": "src/firmwareexe/ff_batch11_print_wifi.cpp"}}
        plans = mod.build_consolidation_plans([tu], bindings, rows, default_cflags=O2, src_dir=Path("src"))
        assert len(plans) == 1
        p = plans[0]
        assert p.target_file == "wifiinfo.cpp"
        assert [e.va for e in p.movable] == [0x1010]
        assert [e.va for e in p.already_home] == [0x1000]
        assert p.conflicts == []
        assert p.contiguous is True
        assert mod.rehome_commands(p, Path("src")) == [
            "rebrew source rehome 0x00001010=src/firmwareexe/wifiinfo.cpp --dry-run"
        ]

    def test_mixed_opt_levels_conflict_never_merge_o0_o2(self):
        tu = _tu("Utils.cpp", [_fn(0x1000, 0x10, "a"), _fn(0x1010, 0x10, "b")])
        bindings = self._bindings({0x1000: "ff_batch8_ffsdk.cpp", 0x1010: "ff_batch11_moreinfo.cpp"})
        rows = {0x1000: {"cflags": O0}, 0x1010: {"cflags": O2}}
        p = mod.build_consolidation_plans([tu], bindings, rows)[0]
        assert p.opt_levels == {"-O0": 1, "-O2": 1}
        assert any("never merge -O0 with -O2" in c for c in p.conflicts)

    def test_same_opt_different_std_is_flag_note_not_conflict(self):
        tu = _tu("moreInfo.cpp", [_fn(0x1000, 0x10, "a"), _fn(0x1010, 0x10, "b")])
        bindings = self._bindings({0x1000: "ff_batch11_moreinfo.cpp", 0x1010: "ff_batch9_final_o2.cpp"})
        rows = {0x1000: {"cflags": f"{O2} -std=gnu++11 -ffunction-sections"},
                0x1010: {"cflags": f"{O2} -I../../build/qt/include"}}
        p = mod.build_consolidation_plans([tu], bindings, rows)[0]
        assert p.conflicts == []
        assert len(p.cflags_variants) == 2
        (d,) = [mod.plan_to_dict(p, None)]
        assert d["flag_warnings"]

    def test_unbound_matched_function_conflicts(self):
        tu = _tu("mainWindow.cpp", [_fn(0x1000, 0x10, "a"), _fn(0x1010, 0x10, "b")])
        bindings = self._bindings({0x1000: "ff_batch11_mainwindow.cpp"})
        rows = {0x1000: {"cflags": O2}}
        p = mod.build_consolidation_plans([tu], bindings, rows)[0]
        assert [e.va for e in p.unbound] == [0x1010]
        assert any("no source binding" in c for c in p.conflicts)

    def test_verification_cflags_used_when_top_level_missing(self):
        # Rows verified without promotion carry cflags only nested under
        # verification; trusting the project default (-O2) for an -O0 row
        # would hide a mixed-opt conflict.
        tu = _tu("Utils.cpp", [_fn(0x1000, 0x10, "a"), _fn(0x1010, 0x10, "b")])
        bindings = self._bindings({0x1000: "ff_batch8_ffsdk.cpp", 0x1010: "ff_batch8_ffsdk.cpp"})
        rows = {0x1000: {"cflags": O0},
                0x1010: {"verification": {"cflags": O2}}}
        p = mod.build_consolidation_plans([tu], bindings, rows, default_cflags=O2)[0]
        assert p.opt_levels == {"-O0": 1, "-O2": 1}
        assert any("never merge -O0 with -O2" in c for c in p.conflicts)
        assert mod._row_cflags({"cflags": O0, "verification": {"cflags": O2}}) == O0
        assert mod._row_cflags({"verification": {"cflags": O2}}) == O2
        assert mod._row_cflags({}) == ""

    def test_sourceless_library_rows_do_not_conflict(self):
        # Upstream match-lib rows (kind=LIBRARY, no file=/anchor) sit in
        # nearly every original TU; they must not block consolidating the
        # first-party bodies around them.
        tu = _tu("mainWindow.cpp", [_fn(0x1000, 0x10, "a"), _fn(0x1010, 0x10, "b")])
        bindings = self._bindings({0x1000: "ff_batch11_mainwindow.cpp"})
        rows = {0x1000: {"cflags": O2, "kind": "FUNCTION"},
                0x1010: {"cflags": O2, "kind": "LIBRARY"}}
        p = mod.build_consolidation_plans([tu], bindings, rows)[0]
        assert p.unbound == [] and p.conflicts == []
        assert [e.va for e in p.sourceless_library] == [0x1010]
        assert [e.va for e in p.movable] == [0x1000]
        d = mod.plan_to_dict(p, None)
        assert d["sourceless_library_count"] == 1 and d["unbound_count"] == 0
        assert mod.summarize_plans([p])["sourceless_library_functions"] == 1

    def test_duplicate_va_anchor_conflicts(self):
        tu = _tu("mainWindow.cpp", [_fn(0x1000, 0x10, "a")])
        bindings = {0x1000: mod.SourceBinding(va=0x1000, source_file="ff_batch1_a.cpp|ff_batch1_b.cpp")}
        p = mod.build_consolidation_plans([tu], bindings, {0x1000: {"cflags": O2}})[0]
        assert p.movable == [] and p.already_home == []
        assert any("duplicate VA anchor" in c for c in p.conflicts)

    def test_unmatched_never_planned(self):
        tu = _tu("SerialObject.cpp", [_fn(0x1000, 0x10, "a", status="UNMATCHED")])
        bindings = self._bindings({0x1000: "ff_batch7_app.cpp"})
        assert mod.build_consolidation_plans([tu], bindings, {}) == []

    def test_moc_plan_targets_moc_file(self):
        tu = _tu("moc_mainWindow.cpp", [_fn(0x1000, 0x10, "a")])
        bindings = self._bindings({0x1000: "ff_batch9_moc16.cpp"})
        p = mod.build_consolidation_plans([tu], bindings, {0x1000: {"cflags": O2}})[0]
        assert p.is_moc and p.target_file == "moc_main_window.cpp"
        assert [e.va for e in p.movable] == [0x1000]

    def test_contiguity_uses_sizes(self):
        tu = _tu("x.cpp", [_fn(0x1000, 0x10, "a"), _fn(0x1020, 0x10, "b")])
        bindings = self._bindings({0x1000: "ff_batch1_a.cpp", 0x1020: "ff_batch1_a.cpp"})
        p = mod.build_consolidation_plans([tu], bindings, {0x1000: {"cflags": O2}, 0x1020: {"cflags": O2}})[0]
        assert p.contiguous is False  # gap at 0x1010

    def test_whole_file_rehome_when_single_source_emptied(self):
        tu = _tu("wifiinfo.cpp", [_fn(0x1000, 0x10, "a")])
        bindings = self._bindings({0x1000: "ff_batch11_print_wifi.cpp"})
        p = mod.build_consolidation_plans([tu], bindings, {0x1000: {"cflags": O2}}, src_dir=Path("src"))[0]
        assert mod.rehome_commands(p, Path("src")) == [
            "rebrew source rehome --from src/firmwareexe/ff_batch11_print_wifi.cpp --to src/firmwareexe/wifiinfo.cpp --dry-run"
        ]
        assert mod.verification_commands(p)[-1] == "rebrew test --all --no-promote"

    def test_shared_source_file_forbids_whole_file_rehome(self):
        # ff_batch9_free_funcs.cpp (real tree) hosts qrc_language +
        # SerialObject + popen fragments: --from would retarget the
        # foreign rows too, so both plans must stay per-VA.
        tus = [_tu("qrc_language.cpp", [_fn(0x1000, 0x10, "a"), _fn(0x1010, 0x10, "b")]),
               _tu("SerialObject.cpp", [_fn(0x2000, 0x10, "c")])]
        bindings = self._bindings({0x1000: "ff_batch9_free_funcs.cpp",
                                   0x1010: "ff_batch9_free_funcs.cpp",
                                   0x2000: "ff_batch9_free_funcs.cpp"})
        rows = {va: {"cflags": O2} for va in bindings}
        plans = mod.build_consolidation_plans(tus, bindings, rows, src_dir=Path("src"))
        by_target = {p.target_file: p for p in plans}
        assert [e.va for e in by_target["qrc_language.cpp"].foreign_in_source] == [0x2000]
        assert [e.va for e in by_target["serialobject.cpp"].foreign_in_source] == [0x1000, 0x1010]
        for p in plans:
            cmds = mod.rehome_commands(p, Path("src"))
            assert cmds and all("--from" not in c for c in cmds)
            assert len(cmds) == len(p.movable)
        d = mod.plan_to_dict(by_target["qrc_language.cpp"], Path("src"))
        assert d["foreign_in_source_count"] == 1 and d["foreign_in_source_vas"] == ["0x00002000"]
        assert "FOREIGN IN SOURCE" in mod.emit_consolidation_markdown(plans, Path("src"))
        # Executing both plans per-VA empties the shared file; the
        # estimate is right, only the whole-file shortcut was unsafe.
        assert mod.summarize_plans(plans)["files_emptied_conflict_free"] == ["ff_batch9_free_funcs.cpp"]

    def test_summarize_reduction_only_conflict_free(self):
        good = _tu("a.cpp", [_fn(0x1000, 0x10, "a")])
        bad = _tu("b.cpp", [_fn(0x2000, 0x10, "b")])
        bindings = self._bindings({0x1000: "ff_batch1_a.cpp", 0x2000: "ff_batch1_a.cpp"})
        rows = {0x1000: {"cflags": O2}, 0x2000: {"cflags": O0}}
        # b.cpp conflicts only via unbound? give it a mixed partner instead:
        bad = _tu("b.cpp", [_fn(0x2000, 0x10, "b"), _fn(0x2010, 0x10, "c")])
        bindings[0x2010] = mod.SourceBinding(va=0x2010, source_file="ff_batch1_a.cpp")
        rows[0x2010] = {"cflags": O2}
        plans = mod.build_consolidation_plans([good, bad], bindings, rows, src_dir=Path("src"))
        s = mod.summarize_plans(plans)
        assert s["conflicted_plans"] == 1
        assert s["estimated_tu_reduction_conflict_free"] == 0  # ff_batch1_a.cpp still holds b.cpp entries

    def test_markdown_mentions_rehome_and_verify(self):
        tu = _tu("wifiinfo.cpp", [_fn(0x1000, 0x10, "a")])
        bindings = self._bindings({0x1000: "ff_batch11_print_wifi.cpp"})
        plans = mod.build_consolidation_plans([tu], bindings, {0x1000: {"cflags": O2}}, src_dir=Path("src"))
        md = mod.emit_consolidation_markdown(plans, Path("src"))
        assert "wifiinfo.cpp -> wifiinfo.cpp" in md
        assert "rebrew source rehome" in md
        assert "rebrew test --all --no-promote" in md
        assert "never hand-edit the toml" in md


def test_cli_consolidate_synthetic_elf(tmp_path: Path):
    if subprocess.run(["sh", "-c", "command -v g++ c++filt"], capture_output=True).returncode != 0:
        pytest.skip("g++ not available")
    src = tmp_path / "widget.cpp"
    src.write_text("int widget_fn(int x) { return x + 1; }\nint main() { return widget_fn(1); }\n", encoding="utf-8")
    elf = tmp_path / "widget.elf"
    subprocess.run(["g++", "-g", "-O0", "-no-pie", str(src), "-o", str(elf)],
                   check=True, capture_output=True, text=True, timeout=60)
    rev = tmp_path / "src" / "firmwareexe"
    rev.mkdir(parents=True)
    (rev / "ff_batch9_widget.cpp").write_text(
        "// ADDRESS: 0x0\nint placeholder() { return 0; }\n", encoding="utf-8")
    pythons = [sys.executable, "/usr/bin/python3", "python3"]
    tool_py = next(
        (p for p in pythons
         if subprocess.run([p, "-c", "import elftools"], capture_output=True).returncode == 0),
        sys.executable,
    )
    res = subprocess.run(
        [tool_py, str(TOOL), "consolidate", str(elf), "--src-dir", str(rev), "--json"],
        capture_output=True, text=True, timeout=120,
    )
    assert res.returncode == 0, res.stderr
    data = json.loads(res.stdout)
    assert "summary" in data and "plans" in data
    assert data["summary"]["duplicate_vas_across_tus"] == []
    for plan in data["plans"]:
        assert "rehome_commands" in plan and "verification_commands" in plan
        assert plan["verification_commands"][-1] == "rebrew test --all --no-promote"
