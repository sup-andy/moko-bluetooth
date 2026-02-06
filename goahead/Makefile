include $(TOPDIR)/rules.mk
include $(INCLUDE_DIR)/kernel.mk


PKG_NAME:=goahead
PKG_VERSION:=1.0
PKG_RELEASE:=1.0

PKG_BUILD_DIR := $(BUILD_DIR)/$(PKG_NAME)

include $(INCLUDE_DIR)/package.mk


define Package/$(PKG_NAME)
  SECTION:=moko Properties
  CATEGORY:=moko Properties
  TITLE:=Web Service Goahead
  MAINTAINER:=LiChuanhe
  DEPENDS:=+libpthread +librt +libuci +libosapi +libnl-tiny +libiw +libcurl
endef

define Package/$(PKG_NAME)/description
	Goahead
endef

define Build/Prepare
	mkdir -p $(PKG_BUILD_DIR)
	$(CP) ./goahead-master $(PKG_BUILD_DIR)/
endef

define Build/Compile
	$(MAKE) -C $(PKG_BUILD_DIR)/goahead-master \
		INS="-I$(STAGING_DIR)/usr/include/ -I$(STAGING_DIR)/usr/include/json-c/" \
		LIBS="-losapi -lpthread -ljson-c -luci -lnl-tiny -liw -lcurl" \
		LDFLAGS="$(EXTRA_LDFLAGS)" \
		CXXFLAGS="$(TARGET_CFLAGS) $(EXTRA_CPPFLAGS)" \
		$(TARGET_CONFIGURE_OPTS) \
		CROSS="$(TARGET_CROSS)" \
		ARCH="$(ARCH)" 
endef

define Package/$(PKG_NAME)/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/goahead-master/src/goahead $(1)/usr/bin/
	mkdir -p $(1)/etc_ro/web
	mkdir -p $(1)/etc_ro/wifi_res
	cp  ./web/* /$(1)/etc_ro/web/ -fr
	$(INSTALL_DIR) $(1)/etc_ro/web/res/
	$(INSTALL_BIN) ./files/defca $(1)/etc_ro/web/res/
	mkdir -p $(1)/etc_ro/web/cgi-bin/
	$(CP) $(PKG_BUILD_DIR)/goahead-master/src/cgi-src/*.cgi $(1)/etc_ro/web/cgi-bin/
	$(INSTALL_DIR) $(1)/etc/init.d
	$(INSTALL_BIN) ./files/goahead.init $(1)/etc/init.d/goahead
endef

$(eval $(call BuildPackage,goahead))
