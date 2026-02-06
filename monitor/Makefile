include $(TOPDIR)/rules.mk

PKG_NAME:=monitor
PKG_VERSION:=1.0
PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)

RSTRIP:=:

include $(INCLUDE_DIR)/package.mk
define Package/$(PKG_NAME)
  SECTION:=moko Properties
  CATEGORY:=moko Properties
  TITLE:=Service Monitor
  MAINTAINER:=LiChuanhe
  DEPENDS:=+libosapi +libopenssl +libcrypto +libpthread +libcurl +comgt
endef

define Package/monitor/description
	Service Monitor
endef


define Build/Prepare
	mkdir -p $(PKG_BUILD_DIR)
	$(CP) ./src/* $(PKG_BUILD_DIR)/
endef

define Build/Compile
	$(MAKE) -C $(PKG_BUILD_DIR) \
		INS="-I$(STAGING_DIR)/usr/include/ -I$(STAGING_DIR)/usr/include/json-c/" \
		LIBS=" -ljson-c -liw -luci -losapi -lssl -lcrypto -lpthread -lcurl" \
		LDFLAGS="$(EXTRA_LDFLAGS)" \
		CXXFLAGS="$(TARGET_CFLAGS) $(EXTRA_CPPFLAGS)" \
		$(TARGET_CONFIGURE_OPTS) \
		CROSS="$(TARGET_CROSS)" \
		ARCH="$(ARCH)" \
		$(1);
endef

define Package/$(PKG_NAME)/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/$(PKG_NAME) $(1)/usr/bin/
	$(INSTALL_DIR) $(1)/etc/init.d
	$(INSTALL_BIN) ./files/$(PKG_NAME).init $(1)/etc/init.d/$(PKG_NAME)
	$(INSTALL_DIR) $(1)/etc/config
	$(INSTALL_BIN) ./files/config/failover $(1)/etc/config/failover
	$(INSTALL_BIN) ./files/config/failover_status $(1)/etc/config/failover_status
	$(INSTALL_DIR) $(1)/etc/gcom
	$(INSTALL_BIN) ./files/lte.gcom $(1)/etc/gcom/lte.gcom
	$(INSTALL_BIN) ./files/geticcid.gcom $(1)/etc/gcom/geticcid.gcom
	$(INSTALL_BIN) ./files/getat.gcom $(1)/etc/gcom/getat.gcom
endef

$(eval $(call BuildPackage,$(PKG_NAME)))
