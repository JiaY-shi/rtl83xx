CUR_DIR := $(BRCMDRIVERS_DIR)/opensource/phy/rtl8367
ifeq ($(strip $(CONFIG_TP_EXT_SWITCH)),y)
ifeq ($(strip $(CONFIG_TP_EXT_SWITCH_RTL8367_ALL)),y)
	DRV_OBJS += acl.o cpu.o eee.o i2c.o interrupt.o leaky.o mirror.o port.o qos.o rldp.o stat.o svlan.o trunk.o chip.o dot1x.o gpio.o igmp.o l2.o led.o oam.o ptp.o rate.o rtk_switch.o storm.o trap.o vlan.o
endif
endif
ifeq ($(strip $(CONFIG_TP_EXT_SWITCH)),y)
ifeq ($(strip $(CONFIG_TP_EXT_SWITCH_RTL8367_ALL)),y)
	EXTRA_CFLAGS += -DMDC_MDIO_OPERATION
endif
endif
    EXTRA_CFLAGS += -I$(BRCMDRIVERS_DIR)/broadcom/include/bcm963xx
ifeq ($(strip $(CONFIG_TP_EXT_SWITCH)),y)
ifeq ($(strip $(CONFIG_TP_EXT_SWITCH_RTL8367_ALL)),y)
    EXTRA_CFLAGS += -I$(CUR_DIR)/ -I$(CUR_DIR)/dal/ -I$(CUR_DIR)/dal/rtl8367d/ -I$(CUR_DIR)/dal/rtl8367c/
endif
endif

obj-y += $(DRV_OBJS)

