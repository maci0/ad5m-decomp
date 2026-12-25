# Allwinner PWM source excerpt

`pwm-sunxi-g_dev.c` is retained from `ayueying/linux-5.4`, upstream path
`drivers/pwm/pwm-sunxi-g_dev.c`. The kernel reproduction report records the source
snapshot as commit `ff6b1361` (2022-09-08).

Copyright 2019 AllWinner. The original file header specifies GNU GPL version 2;
retain that header when copying the file.

The same source is embedded in the
[BSP reproduction patch](../../kernels/patches/0001-byte-identical-reproduction.patch).
This standalone copy is evidence for the
[kernel reproduction report](../../../docs/reverse-engineering/stock-kernel-byte-identical-build.md).

Local hardening (diverges from the pristine upstream sha256
`f53450ae` copy above): the ioctl handlers validate `group` against
`SUNXI_PWM_MAX_GROUP` before indexing `pwm[8]`, check the NULL `pwm[i]`
before dereferencing it on disable, free `code_group` on every error
path, return `-EFAULT` on `copy_from_user` failure, store a
per-channel copy in `chip_data` instead of a pointer into the freed
`code_group`, keep `pwm_config`'s signed return in an `int` so
the `< 0` error checks are not dead (an `unsigned int ret` made them
always false), and check `pwm_enable`'s return with the same
range-unwind (previously ignored, so an enable failure returned 0). The embedded patch copy remains the byte-identical
stock reproduction; sync these fixes there before using either copy
as build input.
