include $(TOPDIR)/rules.mk

PKG_NAME:=ble2
PKG_VERSION:=1.0
PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)

RSTRIP:=:

include $(INCLUDE_DIR)/package.mk
define Package/$(PKG_NAME)
  SECTION:=moko Properties
  CATEGORY:=moko Properties
  TITLE:=ble2 
  MAINTAINER:=Yanghaifeng
  DEPENDS:=+libble +libosapi +libopenssl +libpthread +libcurl +librt
endef

define Package/bleserve/description
	Ble Service for collect mcu message to MQTT or HTTP Server
endef


define Build/Prepare
	mkdir -p $(PKG_BUILD_DIR)
	$(CP) -rf ./src/* $(PKG_BUILD_DIR)/
endef

define Build/Compile
	$(MAKE) -C $(PKG_BUILD_DIR) \
		CC=$(TARGET_CC) \
		CXX=$(TARGET_CXX) \
		AR=$(TARGET_AR) \
		INS="-I$(STAGING_DIR)/usr/include/ -I$(STAGING_DIR)/usr/include/json-c/ -I./include" \
		LIBS=" -lble -ljson-c -liw -luci -losapi -lssl -lcrypto -lpthread -lcurl -lrt" \
		LDFLAGS="$(EXTRA_LDFLAGS)" \
		#CXXFLAGS="$(TARGET_CFLAGS) $(EXTRA_CPPFLAGS) -Wall -g3 -gdwarf-2 -O0" \
		CXXFLAGS="$(TARGET_CFLAGS) $(EXTRA_CPPFLAGS) -Wall" \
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
