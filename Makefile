include $(TOPDIR)/rules.mk

PKG_NAME:=tuyad-esp
PKG_RELEASE:=1
PKG_VERSION:=1.0.0

include $(INCLUDE_DIR)/package.mk

PKG_BUILD_DEPENDS:=argp-standalone

define Package/tuyad-esp
	SECTION:=utils
	CATEGORY:=Utilities
	TITLE:=Tuya esp ubus daemon
	DEPENDS:=+tuya-iot-core-sdk +libubus +libubox +libblobmsg-json
endef

define Package/tuyad-esp/description
	Daemon program that waits for actions from Tuya and gets data from ESP-Monitor ubus program
endef

define Build/Prepare
	mkdir -p $(PKG_BUILD_DIR)/src
	$(CP) ./src/* $(PKG_BUILD_DIR)/src/
	mv $(PKG_BUILD_DIR)/src/Makefile $(PKG_BUILD_DIR)/Makefile
endef

define Build/Compile
	$(MAKE) -C $(PKG_BUILD_DIR) \
		CC="$(TARGET_CC)" \
		CFLAGS="$(TARGET_CFLAGS)" \
		LDFLAGS="$(TARGET_LDFLAGS)"
endef

define Package/tuyad-esp/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_DIR) $(1)/etc/config
	$(INSTALL_DIR) $(1)/etc/init.d
	
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/tuyad-esp $(1)/usr/bin
	$(INSTALL_BIN) ./files/tuyad-esp.init $(1)/etc/init.d/tuyad-esp
	$(INSTALL_CONF) ./files/tuyad-esp.config $(1)/etc/config/tuyad-esp
endef

$(eval $(call BuildPackage,tuyad-esp))
