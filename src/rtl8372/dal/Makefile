#CUR_DIR := $(BRCMDRIVERS_DIR)/opensource/phy/rtl8372
CUR_DIR := $(PKG_BUILD_DIR)/rtl8372

ifeq ($(strip $(CONFIG_TP_EXT_SWITCH)),y)
ifeq ($(strip $(CONFIG_TP_EXT_SWITCH_RTL8372)),y)
	DRV_OBJS += dal_mgmt.o
endif
endif
ifeq ($(strip $(CONFIG_TP_EXT_SWITCH)),y)
ifeq ($(strip $(CONFIG_TP_EXT_SWITCH_RTL8372)),y)
	EXTRA_CFLAGS += -DMDC_MDIO_OPERATION
endif
endif
    EXTRA_CFLAGS += -I$(BRCMDRIVERS_DIR)/broadcom/include/bcm963xx
ifeq ($(strip $(CONFIG_TP_EXT_SWITCH)),y)
ifeq ($(strip $(CONFIG_TP_EXT_SWITCH_RTL8372)),y)
    EXTRA_CFLAGS += -I$(CUR_DIR)/ -I$(CUR_DIR)/dal/ -I$(CUR_DIR)/dal/rtl8373/
endif
endif

obj-y += $(DRV_OBJS)