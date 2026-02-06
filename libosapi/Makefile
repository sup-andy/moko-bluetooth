#
# Copyright (C) 2019-2024
#
# This is free software, licensed under the GNU General Public License v2.
# See /LICENSE for more information.
#

include $(TOPDIR)/rules.mk

PKG_NAME:=libosapi
PKG_RELEASE:=1.0

RSTRIP:=:

PKG_BUILD_DIR := $(BUILD_DIR)/$(PKG_NAME)

include $(INCLUDE_DIR)/package.mk
include $(INCLUDE_DIR)/kernel.mk

define Package/libosapi
	SECTION:=moko Properties
	CATEGORY:=moko Properties
	TITLE:=os api
	DEPENDS:= +libuci +librt +libjson-c +libiw +libopenssl +libpthread +libcurl
endef

define Package/libosapi/description
	Operating System Application Program Interface 
endef


define Build/Prepare
	$(CP) ./include $(PKG_BUILD_DIR)/;
	$(CP) ./src/* $(PKG_BUILD_DIR)/;
	ln -sf $(PKG_BUILD_DIR)/common/common.h $(PKG_BUILD_DIR)/include/common.h
	ln -sf $(PKG_BUILD_DIR)/uci/uci_cmd.h $(PKG_BUILD_DIR)/include/uci_cmd.h
	ln -sf $(PKG_BUILD_DIR)/wifi/wifi.h $(PKG_BUILD_DIR)/include/wifi.h
	ln -sf $(PKG_BUILD_DIR)/iface/iface.h $(PKG_BUILD_DIR)/include/iface.h
	ln -sf $(PKG_BUILD_DIR)/system/system.h $(PKG_BUILD_DIR)/include/system.h
	ln -sf $(PKG_BUILD_DIR)/dbg/dbg.h $(PKG_BUILD_DIR)/include/dbg.h
	ln -sf $(PKG_BUILD_DIR)/json/json_api.h $(PKG_BUILD_DIR)/include/json_api.h
	ln -sf $(PKG_BUILD_DIR)/msg/msg.h $(PKG_BUILD_DIR)/include/msg.h
	ln -sf $(PKG_BUILD_DIR)/shm/shm.h $(PKG_BUILD_DIR)/include/shm.h
	ln -sf $(PKG_BUILD_DIR)/beacon/beacon.h $(PKG_BUILD_DIR)/include/beacon.h
	ln -sf $(PKG_BUILD_DIR)/hash/hash.h $(PKG_BUILD_DIR)/include/hash.h
	ln -sf $(PKG_BUILD_DIR)/serve/serve.h $(PKG_BUILD_DIR)/include/serve.h
endef

TARGET_CFLAGS += -I$(LINUX_DIR)/drivers/net/raeth

define Build/InstallDev
	$(INSTALL_DIR) $(1)/usr/include $(1)/usr/lib
	$(CP) $(PKG_BUILD_DIR)/include/*.h $(1)/usr/include/
	$(CP) $(PKG_BUILD_DIR)/libosapi.so $(1)/usr/lib/
endef

define Package/libosapi/install
	$(INSTALL_DIR) $(1)/usr/lib
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/libosapi.so $(1)/usr/lib/
endef

$(eval $(call BuildPackage,libosapi))
