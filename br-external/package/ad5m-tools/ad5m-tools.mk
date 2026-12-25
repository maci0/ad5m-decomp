################################################################################
#
# ad5m-tools: Clean-room open-source AD5M/5M Pro userspace helpers
#
################################################################################

AD5M_TOOLS_VERSION = 1.0.0
AD5M_TOOLS_SITE = $(BR2_EXTERNAL_AD5M_STOCK_PATH)/package/ad5m-tools/src
AD5M_TOOLS_SITE_METHOD = local
AD5M_TOOLS_LICENSE = MIT
AD5M_TOOLS_LICENSE_FILES = LICENSE

define AD5M_TOOLS_BUILD_CMDS
	$(TARGET_CC) $(TARGET_CFLAGS) -std=c11 -O2 -Wall -Wextra -Werror \
		$(TARGET_LDFLAGS) \
		$(@D)/ffstartup-compat.c -o $(@D)/ffstartup-compat
	$(TARGET_CC) $(TARGET_CFLAGS) -std=c11 -O2 -Wall -Wextra -Werror \
		$(TARGET_LDFLAGS) \
		$(@D)/ad5m-chime.c -o $(@D)/ad5m-chime
endef

define AD5M_TOOLS_INSTALL_TARGET_CMDS
	$(INSTALL) -D -m 0755 $(@D)/ffstartup-compat \
		$(TARGET_DIR)/usr/bin/ffstartup-compat
	$(INSTALL) -D -m 0755 $(@D)/ad5m-chime \
		$(TARGET_DIR)/usr/bin/ad5m-chime
	$(INSTALL) -D -m 0755 $(@D)/nations-isp.py \
		$(TARGET_DIR)/usr/bin/nations-isp
	$(INSTALL) -D -m 0755 $(@D)/eboard-iap.py \
		$(TARGET_DIR)/usr/bin/eboard-iap
	mkdir -p $(TARGET_DIR)/opt/PROGRAM
	ln -sf /usr/bin/ffstartup-compat $(TARGET_DIR)/opt/PROGRAM/ffstartup-arm
	ln -sf /usr/bin/nations-isp $(TARGET_DIR)/usr/bin/NationsCommand
	ln -sf /usr/bin/eboard-iap $(TARGET_DIR)/usr/bin/IAPCommand
	ln -sf /usr/bin/ad5m-chime $(TARGET_DIR)/usr/bin/play
endef

$(eval $(generic-package))
