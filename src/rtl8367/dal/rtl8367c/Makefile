CUR_DIR := $(BRCMDRIVERS_DIR)/opensource/phy/rtl8367

ifeq ($(strip $(CONFIG_TP_EXT_SWITCH)),y)
ifeq ($(strip $(CONFIG_TP_EXT_SWITCH_RTL8367_ALL)),y)
	DRV_OBJS += dal_rtl8367c_acl.o dal_rtl8367c_leaky.o dal_rtl8367c_rldp.o rtl8367c_asicdrv.o rtl8367c_asicdrv_igmp.o rtl8367c_asicdrv_oam.o rtl8367c_asicdrv_svlan.o dal_rtl8367c_cpu.o dal_rtl8367c_led.o dal_rtl8367c_stat.o rtl8367c_asicdrv_cputag.o rtl8367c_asicdrv_inbwctrl.o rtl8367c_asicdrv_phy.o rtl8367c_asicdrv_trunking.o dal_rtl8367c_dot1x.o dal_rtl8367c_mapper.o dal_rtl8367c_storm.o rtl8367c_asicdrv_dot1x.o rtl8367c_asicdrv_interrupt.o rtl8367c_asicdrv_port.o rtl8367c_asicdrv_unknownMulticast.o dal_rtl8367c_eee.o dal_rtl8367c_mirror.o dal_rtl8367c_svlan.o rtl8367c_asicdrv_eav.o rtl8367c_asicdrv_led.o rtl8367c_asicdrv_portIsolation.o rtl8367c_asicdrv_vlan.o dal_rtl8367c_gpio.o dal_rtl8367c_oam.o dal_rtl8367c_switch.o rtl8367c_asicdrv_eee.o rtl8367c_asicdrv_lut.o rtl8367c_asicdrv_qos.o rtl8367c_smi.o dal_rtl8367c_i2c.o dal_rtl8367c_port.o dal_rtl8367c_trap.o rtl8367c_asicdrv_fc.o rtl8367c_asicdrv_meter.o rtl8367c_asicdrv_rldp.o dal_rtl8367c_igmp.o dal_rtl8367c_ptp.o dal_rtl8367c_trunk.o rtl8367c_asicdrv_green.o rtl8367c_asicdrv_mib.o rtl8367c_asicdrv_rma.o dal_rtl8367c_interrupt.o dal_rtl8367c_qos.o dal_rtl8367c_vlan.o rtl8367c_asicdrv_hsb.o rtl8367c_asicdrv_mirror.o rtl8367c_asicdrv_scheduling.o dal_rtl8367c_l2.o dal_rtl8367c_rate.o rtl8367c_asicdrv_acl.o rtl8367c_asicdrv_i2c.o rtl8367c_asicdrv_misc.o rtl8367c_asicdrv_storm.o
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
    EXTRA_CFLAGS += -I$(CUR_DIR)/ -I$(CUR_DIR)/dal/ -I$(CUR_DIR)/dal/rtl8367c/
endif
endif

obj-y += $(DRV_OBJS)

