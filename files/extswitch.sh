#!/bin/sh

bp3_licenses_handle()
{
	[ -e /data/licenses ] || mkdir -p /data/licenses
	for lic in /etc/licenses/*; do [ -f "/data/licenses/${lic##*/}" ] && continue; cp /etc/licenses/${lic##*/} /data/licenses/; done
	for lic in /data/licenses/*; do [ -f "$lic" ] || continue; bp3 provision pak -name ${lic##*/}; done
}

extsw_gpio_reset()
{
	local gpio=$1
	echo "$gpio" > /sys/class/gpio/export;
	echo "out" > /sys/class/gpio/gpio$gpio/direction;
	echo "0" > /sys/class/gpio/gpio$gpio/value;
	sleep 1;
	echo "1" > /sys/class/gpio/gpio$gpio/value;
	sleep 1;
}

extsw_setup()
{
	insmod /data/extphyswdrv.ko
}

###########################################################################
# for RTL8367

rtl8367_vlan_reset()
{
	echo vlan reset > /proc/driver/extphy/rtl8367s;
	echo vlan init > /proc/driver/extphy/rtl8367s;
}

rtl8367_vlan_setup_sample()
{
	echo vlan init > /proc/driver/extphy/rtl8367s;

	# <val> are decimal digits
	# portid of GPHY ports in use: 1-3
	# 2.5GPHY portid: 17  #not enabled yet
	# cpu portid: 16
	#Usage: pvid set <portid> <pvid> <priority>
	echo pvidset 1 1001 0 > /proc/driver/extphy/rtl8367s;
	#Usage: vlan set <vid> <membermap> <untagmap>
	echo vlan set 1001 65538 2 > /proc/driver/extphy/rtl8367s;
	#Usage: vlan get <vid>
	echo vlan get 1001 > /proc/driver/extphy/rtl8367s;
}

rtl8367_vlan_setup()
{
	echo vlan reset > /proc/driver/extphy/rtl8367s;
	echo vlan init > /proc/driver/extphy/rtl8367s;
	echo vlan set 1001 65538 2 > /proc/driver/extphy/rtl8367s;
	echo pvid set 1 1001 0 > /proc/driver/extphy/rtl8367s;
	echo vlan set 1002 65540 4 > /proc/driver/extphy/rtl8367s;
	echo pvid set 2 1002 0 > /proc/driver/extphy/rtl8367s;
	echo vlan set 1003 65544 8 > /proc/driver/extphy/rtl8367s;
	echo pvid set 3 1003 0 > /proc/driver/extphy/rtl8367s;
}

rtl8367_link_up_lanports()
{
	echo "[RTL8367SC]to link up lan ports" > /dev/console;
	echo port physet 1 > /proc/driver/extphy/rtl8367s;
}

be230_setup()
{
	extsw_gpio_reset 20
	extsw_setup
	rtl8367_link_up_lanports

	# for standalone dev version
	ifconfig eth2 && {
		rtl8367_vlan_setup
	}
}

be700_setup()
{
	extsw_gpio_reset 25
	extsw_setup
	rtl8367_link_up_lanports

	# for standalone dev version
	ifconfig eth2 && {
		rtl8367_vlan_setup
	}
}

###########################################################################
# for RTL8372

rtl8372_link_up_lanports()
{
	echo "[RTL8372]to link up lan ports" > /dev/console;
	local sub_ports="4 5 6 7"
	for sub_port in ${sub_ports}; do
		echo set 1 $((1<<${sub_port})) > /proc/rtl8372vb/phy;
	done
}

be700pro_setup()
{
	extsw_gpio_reset 25
	extsw_setup
	rtl8372_link_up_lanports
}

###########################################################################
# setup

setup_ext_ports()
{
	local boardid=$(cat /proc/environment/boardid)

	case ${boardid} in
		"TPBE230"*)
			echo "[EXTSWITCH]board with rtl8367: ${boardid}" > /dev/console;
			be230_setup
			;;
		"TPBE700Pro"*)
			echo "[EXTSWITCH]board with RTL8372: ${boardid}" > /dev/console;
			be700pro_setup
			;;
		"TPBE700"*)
			echo "[EXTSWITCH]board with rtl8367: ${boardid}" > /dev/console;
			be700_setup
			;;
		*)
			echo "[EXTSWITCH]board unknown: ${boardid}" > /dev/console;
			exit;
			;;
	esac

	#link_up_lanports
	#init_ext_phy
}

bp3_licenses_handle
setup_ext_ports
