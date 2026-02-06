include $(TOPDIR)/rules.mk

PKG_NAME:=quectel-CM
PKG_VERSION:=1.0
PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)

RSTRIP:=:

include $(INCLUDE_DIR)/package.mk
define Package/$(PKG_NAME)
  SECTION:=moko Properties
  CATEGORY:=moko Properties
  TITLE:=quectel-CM LTE connect tools
  MAINTAINER:=YangHaifeng
  DEPENDS:=+librt +libpthread
endef

define Package/monitor/description
	quectel-CM CAT.1 connect tools
endef


define Build/Prepare
	mkdir -p $(PKG_BUILD_DIR)
	$(CP) ./src/* $(PKG_BUILD_DIR)/
endef

define Build/Compile
	$(MAKE) -C $(PKG_BUILD_DIR) \
		INS="-I$(STAGING_DIR)/usr/include/" \
		LDFLAGS="$(EXTRA_LDFLAGS) -lpthread -ldl -lrt" \
		CFLAGS="$(TARGET_CFLAGS) $(EXTRA_CPPFLAGS) -Wall -Wextra -O1" \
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
endef

$(eval $(call BuildPackage,$(PKG_NAME)))
