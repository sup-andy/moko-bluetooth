include $(TOPDIR)/rules.mk

PKG_NAME:=libble
PKG_RELEASE:=1.0

RSTRIP:=:

PKG_BUILD_DIR := $(BUILD_DIR)/$(PKG_NAME)

include $(INCLUDE_DIR)/package.mk
include $(INCLUDE_DIR)/kernel.mk

define Package/libble
	SECTION:=moko Properties
	CATEGORY:=moko Properties
	TITLE:=BLE Library
	DEPENDS:= +libpthread +libopenssl +libosapi
endef

define Package/libble/description
	BLE library providing GAP, GATT, and system utilities.
endef

define Build/Prepare
	$(CP) -rf ./src/* $(PKG_BUILD_DIR)/
	# 建立统一的 include 目录，把 driver/esp_h 和 sys_lib/include 软链接到 include
	mkdir -p $(PKG_BUILD_DIR)/include
	ln -sf $(PKG_BUILD_DIR)/driver/esp_h/* $(PKG_BUILD_DIR)/include/
	ln -sf $(PKG_BUILD_DIR)/sys_lib/include/* $(PKG_BUILD_DIR)/include/
	ln -sf $(PKG_BUILD_DIR)/driver/*.h $(PKG_BUILD_DIR)/include/
	ln -sf $(PKG_BUILD_DIR)/sys_lib/*.h $(PKG_BUILD_DIR)/include/
endef

define Build/InstallDev
	$(INSTALL_DIR) $(1)/usr/include $(1)/usr/lib
	$(CP) $(PKG_BUILD_DIR)/include/*.h $(1)/usr/include/
	$(CP) $(PKG_BUILD_DIR)/libble.so $(1)/usr/lib/
endef

define Package/libble/install
	$(INSTALL_DIR) $(1)/usr/lib
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/libble.so $(1)/usr/lib/
endef

$(eval $(call BuildPackage,libble))
