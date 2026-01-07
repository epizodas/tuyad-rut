include $(TOPDIR)/rules.mk

PKG_NAME:=tuyad
PKG_RELEASE:=1
PKG_VERSION:=1.0.0

include $(INCLUDE_DIR)/package.mk

PKG_BUILD_DEPENDS:=argp-standalone

define Package/tuyad
	SECTION:=utils
	CATEGORY:=Utilities
	TITLE:=Tuya Daemon
	DEPENDS:=+tuya-iot-core-sdk +libubus +libubox +libblobmsg-json
endef

define Package/tuyad/description
	Daemon type program that periodically sends system data to Tuya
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

define Package/tuyad/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_DIR) $(1)/etc/config
	$(INSTALL_DIR) $(1)/etc/init.d
	
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/tuyad $(1)/usr/bin
	$(INSTALL_BIN) ./files/tuyad.init $(1)/etc/init.d/tuyad
	$(INSTALL_CONF) ./files/tuyad.config $(1)/etc/config/tuyad
	
	$(INSTALL_DIR) $(1)/usr/lib/lua/api/services
	$(INSTALL_DATA) ./files/usr/lib/lua/api/services/tuyad.lua $(1)/usr/lib/lua/api/services/tuyad.lua
	
	$(INSTALL_DIR) $(1)/usr/share/rpcd/acl.d
	$(INSTALL_DATA) ./files/usr/share/rpcd/acl.d/tuyad.json $(1)/usr/share/rpcd/acl.d/tuyad.json
	
	$(INSTALL_DIR) $(1)/usr/share/vuci/path.d
	$(INSTALL_DATA) ./files/usr/share/vuci/path.d/tuyad.json $(1)/usr/share/vuci/path.d/tuyad.json
endef

$(eval $(call BuildPackage,tuyad))
