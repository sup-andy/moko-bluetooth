#
# Copyright (C) 2016-2019 moko
#
# This is free software, licensed under the GNU General Public License v2.
# See /LICENSE for more information.
#

include $(TOPDIR)/rules.mk

PKG_NAME:=led
PKG_RELEASE:=1.0

PKG_BUILD_DIR := $(BUILD_DIR)/$(PKG_NAME)

include $(INCLUDE_DIR)/package.mk
include $(INCLUDE_DIR)/kernel.mk

define Package/$(PKG_NAME)
	SECTION:=moko Properties
	CATEGORY:=moko Properties
	TITLE:=led control
	MAINTAINER:=LiChuanhe

	DEPENDS:= +libosapi +libjson-c +libuci +libiw +libopenssl +libcurl
endef

define Package/$(PKG_NAME)/description
	led control  
endef

define Build/Prepare
	mkdir -p $(PKG_BUILD_DIR)
	$(CP) ./src/* $(PKG_BUILD_DIR)/
endef

define Build/Configure
endef

define Package/$(PKG_NAME)/install
	$(INSTALL_DIR) $(1)/sbin/
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/led $(1)/sbin/sysled
#	$(INSTALL_BIN) $(PKG_BUILD_DIR)/ledcli $(1)/usr/sbin/
	$(INSTALL_DIR) $(1)/etc/init.d
	$(INSTALL_BIN) ./files/led.init $(1)/etc/init.d/sysled
endef

$(eval $(call BuildPackage,led))
