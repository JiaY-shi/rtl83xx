#CUR_DIR := $(BRCMDRIVERS_DIR)/opensource/phy/rtl8373
CUR_DIR := $(PKG_BUILD_DIR)/rtl8372

ifeq ($(strip $(CONFIG_TP_EXT_SWITCH)),y)
ifeq ($(strip $(CONFIG_TP_EXT_SWITCH_RTL8372)),y)
	DRV_OBJS += dal_rtl8373_gpio.o dal_rtl8373_fc.o dal_rtl8373_phy.o dal_rtl8373_isolation.o dal_rtl8373_dot1x.o dal_rtl8373_interrupt.o	rtl8373_regField_list.o dal_rtl8373_mib.o dal_rtl8373_rtkpp.o dal_rtl8373_stp.o dal_rtl8373_nic.o dal_rtl8373_switch.o dal_rtl8373_parser.o dal_rtl8373_rma.o dal_rtl8373_lut.o dal_rtl8373_acl.o rtl8373_asicdrv.o dal_rtl8373_dos.o dal_rtl8373_drv.o dal_rtl8373_mapper.o dal_rtl8373_hsb.o dal_rtl8373_rate.o dal_rtl8373_wol.o dal_rtl8373_led.o dal_rtl8373_macsec.o rtl8373_reg_list.o rtl8373_table_list.o dal_rtl8373_i2c.o dal_rtl8373_vlan.o dal_rtl8373_sharemeter.o dal_rtl8373_svlan.o rtl8373_tableField_list.o dal_rtl8373_storm.o dal_rtl8373_igmp.o dal_rtl8373_mirror.o dal_rtl8373_ptp.o dal_rtl8373_trunk.o dal_rtl8373_port.o rtl8373_smi.o dal_rtl8373_qos.o dal_rtl8373_eee.o dal_rtl8373_cpuTag.o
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