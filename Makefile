# Top-level Makefile for maci0/ad5m-decomp
SHELL := /usr/bin/env bash

PRIMARY_ROOT := $(shell d=$$(git rev-parse --git-common-dir 2>/dev/null) && cd "$$d/.." 2>/dev/null && pwd || pwd)
REBREW ?= $(shell command -v rebrew 2>/dev/null || ([ -x .venv/bin/rebrew ] && echo "$$PWD/.venv/bin/rebrew") || ([ -x "$(PRIMARY_ROOT)/.venv/bin/rebrew" ] && echo "$(PRIMARY_ROOT)/.venv/bin/rebrew") || ([ -x ../rebrew/.venv/bin/rebrew ] && echo "$$PWD/../rebrew/.venv/bin/rebrew") || echo rebrew)
PYTEST ?= $(shell ([ -x .venv/bin/pytest ] && echo "$$PWD/.venv/bin/pytest") || ([ -x "$(PRIMARY_ROOT)/.venv/bin/pytest" ] && echo "$(PRIMARY_ROOT)/.venv/bin/pytest") || command -v pytest 2>/dev/null || echo "python3 -m pytest")
PYTHON ?= python3
BUN ?= bun

.PHONY: help setup setup-submodules setup-qt setup-toolchains setup-toolchains-labs setup-tools \
        check-env test-mcu test-eboard-iap test-firmwareexe build-firmwareexe test-tools-rebrew build-opt-libs \
        test-release diagrams check-diagrams import-firmwareexe-meta \
        atlas atlas-deps atlas-check atlas-serve

help:
	@echo "maci0/ad5m-decomp: Stock Firmware Decompilation & Rebuild"
	@echo ""
	@echo "Setup targets:"
	@echo "  make setup                  Init submodules, stage Qt 4.8.6 headers, install lab toolchains & rebrew/pytest"
	@echo "  make setup-submodules       Sync and shallow-checkout all pinned third_party/ Git submodules"
	@echo "  make setup-qt               Stage build/upstream-libs/qt-4.8.6/include from third_party/qt (syncqt)"
	@echo "  make setup-toolchains       Download & verify all open-source cross-toolchains (L0-L4)"
	@echo "  make setup-toolchains-labs  Download & verify Rebrew lab toolchains only (MCU + firmwareExe + OP-TEE)"
	@echo "  make setup-tools            Install rebrew & pytest into local .venv/ if missing"
	@echo "  make check-env              Check host tools, submodules, Qt headers, and installed toolchains"
	@echo ""
	@echo "Verification & docs targets:"
	@echo "  make test-mcu               Run Rebrew tests (mainboard + eboard) & build-stock-mcu.py --verify"
	@echo "  make test-eboard-iap        Run Rebrew tests (ARMCC 5.06u6) & build-eboard-iap.py --verify"
	@echo "  make test-firmwareexe       Run Rebrew tests across lab/firmwareexe-rebrew"
	@echo "  make build-firmwareexe      Compile, link, and verify reconstructed firmwareExe TUs into ELF"
	@echo "  make test-tools-rebrew      Build & verify all 5 first-party ELF tools (play, serial-test, NationsCommand, IAPCommand, ffstartup-arm)"
	@echo "  make build-opt-libs         Cross-build & ABI-verify all 15 stock /opt/ & OTA packages (33 ELFs, 29/29 firmwareExe DT_NEEDED)"
	@echo "  make import-firmwareexe-meta Regenerate firmwareExe C++/Qt4/DWARF headers, metadata, and TU skeletons"
	@echo "  make test-release           Run pytest release verification suites"
	@echo "  make diagrams               Re-render SVG architecture/layout diagrams in docs/assets/"
	@echo "  make check-diagrams         Verify rendered SVGs match tools/docs/render-diagrams.py"
	@echo "  make atlas                  Generate docs/atlas/ and the atlas site in tools/atlas/dist/ (needs bun and c++filt)"
	@echo "  make atlas-check            Type-check, test and validate the atlas, and verify that docs/atlas/ is current"
	@echo "  make atlas-serve            Build the atlas, then serve it on this computer (PORT, default 4173)"

setup:
	@./tools/setup.sh all

setup-submodules:
	@./tools/setup.sh submodules

setup-qt:
	@./tools/setup.sh qt

setup-toolchains:
	@./tools/setup.sh toolchains all

setup-toolchains-labs:
	@./tools/setup.sh toolchains labs

setup-tools:
	@./tools/setup.sh tools

check-env:
	@./tools/setup.sh check

test-mcu:
	@cd lab/mcu-rebrew && \
		REBREW_TOOLCHAIN_OVERLAY_DIR="$$PWD/toolchains" $(REBREW) test --target mainboard --all --no-promote && \
		REBREW_TOOLCHAIN_OVERLAY_DIR="$$PWD/toolchains" $(REBREW) test --target eboard --all --no-promote && \
		$(PYTHON) build-stock-mcu.py --target all --verify

test-eboard-iap:
	@cd lab/eboard-iap-rebrew && \
		for f in src/bsp_uart.c src/crc16.c src/main.c src/n32g45x_it.c src/n32g45x_sdk_v1.c src/ringbuf.c; do \
			REBREW_TOOLCHAIN_OVERLAY_DIR="$$PWD/toolchains" $(REBREW) test "$$f" --no-promote || exit 1; \
		done && \
		$(PYTHON) build-eboard-iap.py --verify

test-firmwareexe:
	@cd lab/firmwareexe-rebrew && \
		REBREW_TOOLCHAIN_OVERLAY_DIR="$$PWD/toolchains" $(REBREW) test --all --no-promote

build-firmwareexe:
	@$(PYTHON) lab/firmwareexe-rebrew/build-firmwareexe.py --verify

test-tools-rebrew:
	@$(PYTHON) lab/tools-rebrew/play/build.py
	@$(PYTHON) lab/tools-rebrew/serial-test/build.py
	@$(PYTHON) lab/tools-rebrew/nationscommand/build.py
	@$(PYTHON) lab/tools-rebrew/iapcommand/build.py
	@$(PYTHON) lab/tools-rebrew/ffstartup-arm/build.py

build-opt-libs:
	@tools/build/build-stock-opt-libs.sh --all --verify

import-firmwareexe-meta:
	@mkdir -p lab/firmwareexe-rebrew/include/classes lab/firmwareexe-rebrew/metadata lab/firmwareexe-rebrew/skeletons
	@$(PYTHON) tools/cpp_elf_import.py summary original/firmwareexe-rebrew/firmwareExe --rebrew-toml lab/firmwareexe-rebrew/rebrew-functions.toml --json > lab/firmwareexe-rebrew/metadata/summary.json
	@$(PYTHON) tools/cpp_elf_import.py tus original/firmwareexe-rebrew/firmwareExe --rebrew-toml lab/firmwareexe-rebrew/rebrew-functions.toml --top 0 > lab/firmwareexe-rebrew/metadata/tu-coverage.txt
	@$(PYTHON) tools/cpp_elf_import.py tus original/firmwareexe-rebrew/firmwareExe --rebrew-toml lab/firmwareexe-rebrew/rebrew-functions.toml --filter '^[^/]+\.cpp$$' --top 0 --emit-skeletons lab/firmwareexe-rebrew/skeletons > /dev/null
	@$(PYTHON) tools/cpp_elf_import.py classes original/firmwareexe-rebrew/firmwareExe --json > lab/firmwareexe-rebrew/metadata/classes-rtti.json
	@$(PYTHON) tools/cpp_elf_import.py classes original/firmwareexe-rebrew/firmwareExe --class '^(?!std::|__gnu_cxx::|boost::|httplib::|Json::|tinyxml2::|AlibabaCloud::|Poco::|Aws::|curl|Q[A-Z]|Ui::|Ui_|__|typeinfo|vtable)[^<]+$$' --emit-headers lab/firmwareexe-rebrew/include/classes > /dev/null
	@$(PYTHON) tools/cpp_elf_import.py qt-meta original/firmwareexe-rebrew/firmwareExe --json > lab/firmwareexe-rebrew/metadata/qt4-metaobjects.json
	@$(PYTHON) tools/cpp_elf_import.py qt-meta original/firmwareexe-rebrew/firmwareExe --class '.*' > lab/firmwareexe-rebrew/metadata/qt4-metaobjects.txt
	@$(PYTHON) tools/cpp_elf_import.py dwarf original/firmwareexe-rebrew/firmwareExe --emit-header lab/firmwareexe-rebrew/include/dwarf_types.h > /dev/null

test-release:
	@$(PYTEST) -q tests/release/test_ad5m_tools.py tests/release/test_stock_boot_img.py tests/release/test_stock_disk_image.py tests/release/test_cpp_elf_import.py tools/test_consolidate_tus.py

diagrams:
	@$(PYTHON) tools/docs/render-diagrams.py

check-diagrams:
	@$(PYTHON) tools/docs/render-diagrams.py --check

atlas-deps:
	@cd tools/atlas && $(BUN) install --frozen-lockfile --silent

atlas: atlas-deps
	@cd tools/atlas && $(BUN) run build

atlas-check: atlas-deps
	@cd tools/atlas && $(BUN) run typecheck && $(BUN) run test && $(BUN) run check

atlas-serve: atlas
	@cd tools/atlas && $(BUN) run serve
