# Recovered stock AD5M Pro board configuration

These non-executable board configuration sources were recovered from original artifacts and contain no target binary code.
`kernel.dts` (`sunxi.dtb`), `toc.dts`, `toc-backup.dts`, `u-boot-control.dts`, and `environment.txt` feed the stock bootchain and disk-image builders.

- `kernel.dts`: the stock `sunxi.dtb` from FAT partition `p1`, corroborated by the AceOfBase dump. SHA-256 `27501dc48c5ad4c71e3a12742e3ef2a162d6a2d8285bbbac82488c7fade79e21`.
- `toc.dts`: the board DTB in the primary TOC. It differs from `kernel.dts` only in using LCD PWM6 instead of PWM7. Unpadded SHA-256 `c6984cf79fc07fa5ad898f6828f13b4689809b9d3cdf6301444ee69a6a15103d`.
- `u-boot-control.dts`: the control DTB of the primary 2023 U-Boot. SHA-256 `488d06dfbab38e7e6d06ec9354e2fdb4d8ceadfa89b082641c1d2073a37c6731`.
- `environment.txt`: the stock environment records in their original order. Each 128-KiB redundant slot has a little-endian CRC32 and active flag `1`, and is zero-padded to 1 MiB. Both generated partitions match SHA-256 `6c8985dc584a50782267ff6a01fa8e886901ab5e48c550a0a2055dfd806628d7`.

This command compiles the files and verifies them strictly without reading a firmware image. It requires `dtc`, records source and tool identities, rejects any hash mismatch, and never touches a device:

```sh
python3 tools/build/build-stock-board-data.py build/stock-board-data
```

For reference locations and the provenance of the independent dumps, see [`stock-boot-artifacts.json`](../../../../docs/board-notes/stock-boot-artifacts.json).
