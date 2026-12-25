# Recovered stock AD5M Pro board configuration

Non-executable board configuration sources recovered from original artifacts (no target binary code).
`kernel.dts` (`sunxi.dtb`), `toc.dts`, `toc-backup.dts`, `u-boot-control.dts`, and `environment.txt` feed the stock bootchain and disk-image builders.

- `kernel.dts`: stock FAT `p1` `sunxi.dtb` (corroborated by AceOfBase dump); SHA-256 `27501dc48c5ad4c71e3a12742e3ef2a162d6a2d8285bbbac82488c7fade79e21`.
- `toc.dts`: primary TOC board DTB (only diff vs `kernel.dts`: LCD PWM6 vs PWM7); unpadded SHA-256 `c6984cf79fc07fa5ad898f6828f13b4689809b9d3cdf6301444ee69a6a15103d`.
- `u-boot-control.dts`: primary 2023 U-Boot control DTB; SHA-256 `488d06dfbab38e7e6d06ec9354e2fdb4d8ceadfa89b082641c1d2073a37c6731`.
- `environment.txt`: ordered stock env records. Each 128-KiB redundant slot uses LE CRC32, active flag `1`, and zero padding to 1 MiB. Both generated partitions match SHA-256 `6c8985dc584a50782267ff6a01fa8e886901ab5e48c550a0a2055dfd806628d7`.

Compile and strictly verify without reading a firmware image (requires `dtc`; records source/tool identities, rejects any hash mismatch, never touches a device):

```sh
python3 tools/build/build-stock-board-data.py build/stock-board-data
```

Reference locations and independent-dump provenance: [`stock-boot-artifacts.json`](../../../../docs/board-notes/stock-boot-artifacts.json).
