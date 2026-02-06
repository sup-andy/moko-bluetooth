include $(TOPDIR)/rules.mk

PKG_NAME:=bletools
PKG_RELEASE:=1

PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)

include $(INCLUDE_DIR)/package.mk

define Package/$(PKG_NAME)
	SECTION:=moko Properties
	CATEGORY:=moko Properties
	TITLE:=BLE Tools
	DEPENDS:=+libuci +librt +libjson-c +libiw +libopenssl +libpthread +libcurl +libosapi +libble
endef

define Package/bletools/description
  A BLE tools application depending on libble.
endef

define Build/Prepare
	# 复制源码到构建目录
	mkdir -p $(PKG_BUILD_DIR)
	$(CP) ./src/* $(PKG_BUILD_DIR)/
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
endef

$(eval $(call BuildPackage,$(PKG_NAME)))
