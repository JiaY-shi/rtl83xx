CUR_DIR := $(BRCMDRIVERS_DIR)/opensource/phy/rtl8367

ifeq ($(strip $(CONFIG_TP_EXT_SWITCH)),y)
ifeq ($(strip $(CONFIG_TP_EXT_SWITCH_RTL8367_ALL)),y)
	DRV_OBJS += dal_rtl8367d_acl.o dal_rtl8367d_eee.o dal_rtl8367d_interrupt.o dal_rtl8367d_led.o dal_rtl8367d_port.o dal_rtl8367d_rldp.o dal_rtl8367d_svlan.o dal_rtl8367d_trunk.o rtl8367d_smi.o dal_rtl8367d_cpu.o dal_rtl8367d_gpio.o dal_rtl8367d_l2.o dal_rtl8367d_mapper.o dal_rtl8367d_qos.o dal_rtl8367d_stat.o dal_rtl8367d_switch.o dal_rtl8367d_vlan.o dal_rtl8367d_dot1x.o dal_rtl8367d_igmp.o dal_rtl8367d_leaky.o dal_rtl8367d_mirror.o dal_rtl8367d_rate.o dal_rtl8367d_storm.o dal_rtl8367d_trap.o rtl8367d_asicdrv.o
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
    EXTRA_CFLAGS += -I$(CUR_DIR)/ -I$(CUR_DIR)/dal/ -I$(CUR_DIR)/dal/rtl8367d/
endif
endif

obj-y += $(DRV_OBJS)

