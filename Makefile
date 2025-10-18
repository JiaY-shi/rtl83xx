#
# Copyright (c) 2014 Shenzhen TP-LINK Technologies Co.Ltd.
#
# This is free software, licensed under the GNU General Public License v2.
# See /LICENSE for more information.
#

NAME:=extphyswdrv

PKG_BUILD_DIR := $(CURDIR)/drivers/extphyswdrv/src
ifeq ($(CONFIG_TP_EXT_SWITCH_RTL8367_ALL),m)
	EXTRA_CFLAGS += -DCONFIG_TP_EXT_SWITCH_RTL8367_ALL

	EXTRA_CFLAGS += -DMDC_MDIO_OPERATION
	EXTRA_CFLAGS += -I$(PKG_BUILD_DIR)/\
				-I$(PKG_BUILD_DIR)/rtl8367/ \
				-I$(PKG_BUILD_DIR)/rtl8367/dal/ \
				-I$(PKG_BUILD_DIR)/rtl8367/dal/rtl8367d/ \
				-I$(PKG_BUILD_DIR)/rtl8367/dal/rtl8367c/
else ifeq ($(CONFIG_TP_EXT_SWITCH_RTL8372), m)
	EXTRA_CFLAGS += -DCONFIG_TP_EXT_SWITCH_RTL8372
	EXTRA_CFLAGS += -DMDC_MDIO_OPERATION
	EXTRA_CFLAGS += -I$(PKG_BUILD_DIR)/\
				-I$(PKG_BUILD_DIR)/rtl8372/ \
				-I$(PKG_BUILD_DIR)/rtl8372/dal/ \
				-I$(PKG_BUILD_DIR)/rtl8372/dal/rtl8373/

endif


EXTRA_CFLAGS += -I$(BRCMDRIVERS_DIR)/../shared/opensource/include/bcm963xx \
		-I$(BRCMDRIVERS_DIR)/broadcom/include/bcm963xx \
		-I$(BRCMDRIVERS_DIR)/opensource/include/bcm963xx \
		-I$(BRCMDRIVERS_DIR)/opensource/phy \
		-I$(BRCMDRIVERS_DIR)/opensource/net/enet/shared \
		-I$(BRCMDRIVERS_DIR)/../kernel/bcmkernel/include/ \
		-I$(BRCMDRIVERS_DIR)/../kernel/bcmkernel/include/uapi


DRV_OBJS += src/extphysw.o

ifeq ($(CONFIG_TP_EXT_SWITCH_RTL8367_ALL),m)
DRV_OBJS += $(patsubst %.c, %.o, $(shell cd $(PKG_BUILD_DIR)/.. && find src/rtl8367/ -type f -name '*.c'))
else ifeq ($(CONFIG_TP_EXT_SWITCH_RTL8372), m)
DRV_OBJS += $(patsubst %.c, %.o, $(shell cd $(PKG_BUILD_DIR)/.. && find src/rtl8372/ -type f -name '*.c'))
endif

$(NAME)-objs += $(DRV_OBJS)

obj-$(CONFIG_TP_ENET_EXTPHYSW) += $(NAME).o
