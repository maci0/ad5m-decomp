################################################################################
#
# ad5m-klipper: Pinned upstream Klipper v0.11.0 for AD5M stock-ABI p6 rootfs
#
################################################################################

# Pinned to upstream Klipper v0.11.0 (2022-11-29) for native N32G455 MCU
# protocol compatibility on /dev/ttyS5 (mainboard) and /dev/ttyS1 (eboard).
AD5M_KLIPPER_VERSION = e02b725602067a2cd098a62be9a4bb10fc74a9bd
AD5M_KLIPPER_SITE = https://github.com/Klipper3d/klipper.git
AD5M_KLIPPER_SITE_METHOD = git
AD5M_KLIPPER_LICENSE = GPL-3.0
AD5M_KLIPPER_LICENSE_FILES = COPYING

AD5M_KLIPPER_DEPENDENCIES = \
	python3 \
	python-cffi \
	python-serial \
	python-greenlet \
	python-jinja2 \
	python-markupsafe

# SOURCE_FILES in klippy/chelper/__init__.py at v0.11.0 (e02b725602067a2cd098a62be9a4bb10fc74a9bd).
AD5M_KLIPPER_CHELPER_SRCS = \
	pyhelper.c \
	serialqueue.c \
	stepcompress.c \
	itersolve.c \
	trapq.c \
	pollreactor.c \
	msgblock.c \
	trdispatch.c \
	kin_cartesian.c \
	kin_corexy.c \
	kin_corexz.c \
	kin_delta.c \
	kin_deltesian.c \
	kin_polar.c \
	kin_rotary_delta.c \
	kin_winch.c \
	kin_extruder.c \
	kin_shaper.c

# Cross-compile c_helper.so using Buildroot's $(TARGET_CC) / $(TARGET_CFLAGS) so
# it inherits the soft-float arm-linux-gnueabi ABI from ad5m_stock_abi_defconfig.
# LTO flags mirror COMPILE_ARGS in upstream klippy/chelper/__init__.py at
# v0.11.0 (-flto -fwhole-program -fno-use-linker-plugin); c_helper is the
# stepper hot path, so whole-program optimization is intentional upstream.
define AD5M_KLIPPER_BUILD_CMDS
	$(RM) -f $(@D)/klippy/chelper/c_helper.so
	cd $(@D)/klippy/chelper && \
	$(TARGET_CC) $(TARGET_CFLAGS) \
		-O2 -Wall -shared -fPIC -flto -fwhole-program -fno-use-linker-plugin \
		-o c_helper.so \
		$(AD5M_KLIPPER_CHELPER_SRCS) \
		$(TARGET_LDFLAGS)
endef

define AD5M_KLIPPER_INSTALL_TARGET_CMDS
	rm -rf $(TARGET_DIR)/opt/klipper/klippy
	mkdir -p $(TARGET_DIR)/opt/klipper
	cp -r $(@D)/klippy $(TARGET_DIR)/opt/klipper/klippy
	$(INSTALL) -D -m 0755 $(@D)/klippy/chelper/c_helper.so \
		$(TARGET_DIR)/opt/klipper/klippy/chelper/c_helper.so
	printf '%s\n' "$(AD5M_KLIPPER_VERSION)" \
		> $(TARGET_DIR)/opt/klipper/klippy/.version
endef

$(eval $(generic-package))
