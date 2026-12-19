TARGET = iphone:clang:latest:15.0
THEOS_PACKAGE_SCHEME ?= rootless

# 架构按 scheme 显式决定，不依赖外部环境推断：
#   rootless（iphoneos-arm64）  -> arm64（arm64e 设备向后兼容加载）
#   roothide（iphoneos-arm64e） -> arm64e（隐根环境的主力 ABI）
ifeq ($(THEOS_PACKAGE_SCHEME),roothide)
ARCHS = arm64e
else
ARCHS = arm64
endif
export ARCHS

INSTALL_TARGET_PROCESSES = SpringBoard

ifeq ($(THEOS_PACKAGE_DEBUG),0)
FINALPACKAGE = 1
DEBUG = 0
endif

-include .local.mk

ADDITIONAL_CFLAGS += -Isrc

ifneq ($(shell command -v xcrun 2>/dev/null),)
TARGET_CODESIGN = /usr/bin/codesign
TARGET_CODESIGN_FLAGS = --force --sign - --timestamp=none --identifier local.jibo.fengniao.overspeed
FengNiaoPrefs_CODESIGN_FLAGS = --force --sign - --timestamp=none --identifier local.jibo.fengniao.overspeed.prefs
endif

include $(THEOS)/makefiles/common.mk

$(info [FengNiao] scheme=$(THEOS_PACKAGE_SCHEME) ARCHS=$(ARCHS) TARGET=$(TARGET))

TWEAK_NAME = Jibofengniao
Jibofengniao_FILES = src/FNSTweak.m src/FNSConfig.m src/FNSNet.m
Jibofengniao_CFLAGS = -fobjc-arc -Wall -Wextra -Werror -Wno-unused-parameter -Wno-deprecated-declarations
Jibofengniao_OBJCFLAGS = -fobjc-arc -fblocks
Jibofengniao_FRAMEWORKS = Foundation CoreFoundation CoreLocation UIKit
Jibofengniao_LDFLAGS = -Wl,-install_name,Jibofengniao.dylib

ifeq ($(THEOS_PACKAGE_SCHEME),roothide)
Jibofengniao_LIBRARIES += roothide
endif

include $(THEOS_MAKE_PATH)/tweak.mk

# 设置 bundle。不设 PRIVATE_FRAMEWORKS = Preferences：
# RootHide Theos 没有 Preferences.framework 的 stub，链接会报
# `ld: framework 'Preferences' not found`。PSListController 运行时在
# Preferences 进程内，动态查找即可解析，故用 dynamic_lookup。
BUNDLE_NAME = FengNiaoPrefs
FengNiaoPrefs_FILES = prefs/FNSRootListController.m src/FNSConfig.m
FengNiaoPrefs_CFLAGS = -fobjc-arc -Wall -Wextra -Werror -Wno-unused-parameter -Wno-deprecated-declarations
FengNiaoPrefs_OBJCFLAGS = -fobjc-arc -fblocks
FengNiaoPrefs_FRAMEWORKS = Foundation UIKit CoreFoundation CoreLocation
FengNiaoPrefs_INSTALL_PATH = /Library/PreferenceBundles
FengNiaoPrefs_RESOURCE_DIRS = prefs/Resources
FengNiaoPrefs_LDFLAGS = -Wl,-install_name,FengNiaoPrefs -Wl,-undefined,dynamic_lookup

ifeq ($(THEOS_PACKAGE_SCHEME),roothide)
FengNiaoPrefs_LIBRARIES += roothide
endif

include $(THEOS_MAKE_PATH)/bundle.mk

before-all::
	python3 resources.py