/*
   Copyright (c) 2015 Broadcom Corporation
   All Rights Reserved

    <:label-BRCM:2015:DUAL/GPL:standard
    
    This program is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License, version 2, as published by
    the Free Software Foundation (the "GPL").
    
    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.
    
    
    A copy of the GPL is available at http://www.broadcom.com/licenses/GPLv2.php, or by
    writing to the Free Software Foundation, Inc., 59 Temple Place - Suite 330,
    Boston, MA 02111-1307, USA.
    
:>
*/

/*
 *  Created on: Dec 2015
 *      Author: yuval.raviv@broadcom.com
 */

#include "phy_drv.h"
#include "phy_drv_mii.h"
#ifdef PHY_LINK_CHANGE_NOTIFY
#include <linux/workqueue.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/slab.h>
#include <linux/bcm_log.h>
#endif
#if 1//defined(PHY_PROC_FS)
#include "proc_cmd.h"
#endif
#ifdef MACSEC_SUPPORT
#include "phy_macsec_api.h"
#include "phy_macsec_common.h"
#endif
#include "crossbar_dev.h"
#include "bcmnet.h"

#include <linux/inetdevice.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>

//#include "extphysw.h"


//#define CONFIG_TP_EXT_SWITCH_RTL8367_ALL    1
/*
#if 0
#if !defined(CONFIG_TP_EXT_SWITCH_RTL8367_ALL)
#error ################################# NO RTL #################################
#endif
#else
#if !defined(CONFIG_TP_EXT_SWITCH_RTL8372)
#error ################################# NO RTL #################################
#endif
#endif
*/

#if defined(CONFIG_TP_ENET_EXTPHYSW) && !defined(CONFIG_TP_EXT_SWITCH_RTL8367_ALL) && !defined(CONFIG_TP_EXT_SWITCH_RTL8372)
#error ################################# NO RTL #################################
#endif



#define MAX_PHY_DEVS 31     /* value should be < 32 */

extern int32_t mdio_read_c22_register(uint32_t addr, uint32_t reg, uint16_t *val);
extern int32_t mdio_write_c22_register(uint32_t addr, uint32_t reg, uint16_t val);
#if defined(CONFIG_TP_EXT_SWITCH_RTL8372)
extern int bus_sf2_ethsw_c22_read_h(uint32_t addr, uint16_t reg, unsigned short *val);
#endif

int bus_sf2_ethsw_c22_read(uint32_t addr, uint16_t reg, uint16_t *val)
{
    return mdio_read_c22_register(addr, reg, val);
}
EXPORT_SYMBOL(bus_sf2_ethsw_c22_read);

int bus_sf2_ethsw_c22_write(uint32_t addr, uint16_t reg, uint16_t val)
{
    return mdio_write_c22_register(addr, reg, val);
}
EXPORT_SYMBOL(bus_sf2_ethsw_c22_write);

#if defined(CONFIG_TP_EXT_SWITCH_RTL8372)
int bus_sf2_ethsw_c22_read_h(uint32_t addr, uint16_t reg, unsigned short *val)
{
    return mdio_read_c22_register(addr, reg, val);
}
EXPORT_SYMBOL(bus_sf2_ethsw_c22_read_h);
#endif

#if 1//defined(PHY_PROC_FS)

#define PROC_DIR           "driver/extphy"

static struct proc_dir_entry *proc_dir;


#if defined(CONFIG_TP_EXT_SWITCH_RTL8367S) || defined(CONFIG_TP_EXT_SWITCH_RTL8367_ALL) || defined(CONFIG_TP_EXT_SWITCH_RTL8372)
#include <linux/seq_file.h>
#include <linux/proc_fs.h>
#include <linux/of_gpio.h>
#if defined(CONFIG_TP_EXT_SWITCH_RTL8367_ALL)
#include "rtl8367/dal/rtl8367c/dal_rtl8367c_port.h"
#include "rtl8367/dal/rtl8367c/rtl8367c_asicdrv.h"
#include "rtl8367/dal/rtl8367c/rtl8367c_asicdrv_port.h"
#include "rtl8367/dal/rtl8367d/dal_rtl8367d_port.h"
#include "rtl8367/dal/rtl8367d/rtl8367d_asicdrv.h"
#include "rtl8367/rtk_switch.h"
#include "rtl8367/port.h"
#include "rtl8367/vlan.h"
#include "rtl8367/svlan.h"
#include "rtl8367/stat.h"
#include "rtl8367/eee.h"
#include "rtl8367/l2.h"
#include "rtl8367/rtk_error.h"
#include "rtl8367/chip.h"
#include "rtl8367/mirror.h"
#include "rtl8367/trap.h"
#include "rtl8367/cpu.h"
#include "rtl8367/acl.h"
#elif defined(CONFIG_TP_EXT_SWITCH_RTL8372)
#include "rtl8372/dal/rtl8373/dal_rtl8373_port.h"
#include "rtl8372/dal/rtl8373/rtl8373_asicdrv.h"
#include "rtl8372/rtk_switch.h"
#include "rtl8372/port.h"
#include "rtl8372/vlan.h"
#include "rtl8372/eee.h"
#include "rtl8372/l2.h"
#include "rtl8372/rtk_error.h"
#include "rtl8372/chip.h"
#include "rtl8372/mib.h"

#include "rtl8372/rtk_types.h"
#include "rtl8372/acl.h"
#include "rtl8372/svlan.h"
#include "rtl8372/l2.h"
#include "rtl8372/storm.h"
#include "rtl8372/cpuTag.h"
#include "rtl8372/trunk.h"
#include "rtl8372/igmp.h"
#include "rtl8372/mirror.h"
#include "rtl8372/dal/dal_mgmt.h"
#include "rtl8372/dal/rtl8373/dal_rtl8373_switch.h"
#include "rtl8372/dal/rtl8373/dal_rtl8373_drv.h"
#include "rtl8372/dal/rtl8373/dal_rtl8373_port.h"
#include "rtl8372/dal/rtl8373/dal_rtl8373_lut.h"
#else
#include "rtl8367s/rtl8367c_asicdrv_port.h"
#include "rtl8367s/rtk_switch.h"
#include "rtl8367s/port.h"
#include "rtl8367s/vlan.h"
#include "rtl8367s/svlan.h"
#include "rtl8367s/stat.h"
#include "rtl8367s/mirror.h"
#include <linux/seq_file.h>
#include "rtl8367s/eee.h"
#include "rtl8367s/trap.h"
#include "rtl8367s/cpu.h"
#include "rtl8367s/acl.h"
#endif

#if defined(CONFIG_TP_EXT_SWITCH_RTL8367_ALL) || defined(CONFIG_TP_EXT_SWITCH_RTL8372)
DEFINE_MUTEX(api_mutex);
switch_chip_t g_switch_chip = CHIP_END;
#endif

#if defined(CONFIG_TP_EXT_SWITCH_RTL8367_ALL)

#define EXT_SWITCH_PROC_FILE                "rtl8367s"
#define EXT_SWITCH_PROC_PHYSTATUS_FILE      "phyStatus"

static struct proc_dir_entry *rtl8367s_proc_file = NULL;
static struct proc_dir_entry *rtl8367s_proc_phyStatus_file = NULL;

static int rtl8367s_proc_vlan_init(int argc, char *argv[])
{
    int ret = -1;
    rtk_uint32 port = 0;
    rtk_vlan_acceptFrameType_t type = ACCEPT_FRAME_TYPE_ALL;

    if ((ret = rtk_vlan_init()) != RT_ERR_OK) {
        printk("init vlan failed...ret=%d\n", ret);
        goto Error;
    }

    for (port = 0; port < RTK_PORT_MAX; port++) {
        if ((ret = rtk_vlan_portAcceptFrameType_set(port, type)) != RT_ERR_OK) {
            printk("set portAcceptFrameType failed...port %d ret=%d\n", port, ret);
            if(RT_ERR_PORT_ID != ret)
                goto Error;
        }
    }

    return 0;

Error:
    printk("Usage: vlan init\n");
    return ret;
}

static int rtl8367s_proc_vlan_reset(int argc, char *argv[])
{
    int ret = -1;

    if ((ret = rtk_vlan_reset()) != RT_ERR_OK) {
        printk("reset vlan failed...ret=%d\n", ret);
        goto Error;
    }

    return 0;

Error:
    printk("Usage: vlan reset\n");
    return ret;
}

static int rtl8367s_proc_vlan_set(int argc, char *argv[])
{
    int ret = -1;
    rtk_vlan_t vid = 0;
    rtk_uint32 member = 0;
    rtk_uint32 untag = 0;
    rtk_uint32 ivl = ENABLED;
    rtk_vlan_cfg_t vlan;
    rtk_uint32 port = 0;

    if (argc < 4)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&vid))
        goto Error;

    if (kstrtou32(argv[2], 10, (int *)&member))
        goto Error;

    if (kstrtou32(argv[3], 10, (int *)&untag))
        goto Error;

    if (argc > 4) {
        if (kstrtou32(argv[4], 10, (int *)&ivl))
            goto Error;
    }

    memset(&vlan, 0x0, sizeof(rtk_vlan_cfg_t));
    vlan.ivl_en = ivl;
    for (port = 0; port < RTK_PORT_MAX; port++) {
        if (member & (0x1 << port)) {
            RTK_PORTMASK_PORT_SET(vlan.mbr, port);
        }
    }

    for (port = 0; port < RTK_PORT_MAX; port++) {
        if (untag & (0x1 << port)) {
            RTK_PORTMASK_PORT_SET(vlan.untag, port);
        }
    }

    if ((ret = rtk_vlan_set(vid, &vlan)) != RT_ERR_OK) {
        printk("set vlan %d failed...ret=%d\n", vid, ret);
        goto Error;
    }

    return 0;

Error:
    printk("Usage: vlan set <vid> <membermap> <untagmap> [<ivl>]\n");
    return ret;
}

static int rtl8367s_proc_vlan_get(int argc, char *argv[])
{
    int ret = -1;
    rtk_vlan_t vid = 0;
    rtk_vlan_cfg_t vlanCfg;

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&vid))
        goto Error;
    
    if ((ret = rtk_vlan_get(vid, &vlanCfg)) != RT_ERR_OK) {
        printk("get vlan %d failed...ret=%d\n", vid, ret);
        goto Error;
    }

    printk("mbr=0x%x\n", vlanCfg.mbr.bits[0]);
    printk("untag=0x%x\n", vlanCfg.untag.bits[0]);
    printk("fid_msti=%hu\n", vlanCfg.fid_msti);
    printk("envlanpol=%hu\n", vlanCfg.envlanpol);
    printk("ivl_en=%hu\n", vlanCfg.ivl_en);
    printk("meteridx=%hu\n", vlanCfg.meteridx);
    printk("vbpen=%hu\n", vlanCfg.vbpen);
    printk("vbpri=%hu\n", vlanCfg.vbpri);

    return 0;

Error:
    printk("Usage: vlan get <vid>\n");
    return ret;
}

static int rtl8367s_proc_vlan(int argc, char *argv[])
{
    int ret = -1;

    if (argc < 2)
        goto Error;

    switch (argv[1][0]) {
    case 'i':
        return rtl8367s_proc_vlan_init(--argc, ++argv);
        break;
    case 'r':
        return rtl8367s_proc_vlan_reset(--argc, ++argv);
        break;
    case 's':
        return rtl8367s_proc_vlan_set(--argc, ++argv);
        break;
    case 'g':
        return rtl8367s_proc_vlan_get(--argc, ++argv);
        break;
    default:
        break;
    }

Error:
    printk("Usage: vlan init|reset|set|get\n");
    return ret;
}

#define SVLAN_TPID 0x8100

#define EXT_SW_VLAN_TAG_PREFIX 1000

#define CPU_PORT		EXT_PORT0

#define RTK_PORT1_PVID 		EXT_SW_VLAN_TAG_PREFIX + 1
#define RTK_PORT2_PVID 		EXT_SW_VLAN_TAG_PREFIX + 2
#define RTK_PORT3_PVID 		EXT_SW_VLAN_TAG_PREFIX + 3

static int rtl8367s_proc_svlan_init(int argc, char *argv[])
{
    int ret = -1;
    rtk_port_t service_port = CPU_PORT;

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&service_port))
        goto Error;

    if(service_port < UTP_PORT0 || service_port >= RTK_PORT_MAX)
    {
        printk("service_port out of range\r\n");
        goto Error;
    }

    if ((ret = rtk_svlan_init()) != RT_ERR_OK) {
        printk("[%s][%d]:rtk_svlan_init failed, ret:%d\n",__FUNCTION__,__LINE__, ret);
        goto Error;
    }

    if ((ret = rtk_vlan_egrFilterEnable_set(ENABLED)) != RT_ERR_OK) {
        printk("[%s][%d]:rtk_vlan_egrFilterEnable_set failed, ret:%d\n",__FUNCTION__,__LINE__, ret);
        goto Error;
    }

    if ((ret = rtk_svlan_servicePort_add(service_port)) != RT_ERR_OK) {
        printk("[%s][%d]:rtk_svlan_servicePort_add failed, service_port:%d, ret:%d\n",__FUNCTION__, __LINE__, service_port, ret);
        goto Error;
    }

    if ((ret = rtk_svlan_tpidEntry_set(SVLAN_TPID)) != RT_ERR_OK) {
        printk("[%s][%d]:rtk_svlan_tpidEntry_set failed, ret:%d\n",__FUNCTION__,__LINE__, ret);
        goto Error;
    }
    printk("[%s][%d]tpid:0x%x, service_port:%d\n", __FUNCTION__, __LINE__, SVLAN_TPID, service_port);

    return 0;

Error:
    printk("Usage: svlan init <service_port>\n");
    return ret;
}

static int rtl8367s_proc_svlan_set(int argc, char *argv[])
{
    int ret = -1;
    rtk_vlan_t svid = 0;
    rtk_uint32 member = 0;
    rtk_uint32 untag = 0;
    rtk_svlan_memberCfg_t svlan;
    rtk_uint32 port = 0;
    rtk_portmask_t servicePort;

    if (argc < 4)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&svid))
    {
        goto Error;
    }

    if (kstrtou32(argv[2], 10, (int *)&member))
    {
        goto Error;
    }

    if (kstrtou32(argv[3], 10, (int *)&untag))
    {
        goto Error;
    }

    if ((ret = rtk_svlan_servicePort_get(&servicePort)) != RT_ERR_OK) {
        printk("[%s][%d]:rtk_svlan_servicePort_get failed, ret:%d\n",__FUNCTION__,__LINE__, ret);
        goto Error;
    }
    else{
        printk("rtk_svlan_servicePort_get:0x%x\n", servicePort.bits[0]);
    }

    memset(&svlan, 0x0, sizeof(rtk_svlan_memberCfg_t));
    svlan.svid = svid;
    svlan.chk_ivl_svl = 0;
    svlan.ivl_svl = 1;

    for (port = 0; port < RTK_PORT_MAX; port++) {
        if (member & (0x1 << port)) {
            RTK_PORTMASK_PORT_SET(svlan.memberport, port);
        }
    }

    for (port = 0; port < RTK_PORT_MAX; port++) {
        if (untag & (0x1 << port)) {
            RTK_PORTMASK_PORT_SET(svlan.untagport, port);
        }
    }

    if ((ret = rtk_svlan_memberPortEntry_set(svid, &svlan)) != RT_ERR_OK) {
        printk("set svlan %d failed...ret=%d\n", svid, ret);
        goto Error;
    }

    member = member & (~servicePort.bits[0]);
    for (port = 0; port < RTK_PORT_MAX; port++) {
        if (member & (0x1 << port)) {
            if ((ret = rtk_svlan_defaultSvlan_set(port, svid)) != RT_ERR_OK) {
                printk("rtk_svlan_defaultSvlan_set failed!port:%d, svid:%d, ret:%d\n", port, svid, ret);
                goto Error;
            }
            printk("rtk_svlan_defaultSvlan_set:port:%d, svid:%d\n", port, svid);
        }
    }

    return 0;

Error:
    printk("Usage: svlan set <svid> <membermap> <untagmap>\n");
    return ret;
}

static int rtl8367s_proc_svlan_get(int argc, char *argv[])
{
    int ret = -1;
    rtk_vlan_t vid = 0;
    rtk_svlan_memberCfg_t svlan;

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&vid))
        goto Error;

    if ((ret = rtk_svlan_memberPortEntry_get(vid, &svlan)) != RT_ERR_OK) {
        printk("get vlan %d failed...ret=%d\n", vid, ret);
        goto Error;
    }

    printk("mbr=0x%x\n", svlan.memberport.bits[0]);
    printk("untag=0x%x\n", svlan.untagport.bits[0]);
    printk("fiden=%hu\n", svlan.fiden);
    printk("fid=%hu\n", svlan.fid);
    printk("priority=%hu\n", svlan.priority);
    printk("efiden=%hu\n", svlan.efiden);
    printk("efid=%hu\n", svlan.efid);
    printk("chk_ivl_svl=%hu\n", svlan.chk_ivl_svl);
    printk("ivl_svl=%hu\n", svlan.ivl_svl);

    return 0;

Error:
    printk("Usage: svlan get <vid>\n");
    return ret;
}

//4*cvlan + 1* svlan
static int rtl8367s_proc_svlan_test(int argc, char *argv[])
{
    ret_t retVal = -1;
    rtk_svlan_memberCfg_t svlan_cfg;

    /*initial vlan module*/
    if ((retVal = rtk_vlan_init()) != RT_ERR_OK)
        return retVal;

    if ((retVal = rtk_svlan_init()) != RT_ERR_OK)
        return retVal;

    /*config port0 - port2 PVID*/
    rtk_vlan_egrFilterEnable_set(ENABLED);
    rtk_svlan_servicePort_add(CPU_PORT);

    if ((retVal = rtk_svlan_tpidEntry_set(SVLAN_TPID)) != RT_ERR_OK) {
        printk("\n %s [%d]:error:%d\n",__FUNCTION__,__LINE__, retVal);
        return RT_ERR_FAILED;
    }

    /*set svlan entry 1:mbr(port1, 16), untagset(port1)*/
    memset(&svlan_cfg, 0, sizeof(rtk_svlan_memberCfg_t));
    svlan_cfg.svid = RTK_PORT1_PVID;
    RTK_PORTMASK_CLEAR(svlan_cfg.memberport);
    RTK_PORTMASK_CLEAR(svlan_cfg.untagport);
    RTK_PORTMASK_PORT_SET(svlan_cfg.memberport, CPU_PORT);
    RTK_PORTMASK_PORT_SET(svlan_cfg.memberport, UTP_PORT1);
    RTK_PORTMASK_PORT_SET(svlan_cfg.untagport, UTP_PORT1);//egress 移除svlan
    svlan_cfg.chk_ivl_svl = 0;
    svlan_cfg.ivl_svl = 1;
    if (RT_ERR_OK != (retVal = rtk_svlan_memberPortEntry_set(RTK_PORT1_PVID, &svlan_cfg))) {
        printk("\n %s [%d]:error:%d\n", __FUNCTION__, __LINE__, retVal);
        return RT_ERR_FAILED;
    }

    /*set svlan entry 2:mbr(port2, 16), untagset(port2)*/
    memset(&svlan_cfg, 0, sizeof(rtk_svlan_memberCfg_t));
    svlan_cfg.svid = RTK_PORT2_PVID;
    RTK_PORTMASK_CLEAR(svlan_cfg.memberport);
    RTK_PORTMASK_CLEAR(svlan_cfg.untagport);
    RTK_PORTMASK_PORT_SET(svlan_cfg.memberport, CPU_PORT);
    RTK_PORTMASK_PORT_SET(svlan_cfg.memberport, UTP_PORT2);
    RTK_PORTMASK_PORT_SET(svlan_cfg.untagport, UTP_PORT2);//egress 移除svlan
    svlan_cfg.chk_ivl_svl = 0;
    svlan_cfg.ivl_svl = 1;
    if (RT_ERR_OK != (retVal = rtk_svlan_memberPortEntry_set(RTK_PORT2_PVID, &svlan_cfg))) {
        printk("\n %s [%d]:error:%d\n",__FUNCTION__,__LINE__, retVal);
        return RT_ERR_FAILED;
    }

    /*set svlan entry 3:mbr(port3, 16), untagset(port3)*/
    memset(&svlan_cfg, 0, sizeof(rtk_svlan_memberCfg_t));
    svlan_cfg.svid = RTK_PORT3_PVID;
    RTK_PORTMASK_CLEAR(svlan_cfg.memberport);
    RTK_PORTMASK_CLEAR(svlan_cfg.untagport);
    RTK_PORTMASK_PORT_SET(svlan_cfg.memberport, CPU_PORT);
    RTK_PORTMASK_PORT_SET(svlan_cfg.memberport, UTP_PORT3);
    RTK_PORTMASK_PORT_SET(svlan_cfg.untagport, UTP_PORT3);//egress 移除svlan
    svlan_cfg.chk_ivl_svl = 0;
    svlan_cfg.ivl_svl = 1;
    if (RT_ERR_OK != (retVal = rtk_svlan_memberPortEntry_set(RTK_PORT3_PVID, &svlan_cfg))) {
        printk("\n %s [%d]:error:%d\n",__FUNCTION__,__LINE__, retVal);
        return RT_ERR_FAILED;
    }

    /*set svlan entry 4:mbr(port17, 16), untagset(port17)
    memset(&svlan_cfg, 0, sizeof(rtk_svlan_memberCfg_t));
    svlan_cfg.svid = RTK_PORT17_PVID;
    RTK_PORTMASK_CLEAR(svlan_cfg.memberport);
    RTK_PORTMASK_CLEAR(svlan_cfg.untagport);
    RTK_PORTMASK_PORT_SET(svlan_cfg.memberport, CPU_PORT);
    RTK_PORTMASK_PORT_SET(svlan_cfg.memberport, PORT17);
    RTK_PORTMASK_PORT_SET(svlan_cfg.untagport, PORT17);//egress 移除svlan
    svlan_cfg.fiden = 0;
    svlan_cfg.fid = 2;
    svlan_cfg.chk_ivl_svl = 0;
    svlan_cfg.ivl_svl = 1;
    if (RT_ERR_OK != (retVal = rtk_svlan_memberPortEntry_set(RTK_PORT17_PVID, &svlan_cfg))) {
        printk("\n %s [%d]:error:%d\n",__FUNCTION__,__LINE__, retVal);
        return RT_ERR_FAILED;
    }*/

    if (RT_ERR_OK != (retVal = rtk_svlan_defaultSvlan_set(UTP_PORT1, RTK_PORT1_PVID))) {
        printk("\n %s %d retVal=0x%x\n",__FUNCTION__,__LINE__,retVal);
        return RT_ERR_FAILED;
    }

    if (RT_ERR_OK != (retVal = rtk_svlan_defaultSvlan_set(UTP_PORT2, RTK_PORT2_PVID))) {
        printk("\n %s %d retVal=0x%x\n",__FUNCTION__,__LINE__,retVal);
        return RT_ERR_FAILED;
    }

    if (RT_ERR_OK != (retVal = rtk_svlan_defaultSvlan_set(UTP_PORT3, RTK_PORT3_PVID))) {
        printk("\n %s %d retVal=0x%x\n",__FUNCTION__,__LINE__,retVal);
        return RT_ERR_FAILED;
    }

    /*if (RT_ERR_OK != (retVal = rtk_svlan_defaultSvlan_set(PORT17, RTK_PORT17_PVID))) {
        printk("\n %s %d retVal=0x%x\n",__FUNCTION__,__LINE__,retVal);
        return RT_ERR_FAILED;
    }*/

    return RT_ERR_OK;
}

static int rtl8367s_proc_svlan_redirect_set(int argc, char *argv[])
{
    ret_t retVal = -1;
    rtk_filter_field_t field;
    rtk_filter_cfg_t cfg;
    rtk_filter_action_t act;
    rtk_uint32 ruleNum = 0;
    int enable = 0;
    rtk_uint32 port_mask = 0;
    rtk_port_t des_port = CPU_PORT;

    if (argc < 2)
    {
        printk("arg too less\n");
        goto Error;
    }

    if (kstrtos32(argv[1], 10, (int *)&enable))
    {
        printk("enable error\n");
        goto Error;
    }

    if(argc > 3)
    {
        if (kstrtou32(argv[2], 10, (int *)&port_mask))
        {
            printk("port_mask error\n");
            goto Error;
        }

        if (kstrtos32(argv[3], 10, (int *)&des_port))
        {
            printk("des_port error\n");
            goto Error;
        }
    }

    if (0 == enable)
    {
        if((retVal = rtk_filter_igrAcl_cfg_del(0)) != RT_ERR_OK)
        {
            printk("rtk_filter_igrAcl_cfg_del fail...ret=%d\n", retVal);
            goto Error;
        }
        else
        {
            printk("rtk_filter_igrAcl_cfg_del\n");
        }
        return RT_ERR_OK;
    }
    else
    {
        /*redirect all packet to cpu port*/
        if((retVal=rtk_filter_igrAcl_init()) != RT_ERR_OK)
        {
            printk("rtk_filter_igrAcl_init failed!\n");
            goto Error;
        }

        memset(&cfg, 0x00, sizeof(rtk_filter_cfg_t));
        memset(&act, 0x00, sizeof(rtk_filter_action_t));
        memset(&field, 0x00, sizeof(rtk_filter_field_t));

        field.fieldType = FILTER_FIELD_DMAC;
        if((retVal = rtk_filter_igrAcl_field_add(&cfg, &field)) != RT_ERR_OK)
        {
            printk("rtk_filter_igrAcl_field_add fail...ret=%d\n", retVal);
            goto Error;
        }

        cfg.activeport.value.bits[0] = port_mask;
        RTK_PORTMASK_ALLPORT_SET(cfg.activeport.mask);

        cfg.invert = FALSE;
        act.actEnable[FILTER_ENACT_REDIRECT] = TRUE;
        act.filterPortmask.bits[0] = (1<<des_port);

        if((retVal = rtk_filter_igrAcl_cfg_add(0, &cfg, &act, &ruleNum)) != RT_ERR_OK)
        {
            printk("rtk_filter_igrAcl_cfg_add fail...ret=%d\n", retVal);
            goto Error;
        }

        return RT_ERR_OK;
    }

Error:
    printk("Usage: svlan redirect set <enable> [<port mask> <des port>]\n");
    return retVal;
}

static int rtl8367s_proc_svlan_redirect_get(int argc, char *argv[])
{
    ret_t retVal = -1;
    rtk_filter_cfg_raw_t filterCfg;
    rtk_filter_action_t act;

    memset(&filterCfg, 0x00, sizeof(rtk_filter_cfg_raw_t));
    memset(&act, 0x00, sizeof(rtk_filter_action_t));

    if((retVal = rtk_filter_igrAcl_cfg_get(0, &filterCfg, &act)) != RT_ERR_OK)
    {
        printk("rtk_filter_igrAcl_cfg_get fail...ret=%d\n", retVal);
        goto Error;
    }
    printk("port:0x%x, port_mask:0x%x, des_port:0x%x\n", 
            filterCfg.activeport.value.bits[0], filterCfg.activeport.mask.bits[0], act.filterPortmask.bits[0]);

Error:
    printk("Usage: svlan redirect get\n");
    return retVal;
}


static int rtl8367s_proc_svlan(int argc, char *argv[])
{
    int ret = -1;

    if (argc < 2)
        goto Error;

    switch (argv[1][0]) {
    case 'i':
        return rtl8367s_proc_svlan_init(--argc, ++argv);
        break;
    case 's':
        return rtl8367s_proc_svlan_set(--argc, ++argv);
        break;
    case 'g':
        return rtl8367s_proc_svlan_get(--argc, ++argv);
        break;
    case 't':
        return rtl8367s_proc_svlan_test(--argc, ++argv);
        break;
    case 'r':
        if (argc < 3)
            goto Error;
		
        --argc;
        ++argv;
        if (argv[1][0] == 's')
        {
            return rtl8367s_proc_svlan_redirect_set(--argc, ++argv);
        }
        else if (argv[1][0] == 'g')
        {
            return rtl8367s_proc_svlan_redirect_get(--argc, ++argv);
        }
        else
        {
            printk("Usage: svlan redirect set|get\n");
        }
        break;
    default:
        break;
    }

Error:
    printk("Usage: svlan init|set|get|test|redirect\n");
    return ret;
}

static int rtl8367s_proc_port_isoset(int argc, char *argv[])
{
    int ret = -1;
    rtk_uint32 portid = 0;
    rtk_uint32 member = 0;
    rtk_uint32 port = 0;
    rtk_portmask_t port_mask;

    if (argc < 3)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&portid))
        goto Error;

    if (kstrtou32(argv[2], 10, (int *)&member))
        goto Error;

    RTK_PORTMASK_CLEAR(port_mask);	
    for (port = 0; port < RTK_PORT_MAX; port++) {
        if (member & (0x1 << port)) {
            RTK_PORTMASK_PORT_SET(port_mask, port);
        }
    }

    if ((ret = rtk_port_isolation_set(portid, &port_mask)) != RT_ERR_OK) {
        printk("rtk_port_isolation_set failed...ret=%d\n", ret);
        goto Error;
    }

    return 0;

Error:
    printk("Usage:port isoset <portid> <port mask>\n");
    return ret;
}

static int rtl8367s_proc_port_isoget(int argc, char *argv[])
{
    int ret = -1;
    rtk_uint32 portid = 0;
    rtk_portmask_t port_mask;

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&portid))
        goto Error;

    if ((ret = rtk_port_isolation_get(portid, &port_mask)) != RT_ERR_OK) {
        printk("rtk_port_isolation_get failed...ret=%d\n", ret);
        goto Error;
    }
    printk("portid:%d, port_mask:0x%x\n", portid, port_mask.bits[0]);
    return 0;

Error:
    printk("Usage:port isoget <portid>\n");
    return ret;
}


static int rtl8367s_proc_pvid_set(int argc, char *argv[])
{
    int ret = -1;
    rtk_uint32 portid = 0;
    rtk_vlan_t pvid = 0;
    rtk_pri_t priority = 0;

    if (argc < 4)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&portid))
        goto Error;

    if (kstrtou32(argv[2], 10, (int *)&pvid))
        goto Error;

    if (kstrtou32(argv[3], 10, (int *)&priority))
        goto Error;

    if ((ret = rtk_vlan_portPvid_set(portid, pvid, priority)) != RT_ERR_OK) {
        printk("set portPvid failed...ret=%d\n", ret);
        goto Error;
    }

    return 0;

Error:
    printk("Usage: pvid set <portid> <pvid> <priority>\n");
    return ret;
}

static int rtl8367s_proc_pvid_get(int argc, char *argv[])
{
    int ret = -1;
    rtk_uint32 portid = 0;
    rtk_vlan_t pvid = 0;
    rtk_pri_t priority = 0;

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&portid))
        goto Error;

    if ((ret = rtk_vlan_portPvid_get(portid, &pvid, &priority)) != RT_ERR_OK) {
        printk("get portPvid failed...ret=%d\n", ret);
        goto Error;
    }

    printk("pvid=%u priority=%u\n", pvid, priority);

    return 0;

Error:
    printk("Usage: pvid get <portid>\n");
    return ret;
}

static int rtl8367s_proc_pvid(int argc, char *argv[])
{
    int ret = -1;

    if (argc < 2)
        goto Error;

    switch (argv[1][0]) {
    case 's':
        return rtl8367s_proc_pvid_set(--argc, ++argv);
        break;
    case 'g':
        return rtl8367s_proc_pvid_get(--argc, ++argv);
        break;
    default:
        break;
    }

Error:
    printk("Usage: pvid set|get\n");
    return ret;
}

static int rtl8367s_proc_ptype_set(int argc, char *argv[])
{
    int ret = -1;
    rtk_uint32 portid = 0;
    rtk_vlan_acceptFrameType_t type = ACCEPT_FRAME_TYPE_ALL;

    if (argc < 3)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&portid))
        goto Error;

    if (kstrtou32(argv[2], 10, (int *)&type))
        goto Error;

    if ((ret = rtk_vlan_portAcceptFrameType_set(portid, type)) != RT_ERR_OK) {
        printk("set portAcceptFrameType failed...ret=%d\n", ret);
        goto Error;
    }

    return 0;

Error:
    printk("Usage: ptype set <portid> <type>\n");
    return ret;
}

static int rtl8367s_proc_ptype_get(int argc, char *argv[])
{
    int ret = -1;
    rtk_uint32 portid = 0;
    rtk_vlan_acceptFrameType_t type = ACCEPT_FRAME_TYPE_ALL;

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&portid))
        goto Error;

    if ((ret = rtk_vlan_portAcceptFrameType_get(portid, &type)) != RT_ERR_OK) {
        printk("get portAcceptFrameType failed...ret=%d\n", ret);
        goto Error;
    }

    printk("type=%d\n", type);

    return 0;

Error:
    printk("Usage: ptype get <portid>\n");
    return ret;
}

static int rtl8367s_proc_ptype(int argc, char *argv[])
{
    int ret = -1;

    if (argc < 2)
        goto Error;

    switch (argv[1][0]) {
    case 's':
        return rtl8367s_proc_ptype_set(--argc, ++argv);
        break;
    case 'g':
        return rtl8367s_proc_ptype_get(--argc, ++argv);
        break;
    default:
        break;
    }

Error:
    printk("Usage: ptype set|get\n");
    return ret;
}

/* 
 * see dal_rtl8367d_port_phyEnableAll_set() in dal_rtl8367d_port.c
 *
 */
rtk_api_ret_t dal_rtl8367d_port_phyEnable_set(rtk_uint32 port, rtk_enable_t enable)
{
    rtk_api_ret_t retVal;
    rtk_uint32 data;

    /* Check initialization state */
    RTK_CHK_INIT_STATE();

    if (enable >= RTK_ENABLE_END || rtk_switch_isUtpPort(port) != RT_ERR_OK)
        return RT_ERR_ENABLE;

    if ((retVal = dal_rtl8367d_port_phyReg_get(port, PHY_CONTROL_REG, &data)) != RT_ERR_OK)
        return retVal;

    if (ENABLED == enable)
    {
        data &= 0xF7FF;
        data |= 0x0200;
    }
    else
    {
        data |= 0x0800;
    }

    if ((retVal = dal_rtl8367d_port_phyReg_set(port, PHY_CONTROL_REG, data)) != RT_ERR_OK)
        return retVal;

    return RT_ERR_OK;

}

/* 
 * see dal_rtl8367d_port_phyEnableAll_get() in dal_rtl8367d_port.c
 *
 */

rtk_api_ret_t dal_rtl8367d_port_phyEnable_get(rtk_uint32 port, rtk_enable_t *pEnable)
{
    rtk_api_ret_t retVal;
    rtk_uint32 data;

    /* Check initialization state */
    RTK_CHK_INIT_STATE();

    if(NULL == pEnable || rtk_switch_isUtpPort(port) != RT_ERR_OK)
        return RT_ERR_NULL_POINTER;

    if ((retVal = dal_rtl8367d_port_phyReg_get(port, PHY_CONTROL_REG, &data)) != RT_ERR_OK)
        return retVal;

    if (data & 0x0800)
    {
        *pEnable = DISABLED;
        return RT_ERR_OK;
    }

    *pEnable = ENABLED;
    return RT_ERR_OK;
}

rtk_api_ret_t rtk_port_phyEnable_set(rtk_uint32 port, rtk_enable_t enable)
{
    rtk_api_ret_t retVal;

    RTK_API_LOCK();
    retVal = dal_rtl8367d_port_phyEnable_set(port, enable);
    RTK_API_UNLOCK();

    return retVal;
}

rtk_api_ret_t rtk_port_phyEnable_get(rtk_uint32 port, rtk_enable_t *pEnable)
{
    rtk_api_ret_t retVal;

    RTK_API_LOCK();
    retVal = dal_rtl8367d_port_phyEnable_get(port, pEnable);
    RTK_API_UNLOCK();

    return retVal;
}

static int rtl8367s_proc_port_physet(int argc, char *argv[])
{
    int ret = -1;
    rtk_enable_t enable = 0;
    uint32_t port_bitmap = 0;
    rtk_uint32 port = 0;

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&enable))
        goto Error;

    if (argc > 2) {
        if (kstrtos32(argv[2], 10, &port_bitmap))
            goto Error;
    }

    if(!port_bitmap) {
        if ((ret = rtk_port_phyEnableAll_set(enable)) != RT_ERR_OK) {
            printk("set phyEnableAll %d failed...ret=%d\n", enable, ret);
            goto Error;
        }
    }
    else {
        for(port = 0; port < RTK_SWITCH_PORT_NUM; port++) {
            if(port_bitmap & (1<<port)) {
                if ((ret = rtk_port_phyEnable_set(port, enable)) != RT_ERR_OK) {
                    printk("set port %d phyEnable %d failed...ret=%d\n", port, enable, ret);
                    //goto Error;
                }
            }
        }
    }

    return 0;

Error:
    printk("Usage: port physet <enable> [bitmap]\n");
    return ret;
}

static int rtl8367s_proc_port_phyget(int argc, char *argv[])
{
    int ret = -1;
    rtk_enable_t enable = 0;
    uint32_t port_bitmap = 0;
    rtk_uint32 port = 0;

    if (argc > 1) {
        if (kstrtos32(argv[1], 10, &port_bitmap))
            goto Error;
    }

    if(!port_bitmap) {
        if ((ret = rtk_port_phyEnableAll_get(&enable)) != RT_ERR_OK) {
            printk("get phyEnableAll failed...ret=%d\n", ret);
            goto Error;
        } else {
            printk("get phyEnableAll %d \n", enable);
        }
    } else {
        for(port = 0; port < RTK_SWITCH_PORT_NUM; port++) {
            if(port_bitmap & (1<<port)) {
                if ((ret = rtk_port_phyEnable_get(port, &enable)) != RT_ERR_OK) {
                    printk("get port %d phyEnable failed...ret=%d\n", port, ret);
                    //goto Error;
                }else {
                    printk("get port %d phyEnable %d \n", port, enable);
                }
            }
        }
    }

    return 0;

Error:
    printk("Usage: port phyget [bitmap]\n");
    return ret;
}

static int rtl8367s_proc_port_speedset(int argc, char *argv[])
{
    int ret = -1;
    rtk_uint32 port = 0;
    rtk_uint32 speednum = 0;
    rtk_uint32 duplexnum = 0;
    rtk_port_phy_ability_t ability = {0};

    if (argc < 3)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&port))
        goto Error;

    if (kstrtos32(argv[2], 10, (int *)&speednum))
        goto Error;

    if(argc > 3) {
        if (kstrtos32(argv[3], 10, (int *)&duplexnum) 
            || duplexnum < PORT_HALF_DUPLEX 
            || duplexnum > PORT_FULL_DUPLEX)
            goto Error;
    }

    // ability
    if ((ret = rtk_port_phyAutoNegoAbility_get(port, &ability)) != RT_ERR_OK) {
        printk("get portStatus failed...ret=%d\n", ret);
        goto Error;
    }

    if(speednum == 0) {
        if(ability.AutoNegotiation != 1) {
            ability.AutoNegotiation = 1;
            ability.Full_1000 = 1;
            ability.Full_100 = 1;
            ability.Half_100 = 1;
            ability.Full_10 = 1;
            ability.Half_10 = 1;
            if ((ret = rtk_port_phyAutoNegoAbility_set(port, &ability)) != RT_ERR_OK) {
                printk("get portStatus failed...ret=%d\n", ret);
                goto Error;
            }
            printk("set port %u speed auto\n", port);
        } else {
            printk("port %u speed auto enabled, no change\n", port);
        }
        return 0;
    }

    memset(&ability, 0 ,sizeof(ability));
    switch(speednum){
        case 1000:
            ability.Full_1000 = 1;
            break;
        case 100:
            if(duplexnum) {
                ability.Full_100 = 1;
            } else {
                ability.Half_100 = 1;
            }
            break;
        case 10:
            if(duplexnum) {
                ability.Full_10 = 1;
            } else {
                ability.Half_10 = 1;
            }
            break;
        default:
            printk("unsuported speed %u\n", speednum);
            goto Error;
    }

    if ((ret = rtk_port_phyForceModeAbility_set(port, &ability)) != RT_ERR_OK) {
        printk("get portStatus failed...ret=%d\n", ret);
        goto Error;
    }
    printk("set port %u speed %u duplex %s\n", port, speednum, duplexnum ? "FULL" : "HALF");

    return 0;

Error:
    printk("Usage: port speedset <port> <speed> [<duplex>]\n");
    return ret;
}

static int rtl8367s_proc_port_speedget(int argc, char *argv[])
{
    int ret = -1;
    rtk_uint32 port = 0;
    rtk_port_phy_ability_t ability = {0};
    rtk_port_linkStatus_t link = PORT_LINKSTATUS_END;
    rtk_port_speed_t speed = PORT_SPEED_END;
    rtk_port_duplex_t duplex = PORT_FULL_DUPLEX;
    char *speed_str[] = {"10M", "100M", "1000M", "500M", "2.5G", "None"};
    char *duplex_str[] = {"HD", "FD", "None"};

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&port))
        goto Error;

    // ability
    if ((ret = rtk_port_phyAutoNegoAbility_get(port, &ability)) != RT_ERR_OK) {
        printk("get portStatus failed...ret=%d\n", ret);
        goto Error;
    }
    printk("\tPHY Auto-Negotiation: %s\n", ability.AutoNegotiation ? "Enabled" : "Disabled");
    printk("\tPHY Speed Capabilities: %s%s%s%s%s\n", 
            ability.Full_1000 ? "1000FD " : "",
            ability.Full_100 ? "100FD " : "",
            ability.Half_100 ? "100HD " : "",
            ability.Full_10 ? "10FD " : "",
            ability.Half_10 ? "10HD " : "");

    // status
    if ((ret = rtk_port_phyStatus_get(port, &link, &speed, &duplex)) != RT_ERR_OK) {
        printk("get portStatus failed...ret=%d\n", ret);
        goto Error;
    }
    if(PORT_LINKUP == link) {
        printk("\tLink is Up at Speed: %s, Duplex: %s\n", speed_str[speed], duplex_str[duplex]);
    } else {
        printk("\tLink is Down\n");
    }

    return 0;

Error:
    printk("Usage: port speedget <port>\n");
    return ret;
}

static int rtl8367s_proc_port_mibclear(int argc, char *argv[])
{
    int ret = -1;
    int arg_port = 0;
    rtk_port_t port = 0;

#if 1 //for debug
    rtk_uint32 portmask;
    rtk_uint32 regData;
    rtk_uint32 regBits;
    rtk_uint32 phyPort;
#endif

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&arg_port))
        goto Error;

    /* reset counter */
    if(-1 == arg_port)
    {
        RTK_SCAN_ALL_LOG_PORT(port)
        {
            if(RT_ERR_OK != rtk_stat_port_reset(port))
            {
                printk("rtk_stat_port_reset failfor port %u\n", port);
                return 0;
            }
            printk("[RTL8367]mibclear done for port %u\n", port);
        }
    }
    else if(rtk_switch_logicalPortCheck(arg_port) == RT_ERR_OK)
    {
        port = arg_port;
        if(RT_ERR_OK != rtk_stat_port_reset(port))
        {
            printk("rtk_stat_port_reset failfor port %u\n", port);
            return 0;
        }
        printk("[RTL8367]mibclear done for port %u\n", port);

#if 1 //for debug
        phyPort = rtk_switch_port_L2P_get(port);
        if (phyPort == UNDEFINE_PHY_PORT)
            return RT_ERR_PORT_ID;

        portmask = 1 << phyPort;

        regBits = RTL8367D_GLOBAL_RESET_MASK |
                    RTL8367D_QM_RESET_MASK |
                        (0xFF<<RTL8367D_PORT0_RESET_OFFSET) |
                        ((rtk_uint32)0x7 << 13);
        regData = ((FALSE << RTL8367D_GLOBAL_RESET_OFFSET) & RTL8367D_GLOBAL_RESET_MASK) |
                    ((FALSE << RTL8367D_QM_RESET_OFFSET) & RTL8367D_QM_RESET_MASK) |
                    (((portmask & 0xFF) << RTL8367D_PORT0_RESET_OFFSET) & (0xFF<<RTL8367D_PORT0_RESET_OFFSET)) |
                    (((portmask >> 8)&0x7) << 13);

        printk("[RTL8367]mibclear for port %u: phyPort %u reg 0x%x bits 0x%x val 0x%x\n",
                port, phyPort, RTL8367D_REG_MIB_CTRL0, regBits, (regData >> RTL8367D_PORT0_RESET_OFFSET));
#endif
    }

    return 0;

Error:
    printk("Usage: port mibclear <port>\n");
    return ret;
}

static int rtl8367s_proc_mib_get(int argc, char *argv[]);

static int rtl8367s_proc_port_mibget(int argc, char *argv[])
{
    int ret = -1;
    int arg_port = 0;

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&arg_port))
        goto Error;

    if(rtk_switch_logicalPortCheck(arg_port) == RT_ERR_OK)
    {
        return rtl8367s_proc_mib_get(argc, argv);
    }

Error:
    printk("Usage: port mibget <port>\n");
    return ret;
}

static int rtl8367s_proc_port_mirrorset(int argc, char *argv[])
{
    int ret = -1;
    int val = 0;
    int ming_port = 0;
    int mred_port = 0;
    int isolation = 0;
    rtk_portmask_t txmask, rxmask;
    rtk_portmask_t servicePort;

    if(argc!=2 && argc!=5)
    {
        goto Error;
    }

    if (kstrtos32(argv[1], 10, (int *)&val))
    {
        goto Error;
    }

    if (5 == argc)
    {
        if (kstrtou32(argv[2], 10, (int *)&ming_port))
        {
            goto Error;
        }

        if (kstrtou32(argv[3], 10, (int *)&mred_port))
        {
            goto Error;
        }

        if (kstrtou32(argv[4], 10, (int *)&isolation))
        {
            goto Error;
        }
    }

    if(val)
    {
        if(argc < 5)
        {
            printk("missing mirroring_port mirrored_port isolation\r\n");
            goto Error;
        }

        if(ming_port == mred_port)
        {
            printk("mirroring_port same with mirrored_port\r\n");
            goto Error;
        }

        if(ming_port < UTP_PORT0 || ming_port >= RTK_PORT_MAX)
        {
            printk("mirroring_port out of range\r\n");
            goto Error;
        }

        memset(&txmask, 0x0, sizeof(txmask));
        memset(&rxmask, 0x0, sizeof(rxmask));
        if(mred_port < UTP_PORT0 || mred_port >= UTP_PORT7)
        {
            printk("mirror cpu port -> utp port%d\r\n", ming_port);

            if ((ret = rtk_svlan_servicePort_get(&servicePort)) != RT_ERR_OK) {
                printk("[%s][%d]:rtk_svlan_servicePort_get failed, ret:%d\n",__FUNCTION__,__LINE__, ret);
                goto Error;
            }
            else{
                printk("rtk_svlan_servicePort_get:0x%x\n", servicePort.bits[0]);
            }

            txmask.bits[0] |= servicePort.bits[0];
            rxmask.bits[0] |= servicePort.bits[0];
        }
        else
        {
            printk("mirror utp port%d -> utp port%d\r\n", mred_port, ming_port);
            txmask.bits[0] |= (1<<mred_port);
            rxmask.bits[0] |= (1<<mred_port);
        }

        if(RT_ERR_OK != rtk_mirror_portBased_set(ming_port, &txmask, &rxmask))
        {
            printk("rtk_mirror_portBased_set fail\r\n");
        }

        if(RT_ERR_OK != rtk_mirror_portIso_set(isolation?ENABLED:DISABLED))
        {
            printk("rtk_mirror_portIso_set fail\r\n");
        }

        if(RT_ERR_OK != rtk_mirror_isolationLeaky_set(ENABLED, ENABLED))
        {
            printk("rtk_mirror_isolationLeaky_set fail\r\n");
        }

    }
    else
    {
        memset(&txmask, 0x0, sizeof(txmask));
        memset(&rxmask, 0x0, sizeof(rxmask));

        if(RT_ERR_OK != rtk_mirror_portBased_set(ming_port, &txmask, &rxmask))
        {
            printk("rtk_mirror_portBased_set fail\r\n");
        }

        if(RT_ERR_OK != rtk_mirror_portIso_set(DISABLED))
        {
            printk("rtk_mirror_portIso_set fail\r\n");
        }

        if(RT_ERR_OK != rtk_mirror_isolationLeaky_set(DISABLED, DISABLED))
        {
            printk("rtk_mirror_isolationLeaky_set fail\r\n");
        }
    }

    return 0;

Error:
    printk("usage:port mirrorset <enable> [mirroring_port] [mirrored_port] [isolation]\n");
    return ret;
}

static int rtl8367s_proc_port(int argc, char *argv[])
{
    int ret = -1;

    if (argc < 2)
        goto Error;

    if(!strcmp(argv[1], "physet")) {
        return rtl8367s_proc_port_physet(--argc, ++argv);
    } else if(!strcmp(argv[1], "phyget")) {
        return rtl8367s_proc_port_phyget(--argc, ++argv);
    } else if(!strcmp(argv[1], "speedset")) {
        return rtl8367s_proc_port_speedset(--argc, ++argv);
    } else if(!strcmp(argv[1], "speedget")) {
        return rtl8367s_proc_port_speedget(--argc, ++argv);
    } else if(!strcmp(argv[1], "mibclear")) {
        return rtl8367s_proc_port_mibclear(--argc, ++argv);
    } else if(!strcmp(argv[1], "mibget")) {
        return rtl8367s_proc_port_mibget(--argc, ++argv);
    }else if(!strcmp(argv[1], "isoset")) {
        return rtl8367s_proc_port_isoset(--argc, ++argv);
    }else if(!strcmp(argv[1], "isoget")) {
        return rtl8367s_proc_port_isoget(--argc, ++argv);
    }else if(!strcmp(argv[1], "mirrorset")) {
        return rtl8367s_proc_port_mirrorset(--argc, ++argv);
    }

Error:
    printk("Usage: port physet|phyget|speedset|speedget|mibget|mibclear|isoset|isoget|mirrorset\n");
    return ret;
}

static int rtl8367s_asic_regset_nolock(rtk_uint32 addr, rtk_uint32 value)
{
    int ret = -1;

#if defined(CONFIG_TP_EXT_SWITCH_RTL8367_ALL)
    /* Check initialization state */
    RTK_CHK_INIT_STATE();

    //printk("phyreset: addr:0x%x value:0x%x chip:%d\n", addr, value, g_switch_chip);
    if (g_switch_chip == CHIP_RTL8367D)
    {
        if ((ret = rtl8367d_setAsicReg(addr, value)) != RT_ERR_OK) {
            goto Error;
        }
    }
    else if (g_switch_chip == CHIP_RTL8367C)
    {
        if ((ret = rtl8367c_setAsicReg(addr, value)) != RT_ERR_OK) {
            goto Error;
        }
    }
    else
    {
        printk("unknown switch_type %d.\n", g_switch_chip);
        goto Error;
    }
#endif

    return 0;

Error:
    return ret;
}

static int rtl8367s_asic_regset(rtk_uint32 addr, rtk_uint32 value)
{
    rtk_api_ret_t retVal;

    RTK_API_LOCK();
    retVal = rtl8367s_asic_regset_nolock(addr, value);
    RTK_API_UNLOCK();

    return retVal;
}

static int rtl8367s_proc_phy_reset(int argc, char *argv[])
{
    int ret = -1;
    rtk_uint32 addr = 0x1322;
    rtk_uint32 value = 0x2;

    if((ret = rtl8367s_asic_regset(addr, value))!= RT_ERR_OK) {
        goto Error;
    }

    return 0;

Error:
    printk("Usage: reset\n");
    return ret;
}

static int rtl8367s_proc_gregset(int argc, char *argv[])
{
    int ret = -1;
    rtk_uint32 addr = 0x1322;
    rtk_uint32 value = 0x2;

    if (argc < 3)
        goto Error;

    if (kstrtos32(argv[1], 16, &addr))
        goto Error;

    if (kstrtos32(argv[2], 16, &value))
        goto Error;

    if((ret = rtl8367s_asic_regset(addr, value))!= RT_ERR_OK) {
        printk("set asic reg 0x%x 0x%x failed...ret=%d\n", addr, value, ret);
        goto Error;
    }

    return 0;

Error:
    printk("Usage: gregset <addr> <value>\n");
    return ret;
}

static int rtl8367s_proc_gregget(int argc, char *argv[])
{
    int ret = -1;
    rtk_uint32 addr = 0;
    rtk_uint32 value = 0;

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 16, &addr))
        goto Error;

#if defined(CONFIG_TP_EXT_SWITCH_RTL8367_ALL)
    if (g_switch_chip == CHIP_RTL8367D)
    {
        if ((ret = rtl8367d_getAsicReg(addr, &value)) != RT_ERR_OK) {
            printk("phy reg get failed...ret=%d\n", ret);
            goto Error;
        }
    }
    else if (g_switch_chip == CHIP_RTL8367C)
    {
        if ((ret = rtl8367c_getAsicReg(addr, &value)) != RT_ERR_OK) {
            printk("phy reg get...ret=%d\n", ret);
            goto Error;
        }
    }
    else
    {
        printk("unknown switch_type %d.\n", g_switch_chip);
        goto Error;
    }
#endif

    printk("addr=0x%x value=0x%x\n", addr, value);

    return 0;

Error:
    printk("Usage: gregget <addr>\n");
    return ret;
}

static int rtl8367s_proc_mib_get(int argc, char *argv[])
{
    int ret = -1;
    rtk_port_t port = 0;
    rtk_stat_port_cntr_t pPort_cntrs;

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&port))
        goto Error;

    if ((ret = rtk_stat_port_getAll(port,  &pPort_cntrs)) != RT_ERR_OK) {
        printk("get mibstat of port %d failed...ret=%d\n", port, ret);
        goto Error;
    }

    printk("ifInOctets=%llu\n", pPort_cntrs.ifInOctets);
    printk("dot3StatsFCSErrors=%u\n", pPort_cntrs.dot3StatsFCSErrors);
    printk("dot3StatsSymbolErrors=%u\n", pPort_cntrs.dot3StatsSymbolErrors);
    printk("dot3InPauseFrames=%u\n", pPort_cntrs.dot3InPauseFrames);
    printk("dot3ControlInUnknownOpcodes=%u\n", pPort_cntrs.dot3ControlInUnknownOpcodes);
    printk("etherStatsFragments=%u\n", pPort_cntrs.etherStatsFragments);
    printk("etherStatsJabbers=%u\n", pPort_cntrs.etherStatsJabbers);
    printk("ifInUcastPkts=%u\n", pPort_cntrs.ifInUcastPkts);
    printk("etherStatsDropEvents=%u\n", pPort_cntrs.etherStatsDropEvents);
    printk("etherStatsOctets=%llu\n", pPort_cntrs.etherStatsOctets);
    printk("etherStatsUndersizePkts=%u\n", pPort_cntrs.etherStatsUndersizePkts);
    printk("etherStatsOversizePkts=%u\n", pPort_cntrs.etherStatsOversizePkts);
    printk("etherStatsPkts64Octets=%u\n", pPort_cntrs.etherStatsPkts64Octets);
    printk("etherStatsPkts65to127Octets=%u\n", pPort_cntrs.etherStatsPkts65to127Octets);
    printk("etherStatsPkts128to255Octets=%u\n", pPort_cntrs.etherStatsPkts128to255Octets);
    printk("etherStatsPkts256to511Octets=%u\n", pPort_cntrs.etherStatsPkts256to511Octets);
    printk("etherStatsPkts512to1023Octets=%u\n", pPort_cntrs.etherStatsPkts512to1023Octets);
    printk("etherStatsPkts1024toMaxOctets=%u\n", pPort_cntrs.etherStatsPkts1024toMaxOctets);
    printk("etherStatsMcastPkts=%u\n", pPort_cntrs.etherStatsMcastPkts);
    printk("etherStatsBcastPkts=%u\n", pPort_cntrs.etherStatsBcastPkts);
    printk("ifOutOctets=%llu\n", pPort_cntrs.ifOutOctets);
    printk("dot3StatsSingleCollisionFrames=%u\n", pPort_cntrs.dot3StatsSingleCollisionFrames);
    printk("dot3StatsMultipleCollisionFrames=%u\n", pPort_cntrs.dot3StatsMultipleCollisionFrames);
    printk("dot3StatsDeferredTransmissions=%u\n", pPort_cntrs.dot3StatsDeferredTransmissions);
    printk("dot3StatsLateCollisions=%u\n", pPort_cntrs.dot3StatsLateCollisions);
    printk("etherStatsCollisions=%u\n", pPort_cntrs.etherStatsCollisions);
    printk("dot3StatsExcessiveCollisions=%u\n", pPort_cntrs.dot3StatsExcessiveCollisions);
    printk("dot3OutPauseFrames=%u\n", pPort_cntrs.dot3OutPauseFrames);
    printk("dot1dBasePortDelayExceededDiscards=%u\n", pPort_cntrs.dot1dBasePortDelayExceededDiscards);
    printk("dot1dTpPortInDiscards=%u\n", pPort_cntrs.dot1dTpPortInDiscards);
    printk("ifOutUcastPkts=%u\n", pPort_cntrs.ifOutUcastPkts);
    printk("ifOutMulticastPkts=%u\n", pPort_cntrs.ifOutMulticastPkts);
    printk("ifOutBrocastPkts=%u\n", pPort_cntrs.ifOutBrocastPkts);
    printk("outOampduPkts=%u\n", pPort_cntrs.outOampduPkts);
    printk("inOampduPkts=%u\n", pPort_cntrs.inOampduPkts);
    printk("pktgenPkts=%u\n", pPort_cntrs.pktgenPkts);
    printk("inMldChecksumError=%u\n", pPort_cntrs.inMldChecksumError);
    printk("inIgmpChecksumError=%u\n", pPort_cntrs.inIgmpChecksumError);
    printk("inMldSpecificQuery=%u\n", pPort_cntrs.inMldSpecificQuery);
    printk("inMldGeneralQuery=%u\n", pPort_cntrs.inMldGeneralQuery);
    printk("inIgmpSpecificQuery=%u\n", pPort_cntrs.inIgmpSpecificQuery);
    printk("inIgmpGeneralQuery=%u\n", pPort_cntrs.inIgmpGeneralQuery);
    printk("inMldLeaves=%u\n", pPort_cntrs.inMldLeaves);
    printk("inIgmpLeaves=%u\n", pPort_cntrs.inIgmpLeaves);
    printk("inIgmpJoinsSuccess=%u\n", pPort_cntrs.inIgmpJoinsSuccess);
    printk("inIgmpJoinsFail=%u\n", pPort_cntrs.inIgmpJoinsFail);
    printk("inMldJoinsSuccess=%u\n", pPort_cntrs.inMldJoinsSuccess);
    printk("inMldJoinsFail=%u\n", pPort_cntrs.inMldJoinsFail);
    printk("inReportSuppressionDrop=%u\n", pPort_cntrs.inReportSuppressionDrop);
    printk("inLeaveSuppressionDrop=%u\n", pPort_cntrs.inLeaveSuppressionDrop);
    printk("outIgmpReports=%u\n", pPort_cntrs.outIgmpReports);
    printk("outIgmpLeaves=%u\n", pPort_cntrs.outIgmpLeaves);
    printk("outIgmpGeneralQuery=%u\n", pPort_cntrs.outIgmpGeneralQuery);
    printk("outIgmpSpecificQuery=%u\n", pPort_cntrs.outIgmpSpecificQuery);
    printk("outMldReports=%u\n", pPort_cntrs.outMldReports);
    printk("outMldLeaves=%u\n", pPort_cntrs.outMldLeaves);
    printk("outMldGeneralQuery=%u\n", pPort_cntrs.outMldGeneralQuery);
    printk("outMldSpecificQuery=%u\n", pPort_cntrs.outMldSpecificQuery);
    printk("inKnownMulticastPkts=%u\n", pPort_cntrs.inKnownMulticastPkts);
    printk("ifInMulticastPkts=%u\n", pPort_cntrs.ifInMulticastPkts);
    printk("ifInBroadcastPkts=%u\n", pPort_cntrs.ifInBroadcastPkts);
    printk("ifOutDiscards=%u\n", pPort_cntrs.ifOutDiscards);

    return 0;

Error:
    printk("Usage: mibget <portid>\n");
    return ret;
}

static int rtl8367s_proc_sgmii(int argc, char *argv[])
{
    int ret = -1;
    rtk_mode_ext_t mode = MODE_EXT_DISABLE;
    rtk_port_mac_ability_t portability;
    rtk_uint32 addr, value;

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&mode))
        goto Error;

    if (mode) {
        mode = MODE_EXT_HSGMII;
        portability.speed = PORT_SPEED_2500M;
    }
    else {
        mode = MODE_EXT_SGMII;
        portability.speed = PORT_SPEED_1000M;
    }

    portability.forcemode = MAC_FORCE;
    portability.duplex = FULL_DUPLEX;
    portability.link = PORT_LINKUP;
    portability.nway = DISABLED;
    portability.txpause = ENABLED;
    portability.rxpause = ENABLED;

    if ((ret = rtk_port_sgmiiNway_set(EXT_PORT0, DISABLED)) != RT_ERR_OK) {
        printk("port %d set sgmii nway failed...ret=%d\n", EXT_PORT0, ret);
        goto Error;
    }

    if ((ret = rtk_port_macForceLinkExt_set(EXT_PORT0, mode, &portability)) != RT_ERR_OK) {
        printk("port %d force external mac link failed...ret=%d\n", EXT_PORT0, ret);
        goto Error;
    }

    addr = 0x1322;
    value = 0x2;
    if((ret = rtl8367s_asic_regset(addr, value)) != RT_ERR_OK) {
        printk("set asic reg 0x%x 0x%x failed...ret=%d\n", addr, value, ret);
        goto Error;
    }

    return 0;

Error:
    printk("Usage: sgmii <mode>\n");
    return ret;
}

static int rtl8367s_sgmii_link_set(rtk_port_t port, int speed)
{
    int ret = -1;
    rtk_mode_ext_t mode = MODE_EXT_DISABLE;
    rtk_port_mac_ability_t portability;
    rtk_uint32 addr, value;

    portability.forcemode = MAC_FORCE;
    portability.duplex = FULL_DUPLEX;
    portability.link = PORT_LINKUP;
    portability.nway = DISABLED;
    portability.txpause = ENABLED;
    portability.rxpause = ENABLED;

    if (speed == 2500) {
        mode = MODE_EXT_HSGMII;
        portability.speed = PORT_SPEED_2500M;
    }
    else if (speed == 1000) {
        mode = MODE_EXT_SGMII;
        portability.speed = PORT_SPEED_1000M;
    }
    else if (speed == 100) {
        mode = MODE_EXT_SGMII;
        portability.speed = PORT_SPEED_100M;
    }
    else if (speed == 10) {
        mode = MODE_EXT_SGMII;
        portability.speed = PORT_SPEED_10M;
    }
    else {
        mode = MODE_EXT_DISABLE;
        portability.speed = PORT_SPEED_10M;
        portability.link = PORT_LINKDOWN;
    }

    if ((ret = rtk_port_sgmiiNway_set(port, DISABLED)) != RT_ERR_OK) {
        printk("port %d set sgmii nway failed...ret=%d\n", port, ret);
        goto Error;
    }

    if ((ret = rtk_port_macForceLinkExt_set(port, mode, &portability)) != RT_ERR_OK) {
        printk("port %d force external mac link failed...ret=%d\n", port, ret);
        goto Error;
    }

    addr = 0x1322;
    value = 0x2;
    if((ret = rtl8367s_asic_regset(addr, value)) != RT_ERR_OK) {
        printk("set asic reg 0x%x 0x%x failed...ret=%d\n", addr, value, ret);
        goto Error;
    }

    return 0;

Error:
    return ret;
}

static int rtl8367s_proc_sgmii_set(int argc, char *argv[])
{
    int ret = -1;
    rtk_port_t port = 0;
    int speed = 0;

    if (argc < 3)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&port))
        goto Error;

    if (kstrtos32(argv[2], 10, (int *)&speed))
        goto Error;

    if((ret = rtl8367s_sgmii_link_set(port, speed)) != RT_ERR_OK) {
        printk("port %d set speed %d failed...ret=%d\n", port, speed, ret);
        goto Error;
    }

    return 0;

Error:
    printk("Usage: sgmii set <port> <mode>\n");
    return ret;
}

static int rtl8367s_proc_sgmii_get(int argc, char *argv[])
{
    int ret = -1;
    rtk_port_t port = 0;
    rtk_port_mac_ability_t portStatus = {0};

    char *speed_str[] = {"10M", "100M", "1000M", "500M", "2.5G", "None"};
    char *duplex_str[] = {"HD", "FD", "None"};

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&port))
        goto Error;

    if((ret = rtk_port_macStatus_get(port, &portStatus)) != RT_ERR_OK)
    {
        printk("rtk_port_macStatus_get for port %d failed..ret=%d\n", port, ret);
        goto Error;
    }

    printk("[RTL8367S]port %d status: forcemode %u, speed %s duplex %s link %u, nway %d txpause %u rxpause %u\n",
            port, portStatus.forcemode,
            speed_str[portStatus.speed], duplex_str[portStatus.duplex], portStatus.link,
            portStatus.nway, portStatus.txpause, portStatus.rxpause);

#if 1 //debug
    printk("[RTL8367]macStatus for port %u: L2P %u reg 0x%x\n",
                port, rtk_switch_port_L2P_get(port), RTL8367D_REG_PORT0_STATUS+rtk_switch_port_L2P_get(port));
#endif

    return 0;

Error:
    printk("Usage: sgmii get <port>\n");
    return ret;
}

static int rtl8367s_asic_regbits_set_nolock(rtk_uint32 reg, rtk_uint32 bits, rtk_uint32 value)
{
    int ret = -1;

#if defined(CONFIG_TP_EXT_SWITCH_RTL8367_ALL)
    /* Check initialization state */
    RTK_CHK_INIT_STATE();

    //printk("phyreset: addr:0x%x value:0x%x chip:%d\n", addr, value, g_switch_chip);
    if (g_switch_chip == CHIP_RTL8367D)
    {
        if ((ret = rtl8367d_setAsicRegBits(reg, bits, value)) != RT_ERR_OK) {
            goto Error;
        }
    }
    else if (g_switch_chip == CHIP_RTL8367C)
    {
        if ((ret = rtl8367c_setAsicRegBits(reg, bits, value)) != RT_ERR_OK) {
            goto Error;
        }
    }
    else
    {
        printk("unknown switch_type %d.\n", g_switch_chip);
        goto Error;
    }
#endif

    return 0;

Error:
    return ret;
}

static int rtl8367s_asic_regbits_set(rtk_uint32 reg, rtk_uint32 bits, rtk_uint32 value)
{
    rtk_api_ret_t retVal;

    RTK_API_LOCK();
    retVal = rtl8367s_asic_regbits_set_nolock(reg, bits, value);
    RTK_API_UNLOCK();

    return retVal;
}

static int rtl8367s_proc_sgmii_regbits_set(int argc, char *argv[])
{
    int ret = -1;
    rtk_uint32 addr = 0;
    rtk_uint32 value = 0;
    rtk_uint32 regBits = 0;

    if (argc < 4)
        goto Error;

    if (kstrtos32(argv[1], 16, &addr))
        goto Error;

    if (kstrtos32(argv[2], 16, &regBits))
        goto Error;

    if (kstrtos32(argv[3], 16, &value))
        goto Error;

    if((ret = rtl8367s_asic_regbits_set(addr, regBits, value))!= RT_ERR_OK) {
        printk("set asic regbits 0x%x 0x%x 0x%x failed...ret=%d\n", addr, regBits, value, ret);
        goto Error;
    }

    return 0;

Error:
    printk("Usage: sgmii regbits <addr> <bits> <value>\n");
    return ret;
}

static int rtl8367s_proc_sgmii_all(int argc, char *argv[])
{
    int ret = -1;

    if (argc < 2)
        goto Error;

    if(!strcmp(argv[1], "set")) {
        return rtl8367s_proc_sgmii_set(--argc, ++argv);
    } else if(!strcmp(argv[1], "get")) {
        return rtl8367s_proc_sgmii_get(--argc, ++argv);
    } else if(!strcmp(argv[1], "regbits")) {
        return rtl8367s_proc_sgmii_regbits_set(--argc, ++argv);
    } else {
        return rtl8367s_proc_sgmii(argc, argv);
    }

Error:
    printk("Usage: sgmii set|get|regbits|<mode> [<mode>]\n");
    return ret;
}

static int rtl8367s_proc_rgmii(int argc, char *argv[])
{
    int ret = -1;
    rtk_mode_ext_t mode = MODE_EXT_DISABLE;
    rtk_port_mac_ability_t portability;

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&mode))
        goto Error;

    printk("[LEO]rtl8367s_proc_rgmii set");
    if (mode) {
        mode = MODE_EXT_RGMII;
    }
    
    portability.speed = PORT_SPEED_1000M;
    
    portability.forcemode = MAC_FORCE;
    portability.duplex = FULL_DUPLEX;
    portability.link = PORT_LINKUP;
    portability.nway = DISABLED;
    portability.txpause = ENABLED;
    portability.rxpause = ENABLED;

    if ((ret = rtk_port_rgmiiDelayExt_set(EXT_PORT1, 1, 0)) != RT_ERR_OK) {
        printk("set rgmii Delay failed...ret=%d\n", ret);
        goto Error;;
    }
    if ((ret = rtk_port_macForceLinkExt_set(EXT_PORT1, mode, &portability)) != RT_ERR_OK) {
        printk("force external mac link failed...ret=%d\n", ret);
        goto Error;
    }

    return 0;

Error:
    printk("Usage: y=rgmii <mode>\n");
    return ret;
}

static int rtl8367s_proc_regset(int argc, char *argv[])
{
    int ret = -1;
    rtk_uint32 port = 0;
    rtk_uint32 reg = 0;
    rtk_uint32 data = 0;

    if (argc < 4)
        goto Error;

    if (kstrtos32(argv[1], 10, &port))
        goto Error;

    if (kstrtos32(argv[2], 10, &reg))
        goto Error;
        
    if (kstrtos32(argv[3], 16, &data))
        goto Error;

    if ((ret = rtk_port_phyReg_set(port, reg, data)) != RT_ERR_OK) {
        printk("set port:%d register:%d data:%x failed...ret=%d\n", port, reg, data, ret);
        goto Error;;
    }

    return 0;

Error:
    printk("Usage: regset <port> <register> <data>\n");
    return ret;
}
static int rtl8367s_proc_regget(int argc, char *argv[])
{
    int ret = -1;
    rtk_uint32 port = 0;
    rtk_uint32 reg = 0;
    rtk_uint32 data = 0;

    if (argc < 3)
        goto Error;

    if (kstrtos32(argv[1], 10, &port))
        goto Error;
    
    if (kstrtos32(argv[2], 10, &reg))
        goto Error;

    if ((ret = rtk_port_phyReg_get(port, reg, &data)) != RT_ERR_OK) {
        printk("get port:%d register:%d failed...ret=%d\n", port, reg, ret);
        goto Error;;
    }

    printk("port=%d register=%d data=%x\n", port, reg, data);
    return 0;

Error:
    printk("Usage: regget <port> <register>\n");
    return ret;
}

static int rtl8367s_proc_pause_set(int argc, char *argv[])
{
    int ret = -1;
    rtk_port_phy_ability_t ability = {0};
    rtk_port_t port = UTP_PORT0;
    rtk_int32 val = -1;

    if (argc < 3)
        goto Error;

    if (kstrtos32(argv[1], 16, (int *)&port))
        goto Error;

    if (kstrtos32(argv[2], 16, (int *)&val))
        goto Error;

    if ((ret = rtk_port_phyAutoNegoAbility_get(port, &ability)) != RT_ERR_OK) {
        printk("get phyAutoNegoAbility failed...ret=%d\n", ret);
        goto Error;
    }

    ability.FC = 0;
    ability.AsyFC = 0;
    switch(val) {
        case PAUSE_FLOW_CTRL_NONE:
            break;
        case PAUSE_FLOW_CTRL_BOTH:
            ability.FC = 1;
            break;
        case PAUSE_FLOW_CTRL_TX:
            ability.AsyFC = 1;
            break;
        case PAUSE_FLOW_CTRL_RX:
            ability.FC = 1;
            ability.AsyFC = 1;
            break;
        default:
            break;
    }

    if ((ret = rtk_port_phyAutoNegoAbility_set(port, &ability)) != RT_ERR_OK) {
        printk("set phyAutoNegoAbility failed...ret=%d\n", ret);
        goto Error;
    }

    return 0;

Error:
    printk("Usage: pause set <port> <val>\n"
        "          val = 0-None, 1-Auto, 2-Both, 3-Tx only, 4-Rx only\n");
    return ret;
}

static int rtl8367s_proc_pause_get(int argc, char *argv[])
{
    int ret = -1;
    rtk_port_phy_ability_t ability = {0};
    rtk_port_t port = UTP_PORT0;

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 16, (int *)&port))
        goto Error;

    if ((ret = rtk_port_phyAutoNegoAbility_get(port, &ability)) != RT_ERR_OK) {
        printk("get phyAutoNegoAbility failed...ret=%d\n", ret);
        goto Error;
    }

    if(ability.FC && !ability.AsyFC)
    {
        printk("Both Tx and Rx Pause Enabled\n");
    }
    else if(!ability.FC && ability.AsyFC)
    {
        printk("Tx Pause Enabled\n");
    }
    else if(ability.FC && ability.AsyFC)
    {
        printk("Rx Pause Enabled\n");
    }
    else
    {
        printk("Pause Disabled\n");
    }

    return 0;

Error:
    printk("Usage: pause get <port>\n");
    return ret;
}

static int rtl8367s_proc_pause(int argc, char *argv[])
{
    int ret = -1;

    if (argc < 2)
        goto Error;

    switch (argv[1][0]) {
    case 's':
        return rtl8367s_proc_pause_set(--argc, ++argv);
        break;
    case 'g':
        return rtl8367s_proc_pause_get(--argc, ++argv);
        break;
    default:
        break;
    }

Error:
    printk("Usage: pause set|get\n");
    return ret;
}

static int rtl8367s_proc_eee_set(int argc, char *argv[])
{
    int ret = -1;
    rtk_port_t port = UTP_PORT0;
    rtk_enable_t enable = RTK_ENABLE_END;

    if (argc < 3)
        goto Error;

    if (kstrtos32(argv[1], 16, (int *)&port))
        goto Error;

    if (kstrtos32(argv[2], 16, (int *)&enable))
        goto Error;

    if ((ret = rtk_eee_portEnable_set(port, enable)) != RT_ERR_OK) {
        printk("set eee portEnable failed...ret=%d\n", ret);
        goto Error;
    }

    return 0;

Error:
    printk("Usage: eee set <port> <mode>\n");
    return ret;
}

static int rtl8367s_proc_eee_get(int argc, char *argv[])
{
    int ret = -1;
    rtk_port_t port = UTP_PORT0;
    rtk_enable_t enable = RTK_ENABLE_END;
    
    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 16, (int *)&port))
        goto Error;

    if ((ret = rtk_eee_portEnable_get(port, &enable)) != RT_ERR_OK) {
        printk("get eee portEnable failed...ret=%d\n", ret);
        goto Error;
    }

    printk("enable=0x%x\n", enable);
    
    return 0;

Error:
    printk("Usage: eee get <port>\n");
    return ret;
}

static int rtl8367s_proc_eee(int argc, char *argv[])
{
    int ret = -1;

    if (argc < 2)
        goto Error;

    switch (argv[1][0]) {
    case 's':
        return rtl8367s_proc_eee_set(--argc, ++argv);
        break;
    case 'g':
        return rtl8367s_proc_eee_get(--argc, ++argv);
        break;
    default:
        break;
    }

Error:
    printk("Usage: eee set|get\n");
    return ret;
}


static int rtl8367s_proc_autonego_set(int argc, char *argv[])
{
    int ret = -1;
    rtk_port_t port = UTP_PORT0;
    rtk_port_phy_ability_t ability;
    
    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 16, (int *)&port))
        goto Error;

    memset(&ability, 0, sizeof(rtk_port_phy_ability_t));

    ability.Full_1000=1;
    ability.FC=1;
    ability.AsyFC=1;
    
    if ((ret = rtk_port_phyAutoNegoAbility_set(port, &ability)) != RT_ERR_OK) {
        printk("set port %d auto nego failed...ret=%d\n", port,ret);
        goto Error;
    }
    
    return 0;

Error:
    printk("Usage: anset <port>\n");
    return ret;
}

static int rtl8367s_proc_autonego_get(int argc, char *argv[])
{
    int ret = -1;
    rtk_port_t port = UTP_PORT0;
    rtk_port_phy_ability_t ability;
    
    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 16, (int *)&port))
        goto Error;

    memset(&ability, 0, sizeof(rtk_port_phy_ability_t));
    
    if ((ret = rtk_port_phyAutoNegoAbility_get(port, &ability)) != RT_ERR_OK) {
        printk("get port %d auto nego failed...ret=%d\n", port,ret);
        goto Error;
    }

    printk("ability.Full_1000=0x%x\n", ability.Full_1000);
    printk("ability.FC=0x%x\n", ability.FC);
    printk("ability.AsyFC=0x%x\n", ability.AsyFC);
    
    return 0;

Error:
    printk("Usage: anget <port>\n");
    return ret;
}

static int rtl8367s_proc_autonego(int argc, char *argv[])
{
    int ret = -1;

    if (argc < 2)
        goto Error;

    switch (argv[1][0]) {
    case 's':
        return rtl8367s_proc_autonego_set(--argc, ++argv);
        break;
    case 'g':
        return rtl8367s_proc_autonego_get(--argc, ++argv);
        break;
    default:
        break;
    }

Error:
    printk("Usage: autonego set|get\n");
    return ret;
}

static void rtl8367s_gpio_reset(int gpio_num)
{
    printk("[%s:%d] TP_EXT_SWITCH reset gpio %d\n", __FUNCTION__, __LINE__, gpio_num);
    gpio_direction_output(gpio_num, 1);
    msleep(500);
    gpio_set_value(gpio_num, 0);
    msleep(200);
    gpio_set_value(gpio_num, 1);
    msleep(1000);
}

static int rtl8367s_proc_phy_reset_gpio(int argc, char *argv[])
{
    int ret = -1;
    int gpio_num = 0;

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&gpio_num))
        goto Error;

    rtl8367s_gpio_reset(gpio_num);

    return 0;

Error:
    printk("Usage: reset gpio <gpio_num>\n");
    return ret;
}

static int rtl8367s_proc_phy_reset_reinit(int argc, char *argv[])
{
    int ret = -1;

    printk("[%s:%d] to reinit external switch rtl8367s \n", __FUNCTION__, __LINE__);

    if ((ret = rtk_switch_init()) != RT_ERR_OK) {
        printk("initial external switch rtl8367s failed...ret=%d\n", ret);
        goto Error;
    }

    if ((ret = rtl8367s_sgmii_link_set(EXT_PORT0, 2500)) != RT_ERR_OK) {
        printk("port %d link set failed...ret=%d\n", EXT_PORT0, ret);
        goto Error;
    }

    if ((ret = rtk_vlan_init()) != RT_ERR_OK) {
        printk("init vlan failed...ret=%d\n", ret);
        goto Error;
    }

    printk("rtl8367s initial done!\n");
    return 0;

Error:
    printk("Usage: reset reinit\n");
    return ret;
}

static int rtl8367s_proc_phy_reset_full(int argc, char *argv[])
{
    int ret = -1;
    int gpio_num = 0;

    if (argc < 2)
        goto Error;

    if (kstrtos32(argv[1], 10, (int *)&gpio_num))
        goto Error;

    rtl8367s_gpio_reset(gpio_num);
    msleep(1000);
    rtl8367s_proc_phy_reset_reinit(--argc, ++argv);

    return 0;

Error:
    printk("Usage: reset full <gpio_num>\n");
    return ret;
}

static int rtl8367s_proc_phy_reset_all(int argc, char *argv[])
{
    int ret = -1;

    if (argc < 2) {
        return rtl8367s_proc_phy_reset(argc, argv);
    }

    if(!strcmp(argv[1], "gpio")) {
        return rtl8367s_proc_phy_reset_gpio(--argc, ++argv);
    } else if(!strcmp(argv[1], "reinit")) {
        return rtl8367s_proc_phy_reset_reinit(--argc, ++argv);
    } else if(!strcmp(argv[1], "full")) {
        return rtl8367s_proc_phy_reset_full(--argc, ++argv);
    } else {
        goto Error;
    }

Error:
    printk("Usage: reset [gpio <gpio_num>|reinit|full]\n");
    return ret;
}

static int rtl8367s_proc_lut_get(int argc, char *argv[])
{
    rtk_uint32 address = 0;
    rtk_l2_ucastAddr_t ucastAddr = {0};

    printk("[EXTSW]LUT unicast entrys:\n");
    while(1)
    {
        if(RT_ERR_OK != rtk_l2_addr_next_get(READMETHOD_NEXT_L2UC, UTP_PORT0, &address, &ucastAddr))
        {
            printk("rtk_l2_addr_next_get error %u\n",address);
            break;
        }
        printk(
            "%d) mac=%02x-%02x-%02x-%02x-%02x-%02x, ivl=%d, cvid=%d, fid=%d, efid=%d, port=%d, "
            "auth=%04x, static=%d, priority=%d, fwd_pri_en=%d\n", 
            ucastAddr.address,
            ucastAddr.mac.octet[0],
            ucastAddr.mac.octet[1],
            ucastAddr.mac.octet[2],
            ucastAddr.mac.octet[3],
            ucastAddr.mac.octet[4],
            ucastAddr.mac.octet[5],
            ucastAddr.ivl,
            ucastAddr.cvid,
            ucastAddr.fid,
            ucastAddr.efid,
            ucastAddr.port,
            //ucastAddr.sa_block,
            //ucastAddr.da_block,
            ucastAddr.auth,
            ucastAddr.is_static,
            ucastAddr.priority,
            //ucastAddr.sa_pri_en,
            ucastAddr.fwd_pri_en);

        address++;
    }

    return 0;
}

static int rtl8367s_proc_lut_set(int argc, char *argv[])
{
    int ret = -1;
    struct net_device *br_dev = NULL;
    static char* br_name = "br-lan";
    rtk_l2_ucastAddr_t l2_entry = {0};
    rtk_mac_t mac = {0};

    if (argc < 2) {
        goto Error;
    }

    if(!strcmp(argv[1], "br-lan")) {
        memset(&l2_entry, 0x00, sizeof(rtk_l2_ucastAddr_t));
        br_dev = dev_get_by_name(&init_net, br_name);
        if(br_dev) {
            printk("br-lan Mac Addr = %pMF\n", br_dev->dev_addr);
            memcpy(mac.octet, br_dev->dev_addr, ETHER_ADDR_LEN);
            l2_entry.port = EXT_PORT0;
            l2_entry.ivl = 0;
            l2_entry.fid = 0;
            l2_entry.cvid = 0;
            l2_entry.is_static = 1;
            rtk_l2_addr_add(&mac, &l2_entry);
            dev_put(br_dev);
        }
    } else {
        goto Error;
    }

    return 0;

Error:
    printk("Usage: lut set br-lan\n");
    return ret;
}

static int rtl8367s_proc_lut_add(int argc, char *argv[])
{
    int ret = -1;
    int num = 0;
    rtk_l2_ucastAddr_t l2_entry = {0};
    rtk_mac_t mac = {0};
    rtk_uint32 port = 0;
    rtk_uint32 ivl = 0;
    rtk_uint32 vid_fid = 0;
    rtk_uint32 is_static = 0;

    if (argc < 6) {
        goto Error;
    }

    memset(mac.octet, 0, sizeof(mac.octet));
    num = sscanf(argv[1], "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
        &mac.octet[0],&mac.octet[1],&mac.octet[2], &mac.octet[3], &mac.octet[4],&mac.octet[5]);
    if (num != 6)
    {
        goto Error;
    }

    if (kstrtou32(argv[2], 10, (rtk_uint32 *)&port))
        goto Error;

    if (kstrtou32(argv[3], 10, (rtk_uint32 *)&ivl))
        goto Error;

    if (kstrtou32(argv[4], 10, (rtk_uint32 *)&vid_fid))
        goto Error;

    if (kstrtou32(argv[5], 10, (rtk_uint32 *)&is_static))
        goto Error;

    memset(&l2_entry, 0x00, sizeof(rtk_l2_ucastAddr_t));
    l2_entry.port = port;
    l2_entry.ivl = ivl;
    /* 
     * see dal_rtl8367d_l2_addr_add
     *   l2Table.cvid_fid    = (pL2_data->ivl ? pL2_data->cvid : pL2_data->fid);
     */
    if(ivl)
    {
        l2_entry.cvid = vid_fid;
    }
    else
    {
        l2_entry.fid = vid_fid;
    }
    l2_entry.is_static = is_static;

    if ((ret = rtk_l2_addr_add(&mac, &l2_entry)) != RT_ERR_OK) {
        printk("rtk_l2_addr_add failed ret = %d\n", ret);
        goto Error;
    }

    return 0;

Error:
    printk("Usage: lut add <mac> <port> <ivl> <vid_fid> <is_static>\n");
    return ret;
}

static int rtl8367s_proc_lut_del(int argc, char *argv[])
{
    int ret = -1;
    rtk_l2_ucastAddr_t ucastAddr = {0};
    rtk_uint32 address = 0;

    if (argc < 2) {
        goto Error;
    }

    if(!strcmp(argv[1], "all")) {
        while(1)
        {
            address=0;
            if(RT_ERR_OK != rtk_l2_addr_next_get(READMETHOD_NEXT_L2UC, UTP_PORT0, &address, &ucastAddr))
            {
                printk("rtk_l2_addr_next_get fail\r\n");
                break;
            }
            rtk_l2_addr_del(&ucastAddr.mac, &ucastAddr);
        }
        printk("rtk_l2_addr_del delete all done\r\n");
    } else if(!strcmp(argv[1], "address")) {
        if (argc < 3) {
            goto Error;
        }

        if (kstrtou32(argv[2], 10, (rtk_uint32 *)&address))
            goto Error;

        if(RT_ERR_OK != rtk_l2_addr_next_get(READMETHOD_NEXT_L2UC, UTP_PORT0, &address, &ucastAddr))
        {
            printk("rtk_l2_addr_next_get fail\r\n");
            goto Error;
        }
        rtk_l2_addr_del(&ucastAddr.mac, &ucastAddr);

        printk("rtk_l2_addr_del %02x-%02x-%02x-%02x-%02x-%02x done\r\n",
            ucastAddr.mac.octet[0], ucastAddr.mac.octet[1], ucastAddr.mac.octet[2], \
            ucastAddr.mac.octet[3], ucastAddr.mac.octet[4], ucastAddr.mac.octet[5]);
    } else {
        goto Error;
    }

    return 0;

Error:
    printk("Usage: lut del all|[address <address>]\n");
    return ret;
}

static int rtl8367s_proc_lut(int argc, char *argv[])
{
    int ret = -1;

    if (argc < 2) {
        goto Error;
    }

    if(!strcmp(argv[1], "get")) {
        return rtl8367s_proc_lut_get(--argc, ++argv);
    } else if(!strcmp(argv[1], "set")) {
        return rtl8367s_proc_lut_set(--argc, ++argv);
    } else if(!strcmp(argv[1], "add")) {
        return rtl8367s_proc_lut_add(--argc, ++argv);
    } else if(!strcmp(argv[1], "del")) {
        return rtl8367s_proc_lut_del(--argc, ++argv);
    } else {
        goto Error;
    }

Error:
    printk("Usage: lut get|set|add|del\n");
    return ret;
}

static struct proc_cmd_ops rtl8367s_command_entries[] = {
    { .name = "vlan", .do_command = rtl8367s_proc_vlan},
    { .name = "pvid", .do_command = rtl8367s_proc_pvid},
    { .name = "ptype", .do_command = rtl8367s_proc_ptype},
    { .name = "port", .do_command = rtl8367s_proc_port},
    { .name = "reset", .do_command = rtl8367s_proc_phy_reset_all},
    { .name = "gregset", .do_command = rtl8367s_proc_gregset},
    { .name = "gregget", .do_command = rtl8367s_proc_gregget},
    { .name = "sgmii", .do_command = rtl8367s_proc_sgmii_all},
    { .name = "rgmii", .do_command = rtl8367s_proc_rgmii},
    { .name = "regset", .do_command = rtl8367s_proc_regset},
    { .name = "regget", .do_command = rtl8367s_proc_regget},
    { .name = "pause", .do_command = rtl8367s_proc_pause},
    { .name = "eee", .do_command = rtl8367s_proc_eee},
    { .name = "lut", .do_command = rtl8367s_proc_lut},
    { .name = "autonego", .do_command = rtl8367s_proc_autonego},
    { .name = "svlan", .do_command = rtl8367s_proc_svlan},
};

static struct proc_cmd_table rtl8367s_command_table = {
    .module_name = "RTL8367S",
    .size = ARRAY_SIZE(rtl8367s_command_entries),
    .ops = rtl8367s_command_entries
};

static int rtl8367s_proc_phyStatus_get(struct seq_file *s, void *unused)
{
    int ret = -1;
    rtk_uint32 port = 0;
    rtk_port_linkStatus_t pLinkStatus[4] = {PORT_LINKSTATUS_END, PORT_LINKSTATUS_END, PORT_LINKSTATUS_END, PORT_LINKSTATUS_END};
    rtk_port_speed_t pSpeed[4] = {PORT_SPEED_END, PORT_SPEED_END, PORT_SPEED_END, PORT_SPEED_END};
    rtk_port_duplex_t pDuplex[4] = {PORT_DUPLEX_END, PORT_DUPLEX_END, PORT_DUPLEX_END, PORT_DUPLEX_END};

    char *speed_str[] = {"10M", "100M", "1000M", "500M", "2.5G", "None"};
    char *duplex_str[] = {"HD", "FD", "None"};

    for (port = 0; port < 4; port++) {
        if ((ret = rtk_port_phyStatus_get(port, &pLinkStatus[port], &pSpeed[port], &pDuplex[port])) != RT_ERR_OK) {
            printk("get portStatus failed...ret=%d\n", ret);
            goto Error;
        }
    }

    for (port = 0; port < 4; port++) {
        seq_printf(s, "%u ", pLinkStatus[port]);
    }
    seq_printf(s, "\n");

    for (port = 0; port < 4; port++) {
        seq_printf(s, "%s ", speed_str[pSpeed[port]]);
    }
    seq_printf(s, "\n");

    for (port = 0; port < 4; port++) {
        seq_printf(s, "%s ", duplex_str[pDuplex[port]]);
    }
    seq_printf(s, "\n");

    return 0;

Error:
    printk("Usage: phyStatus <portid>\n");
    return ret;
}

static int rtl8367s_proc_open(struct inode *inode, struct file *file)
{
    return single_open(file, rtl8367s_proc_phyStatus_get, file->f_path.dentry->d_iname);
}

static const struct file_operations rtl8367s_proc_fops = {  
    .open       = rtl8367s_proc_open,
    .read       = seq_read,
    .llseek     = seq_lseek,
    .release    = single_release,
};

int phy_dev_polarity_compat(phy_dev_t *phy_dev)
{
    int ret = 0;
    rtk_uint32 addr = 0x1322;
    rtk_uint32 value = 0x2;

    if (!phy_dev->xfi_tx_polarity_inverse || !phy_dev->xfi_rx_polarity_inverse)
    {
        return 0;
    }

    if (phy_dev->xfi_tx_polarity_inverse)
        printk("Recovery XFI Tx Polarity of PHY %s at %d\n", phy_dev_get_phy_name(phy_dev), phy_dev->addr);
    phy_dev_xfi_tx_polarity_set(phy_dev, 0);

    if (phy_dev->xfi_rx_polarity_inverse)
        printk("Recovery XFI Rx Polarity of PHY %s at %d\n", phy_dev_get_phy_name(phy_dev), phy_dev->addr);
    phy_dev_xfi_rx_polarity_set(phy_dev, 0);

    printk("Set Polarity of PHY %d at rtl8367 side\n", phy_dev->addr);

    addr = 0x6602;
    value = 0x1703;
    if((ret = rtl8367s_asic_regset(addr, value))!= RT_ERR_OK) {
        goto Error;
    }

    addr = 0x6601;
    value = 0x0000;
    if((ret = rtl8367s_asic_regset(addr, value))!= RT_ERR_OK) {
        goto Error;
    }

    addr = 0x6600;
    value = 0x00cf;
    if((ret = rtl8367s_asic_regset(addr, value))!= RT_ERR_OK) {
        goto Error;
    }

    return ret;

Error:
    return -1;
}

void phy_dev_2p5_align_compat(phy_dev_t *phy_dev)
{
    /* see CS00012318181, done in PHY FW later */
    phy_bus_c45_write(phy_dev, 0x1e, 0x4111, 0x2004);
    phy_bus_c45_write(phy_dev, 0x03, 0x80e8, 0x0a1b);
    phy_bus_c45_write(phy_dev, 0x1e, 0x4111, 0x1);
}

void rtl8367s_extphy_link_change_cb(void *ctx)
{
    int ret = 0;
    phy_dev_t *phy_dev = ctx;
    rtk_mode_ext_t mode = MODE_EXT_DISABLE;
    rtk_port_mac_ability_t portability;
#if 0
    rtk_enable_t enable = DISABLED;
#endif
    rtk_uint32 addr, value;

    printk("[%s:%d]phy_dev(0x%p) link changed: link %d speed %d duplex %d\n", __FUNCTION__, __LINE__,
            phy_dev, phy_dev->link, phy_dev->speed, phy_dev->duplex);

#if 0
    if ((ret = rtk_port_phyEnableAll_set(enable)) != RT_ERR_OK) {
        printk("set phyEnableAll %d failed...ret=%d\n", enable, ret);
        goto Error;
    }
#endif

    if(phy_dev->link)
    {
        switch(phy_dev->speed)
        {
            case PHY_SPEED_2500:
                mode = MODE_EXT_HSGMII;
                portability.speed = PORT_SPEED_2500M;
                break;
            case PHY_SPEED_1000:
                mode = MODE_EXT_SGMII;
                portability.speed = PORT_SPEED_1000M;
                break;
            case PHY_SPEED_100:
                mode = MODE_EXT_SGMII;
                portability.speed = PORT_SPEED_100M;
                break;
            case PHY_SPEED_10:
                mode = MODE_EXT_SGMII;
                portability.speed = PORT_SPEED_10M;
                break;
            default:
                printk("[%s:%d]Unsupported speed %d\n", __FUNCTION__, __LINE__, phy_dev->speed);
                return;
        }

        portability.forcemode = MAC_FORCE;
        portability.duplex = FULL_DUPLEX;
        portability.link = PORT_LINKUP;
        portability.nway = DISABLED;
        portability.txpause = ENABLED;
        portability.rxpause = ENABLED;

        if ((ret = rtk_port_sgmiiNway_set(EXT_PORT1, DISABLED)) != RT_ERR_OK) {
            printk("port %d set sgmii nway failed...ret=%d\n", EXT_PORT1, ret);
            goto Error;
        }

        if ((ret = rtk_port_macForceLinkExt_set(EXT_PORT1, mode, &portability)) != RT_ERR_OK) {
            printk("port %d force external mac link failed...ret=%d\n", EXT_PORT1, ret);
            goto Error;
        }

        printk("[%s:%d]set port %d to mode %d speed %d done\n", __FUNCTION__, __LINE__,
                EXT_PORT1, mode, portability.speed);
    }
    else
    {
        portability.forcemode = MAC_NORMAL;
        portability.speed = PORT_SPEED_10M;
        portability.duplex = FULL_DUPLEX;
        portability.link = PORT_LINKDOWN;
        portability.nway = DISABLED;
        portability.txpause = DISABLED;
        portability.rxpause = DISABLED;

        if ((ret = rtk_port_macForceLinkExt_set(EXT_PORT1, mode, &portability)) != RT_ERR_OK) {
            printk("port %d force external mac link failed...ret=%d\n", EXT_PORT1, ret);
            goto Error;
        }
    }

#if 0
    enable = ENABLED;
    if ((ret = rtk_port_phyEnableAll_set(enable)) != RT_ERR_OK) {
        printk("set phyEnableAll %d failed...ret=%d\n", enable, ret);
        goto Error;
    }
#endif

    addr = 0x1322;
    value = 0x2;
    if((ret = rtl8367s_asic_regset(addr, value)) != RT_ERR_OK) {
        printk("set asic reg 0x%x 0x%x failed...ret=%d\n", addr, value, ret);
        goto Error;
    }

Error:
    return;
}
EXPORT_SYMBOL(rtl8367s_extphy_link_change_cb);
#elif defined(CONFIG_TP_EXT_SWITCH_RTL8372)

#define EXT_SWITCH_PROC_FILE                "rtl8372vb"

static struct proc_dir_entry *rtl8372_proc_file = NULL;

typedef enum {
	PORT_IDX0 = 0,
	PORT_IDX1 = 1,
	PORT_IDX2 = 2,
	PORT_IDX3 = 3,
	PORT_MAX_NUM,
} port_idx;

static const rtk_port_t rtl8372vb_utp_port[PORT_MAX_NUM] = {
	UTP_PORT4,
	UTP_PORT5,
	UTP_PORT6,
	UTP_PORT7,
};

static ssize_t rtl8372vb_vlan_write(struct file *filp, const char __user *ubuf,	
	size_t usize, loff_t * off)
{
		int ret = -1;
		//rtk_enable_t enable = RTK_ENABLE_END;
		rtk_uint32 port = 0;
		rtk_vlan_acceptFrameType_t type = ACCEPT_FRAME_TYPE_ALL;
		rtk_vlan_t vid = 0;
		rtk_vlan_entry_t vlanCfg;
		rtk_uint32 member = 0;
		rtk_uint32 untag = 0;
		rtk_vlan_entry_t vlan;
		char buf[16] = {0};
		char *pBuf = NULL;
		char *cmd = NULL;
		int cmdLen = 0;
		char *substr = NULL;


		char val_string[128] = {0};

		if (usize > sizeof(val_string) - 1)
			return -EINVAL;
		if (copy_from_user(val_string, ubuf, usize))
			return -EFAULT;

		printk("cmd is %s\n", val_string);

		switch (val_string[0]) {
		case 'i':
			cmd = "init";
			cmdLen = strlen(cmd);
			if (strncmp(val_string, cmd, cmdLen) != 0) {
				goto usage;
			}
			
			if ((ret = rtk_vlan_init()) != RT_ERR_OK) {
				printk("init vlan failed...ret=%d\n", ret);
				goto Error;
			}
			
			for (port = 0; port < UTP_PORT9; port++) {
				if ((ret = rtk_vlan_portAcceptFrameType_set(port, type)) != RT_ERR_OK) {
					printk("set portAcceptFrameType failed...ret=%d\n", ret);
					goto Error;
				}
			}
			
			break;
		case 'r':
			cmd = "reset";
			cmdLen = strlen(cmd);
			if (strncmp(val_string, cmd, cmdLen) != 0) {
				goto usage;
			}
			
			if ((ret = rtk_vlan_reset()) != RT_ERR_OK) {
				printk("reset vlan failed...ret=%d\n", ret);
				goto Error;
			}
			
			break;
		case 'g':
			cmd = "get";
			cmdLen = strlen(cmd);
			if (strncmp(val_string, cmd, cmdLen) != 0) {
				goto usage;
			}
			
			cmdLen += 1;
			if (copy_from_user(buf, ubuf + cmdLen, usize - cmdLen)) {
				printk("copy_from_user failed...\n");
				goto Error;
			}
	
			pBuf = buf;
			substr = strsep(&pBuf, " ");
			if (!substr) {
				goto usage;
			}

			if(kstrtouint(substr, 0, &vid))
			{
				printk("error!!!!\n");
				goto Error;
			}
			
			if ((ret = rtk_vlan_get(vid, &vlanCfg)) != RT_ERR_OK) {
				printk("get vlan %d failed...ret=%d\n", vid, ret);
				goto Error;
			}
	
			printk("mbr=%x\n", vlanCfg.mbr.bits[0]);
			printk("untag=%x\n", vlanCfg.untag.bits[0]);
			printk("fid_msti=%hu\n", vlanCfg.fid_msti);
			printk("ivl_svl=%hu\n", vlanCfg.ivl_svl);
			
			break;
		case 's':
			cmd = "set";
			cmdLen = strlen(cmd);
			if (strncmp(val_string, cmd, cmdLen) != 0) {
				goto usage;
			}
	
			cmdLen += 1;
			if (copy_from_user(buf, ubuf + cmdLen, usize - cmdLen)) {
				printk("copy_from_user failed...\n");
				goto Error;
			}
	
			pBuf = buf;
			substr = strsep(&pBuf, " ");
			if (!substr) {
				goto usage;
			}
			if (kstrtouint(substr, 0, &vid))
				goto Error;

			substr = strsep(&pBuf, " ");
			if (!substr || !pBuf) {
				goto usage;
			}

			if (kstrtouint(substr, 0, &member))
				goto Error;

			if (kstrtouint(pBuf, 0, &untag))
				goto Error;	
	
			memset(&vlan, 0x0, sizeof(rtk_vlan_entry_t));
			//vlan.ivl_en = ENABLED;
			vlan.ivl_svl = ENABLED;
			for (port = UTP_PORT0; port < RTK_PORT_MAX; port++) {
				if (member & (0x1 << port)) {
					RTK_PORTMASK_PORT_SET(vlan.mbr, port);
				}
			}
			
			for (port = UTP_PORT0; port < RTK_PORT_MAX; port++) {
				if (untag & (0x1 << port)) {
					RTK_PORTMASK_PORT_SET(vlan.untag, port);
				}
			}
			
			if ((ret = rtk_vlan_set(vid, &vlan)) != RT_ERR_OK) {
				printk("set vlan %d failed...ret=%d\n", vid, ret);
				goto Error;
			}
			
			break;
		default:
	usage:
			printk("Unknown cmd, vlan support list:\n");
			printk("init\nreset\nget <vid>\nset <vid> <membermap> <untagmap>\n");
			break;
		}
	
	Error:
		return usize;
}

static struct file_operations rtl8372vb_vlan_fops = {
	.owner		= THIS_MODULE,
	.open		= NULL,
	.read		= NULL,
	.write		= rtl8372vb_vlan_write,
	.llseek 	= NULL,  
	.release	= NULL,
};

static ssize_t rtl8372vb_port_write(struct file *filp, const char __user *ubuf,
				size_t usize, loff_t *off)
{
	int ret = -1;
	rtk_enable_t enable = RTK_ENABLE_END;
	rtk_uint32 portid = 0;
	rtk_vlan_acceptFrameType_t type = ACCEPT_FRAME_TYPE_END;
	rtk_vlan_t pvid = 0;
	char buf[16] = {0};
	char *pBuf = NULL;
	char *cmd = NULL;
	int cmdLen = 0;
	int preCmdLen = 0;
	char *substr = NULL;
	rtk_port_status_t status_test;
	char val_string[128] = {0};
	rtk_uint32 port = 0;
	rtk_uint32 member = 0;
	rtk_uint32 ming_port = 0;
	rtk_uint32 mred_port = 0;
	rtk_uint32 isolation = 0;
	rtk_port_mir_set_t mirset;
	rtk_portmask_t servicePort;

	if (usize > sizeof(val_string) - 1)
		return -EINVAL;
	if (copy_from_user(val_string, ubuf, usize))
		return -EFAULT;

	printk("cmd is %s\n", val_string);

	switch (val_string[1]) {
	case 'h':
		cmd = "show";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			goto usage;
		}
		
		cmdLen += 1;
		if (copy_from_user(buf, ubuf + cmdLen, usize - cmdLen)) {
			printk("copy_from_user failed...\n");
			goto Error;
		}

		pBuf = buf;
		substr = strsep(&pBuf, " ");
		if (!substr) {
			goto usage;
		}

		if(kstrtouint(substr, 0, &port))
		{
			printk("error!!!!\n");
			goto Error;
		}
		
		if(RT_ERR_OK != rtk_port_macStatus_get(port, &status_test))
		{
			PRINT("rtk_port_macStatus_get error!!");
			goto Error;
		}

		printk("eee=%d\n", status_test.eee);
		printk("duplex=%d\n", status_test.duplex);
		printk("link=%d\n", status_test.link);
		printk("speed=%d\n", status_test.speed);
		printk("txpause=%d\n", status_test.txpause);
		printk("rxpause=%d\n", status_test.rxpause);
		printk("media=%d\n", status_test.media);
		break;
	case 'v':
		cmd = "pvid";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			goto usage;
		}
		preCmdLen = cmdLen;

		preCmdLen += 1;
		cmd = "get";
		cmdLen = strlen(cmd);
		if (strncmp(val_string + preCmdLen, cmd, cmdLen) == 0) {
			preCmdLen += cmdLen;
			preCmdLen += 1;

			if (copy_from_user(buf, ubuf + preCmdLen, usize - preCmdLen)) {
				printk("copy_from_user failed...\n");
				goto Error;
			}

			pBuf = buf;
			substr = strsep(&pBuf, " ");
			if (!substr) {
				goto usage;
			}

			if (kstrtouint(substr, 0, &portid))
				goto Error;

			if ((ret = rtk_vlan_portPvid_get(portid, &pvid)) != RT_ERR_OK) {
				printk("get portPvid failed...ret=%d\n", ret);
				goto Error;
			}
		
			printk("pvid=%u\n", pvid);
		}
		else {
			cmd = "set";
			cmdLen = strlen(cmd);
			if (strncmp(val_string + preCmdLen, cmd, cmdLen) == 0) {
				preCmdLen += cmdLen;
				preCmdLen += 1;

				if (copy_from_user(buf, ubuf + preCmdLen, usize - preCmdLen)) {
					printk("copy_from_user failed...\n");
					goto Error;
				}

				pBuf = buf;
				substr = strsep(&pBuf, " ");
				if (!substr) {
					goto usage;
				}

				if (kstrtouint(substr, 0, &portid))
					goto Error;
				
				substr = strsep(&pBuf, " ");
				if (!substr || !pBuf) {
					goto usage;
				}

				if (kstrtouint(substr, 0, &pvid))
					goto Error;

				if ((ret = rtk_vlan_portPvid_set(portid, pvid)) != RT_ERR_OK) {
					printk("set portPvid failed...ret=%d\n", ret);
					goto Error;
				}
			}
			else {
				goto usage;
			}
		}
		
		break;
	case 't':
		cmd = "ptype";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			goto usage;
		}
		preCmdLen = cmdLen;

		preCmdLen += 1;
		cmd = "get";
		cmdLen = strlen(cmd);
		if (strncmp(val_string + preCmdLen, cmd, cmdLen) == 0) {
			preCmdLen += cmdLen;
			preCmdLen += 1;

			if (copy_from_user(buf, ubuf + preCmdLen, usize - preCmdLen)) {
				printk("copy_from_user failed...\n");
				goto Error;
			}

			pBuf = buf;
			substr = strsep(&pBuf, " ");
			if (!substr) {
				goto usage;
			}

			if (kstrtouint(substr, 0, &portid))
				goto Error;

			if ((ret = rtk_vlan_portAcceptFrameType_get(portid, &type)) != RT_ERR_OK) {
				printk("get portAcceptFrameType failed...ret=%d\n", ret);
				goto Error;
			}

			printk("type=%d\n", type);
		}
		else {
			cmd = "set";
			cmdLen = strlen(cmd);
			if (strncmp(val_string + preCmdLen, cmd, cmdLen) == 0) {
				preCmdLen += cmdLen;
				preCmdLen += 1;

				if (copy_from_user(buf, ubuf + preCmdLen, usize - preCmdLen)) {
					printk("copy_from_user failed...\n");
					goto Error;
				}

				pBuf = buf;
				substr = strsep(&pBuf, " ");
				if (!substr || !pBuf) {
					goto usage;
				}

				if (kstrtouint(substr, 0, &portid))
					goto Error;

				if (kstrtouint(pBuf, 0, &type))
					goto Error;

				if ((ret = rtk_vlan_portAcceptFrameType_set(portid, type)) != RT_ERR_OK) {
					printk("set portAcceptFrameType failed...ret=%d\n", ret);
					goto Error;
				}
			}
			else {
				goto usage;
			}
		}
		
		break;
	case 'r':
		cmd = "green";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			goto usage;
		}
		preCmdLen = cmdLen;

		preCmdLen += 1;
		cmd = "get";
		cmdLen = strlen(cmd);
		if (strncmp(val_string + preCmdLen, cmd, cmdLen) == 0) {
			if ((ret = rtk_switch_greenEthernet_get(&enable)) != RT_ERR_OK) {
				if (ret == RT_ERR_DRIVER_NOT_FOUND) {
					printk("get switch greenEthernet failed...ret=%d(The driver can not found)," 
					"Green Ethernet support is removed in rtl8372vb DAL since switch driver V1.4.1\n", ret);
				}
				else{
					printk("get switch greenEthernet failed...ret=%d\n", ret);
				}
				goto Error;
			}
			printk("greenEthernet.enable=%d\n", enable);
		}
		else {
			cmd = "set";
			cmdLen = strlen(cmd);
			if (strncmp(val_string + preCmdLen, cmd, cmdLen) == 0) {
				preCmdLen += cmdLen;
				preCmdLen += 1;

				if (copy_from_user(buf, ubuf + preCmdLen, usize - preCmdLen)) {
					printk("copy_from_user failed...\n");
					goto Error;
				}

				pBuf = buf;
				if (!pBuf) {
					goto usage;
				}

				if (kstrtouint(pBuf, 0, &enable))
					goto Error;

				if ((ret = rtk_switch_greenEthernet_set(enable)) != RT_ERR_OK) {
					if (ret == RT_ERR_DRIVER_NOT_FOUND) {
						printk("set switch greenEthernet failed...ret=%d(The driver can not found)," 
						"Green Ethernet support is removed in rtl8372vb DAL since switch driver V1.4.1\n", ret);
					}
					else{
						printk("set switch greenEthernet failed...ret=%d\n", ret);
					}
					goto Error;
				}
			}
			else {
				goto usage;
			}
		}
		
		break;
	case 's':
		cmd = "iso";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			goto usage;
		}
		preCmdLen = cmdLen;

		preCmdLen += 1;
		cmd = "get";
		cmdLen = strlen(cmd);
		if (strncmp(val_string + preCmdLen, cmd, cmdLen) == 0) {
			preCmdLen += cmdLen;
			preCmdLen += 1;

			if (copy_from_user(buf, ubuf + preCmdLen, usize - preCmdLen)) {
				printk("copy_from_user failed...\n");
				goto Error;
			}

			pBuf = buf;
			substr = strsep(&pBuf, " ");
			if (!substr) {
				goto usage;
			}

			if (kstrtouint(substr, 0, &portid))
			{
				goto Error;
			}

			if ((ret = rtk_port_isolation_get(portid, &member)) != RT_ERR_OK) {
					printk("rtk_port_isolation_set failed...ret=%d\n", ret);
					goto Error;
			}
		
			printk("portid=%d, mask:0x%x\n", portid, member);
		}
		else {
			cmd = "set";
			cmdLen = strlen(cmd);
			if (strncmp(val_string + preCmdLen, cmd, cmdLen) == 0) {
				preCmdLen += cmdLen;
				preCmdLen += 1;

				if (copy_from_user(buf, ubuf + preCmdLen, usize - preCmdLen)) {
					printk("copy_from_user failed...\n");
					goto Error;
				}

				pBuf = buf;
				substr = strsep(&pBuf, " ");
				if (!substr) {
					goto usage;
				}

				if (kstrtouint(substr, 0, &portid))
				{
					goto Error;
				}
				
				if (kstrtouint(pBuf, 0, &member))
				{
					goto Error;
				}

				if ((ret = rtk_port_isolation_set(portid, member)) != RT_ERR_OK) {
					printk("rtk_port_isolation_set failed...ret=%d\n", ret);
					goto Error;
				}
			}
			else {
				goto usage;
			}
		}	
		break;
	case 'i':
		cmd = "mirror";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			printk("copy_from_user failed...\n");
			goto usage;
		}
		
		preCmdLen = cmdLen;
		preCmdLen += 1;
		cmd = "set";
		cmdLen = strlen(cmd);
		
		if (strncmp(val_string + preCmdLen, cmd, cmdLen) == 0) {
			preCmdLen += cmdLen;
			preCmdLen += 1;

			if (copy_from_user(buf, ubuf + preCmdLen, usize - preCmdLen)) {
				printk("copy_from_user failed...\n");
				goto Error;
			}

			pBuf = buf;
			substr = strsep(&pBuf, " ");
			if (!substr) {
				goto usage;
			}
			if (kstrtouint(substr, 0, &enable))
				goto Error;

			substr = strsep(&pBuf, " ");
			if (!substr || !pBuf) {
				goto usage;
			}

			if (kstrtouint(substr, 0, &ming_port))
				goto Error;

			substr = strsep(&pBuf, " ");
			if (!substr || !pBuf) {
				goto usage;
			}

			if (kstrtouint(substr, 0, &mred_port))
				goto Error;	

			if (kstrtouint(pBuf, 0, &isolation))
				goto Error;	

			PRINT("mirror enable=%u ming_port=%u mred_port=%u isolation=%u", enable, ming_port, mred_port, isolation);

			if(enable)
			{
				if(ming_port == mred_port)
				{
					printk("mirroring_port same with mirrored_port\r\n");
					goto Error;
				}
		
				if(ming_port < UTP_PORT0 || ming_port >= RTK_PORT_MAX)
				{
					printk("mirroring_port out of range\r\n");
					goto Error;
				}

				memset(&mirset, 0x00, sizeof(rtk_port_mir_set_t));
				mirset.mtp_port = ming_port;
				RTK_PORTMASK_CLEAR(mirset.tx_pmsk);
				RTK_PORTMASK_CLEAR(mirset.rx_pmsk);
				mirset.rx_tx_sel = TX_DIR;
				if(mred_port == UTP_PORT3 || mred_port == UTP_PORT8)
				{
					printk("mirror cpu port -> utp port%u\r\n", ming_port);
					if ((ret = rtk_svlan_servicePort_get(&servicePort)) != RT_ERR_OK)
					{
						printk("[%s][%d]:rtk_svlan_servicePort_get failed, ret:%d\n",__FUNCTION__,__LINE__, ret);
						goto Error;
					}
					printk("rtk_svlan_servicePort_get:0x%x\n", servicePort.bits[0]);
		
					mirset.tx_pmsk.bits[0] = servicePort.bits[0];
					mirset.rx_pmsk.bits[0] = servicePort.bits[0];
				}
				else
				{
					printk("mirror utp port%d -> utp port%u\r\n", mred_port, ming_port);
					RTK_PORTMASK_PORT_SET(mirset.tx_pmsk, mred_port);
					RTK_PORTMASK_PORT_SET(mirset.rx_pmsk, mred_port);
				}

				if ((ret = rtk_mirror_set_en(ENABLED)) != RT_ERR_OK)
				{
					printk("rtk_mirror_set_en fail, ret:%d\r\n", ret);
					goto Error;
				}

				if((ret = rtk_mirror_portBased_set(&mirset)) != RT_ERR_OK)
				{
					printk("rtk_mirror_portBased_set fail, ret:%d\r\n", ret);
					goto Error;
				}

				if((ret = rtk_mirror_portIso_set(isolation?ENABLED:DISABLED)) != RT_ERR_OK)
				{
					printk("rtk_mirror_portIso_set fail, ret:%d\r\n", ret);
					goto Error;
				}

				if((ret = rtk_mirror_vlanLeaky_set(ENABLED, ENABLED)) != RT_ERR_OK)
				{
					printk("rtk_mirror_vlanLeaky_set fail, ret:%d\r\n", ret);
					goto Error;
				}
		
				if((ret = rtk_mirror_isolationLeaky_set(ENABLED, ENABLED)) != RT_ERR_OK)
				{
					printk("rtk_mirror_isolationLeaky_set fail\r\n");
					goto Error;
				}
			}
			else
			{
				memset(&mirset, 0x00, sizeof(rtk_port_mir_set_t));
				mirset.mtp_port = ming_port;
				RTK_PORTMASK_CLEAR(mirset.tx_pmsk);
				RTK_PORTMASK_CLEAR(mirset.rx_pmsk);
				mirset.rx_tx_sel = TX_DIR;

				if ((ret = rtk_mirror_set_en(DISABLED)) != RT_ERR_OK)
				{
					printk("rtk_mirror_set_en fail, ret:%d\r\n", ret);
					goto Error;
				}
				
				if((ret = rtk_mirror_portBased_set(&mirset)) != RT_ERR_OK)
				{
					printk("rtk_mirror_portBased_set fail\r\n");
					goto Error;
				}

				if((ret = rtk_mirror_portIso_set(DISABLED)) != RT_ERR_OK)
				{
					printk("rtk_mirror_portIso_set fail\r\n");
					goto Error;
				}

				if((ret = rtk_mirror_vlanLeaky_set(DISABLED, DISABLED)) != RT_ERR_OK)
				{
					printk("rtk_mirror_vlanLeaky_set fail, ret:%d\r\n", ret);
					goto Error;
				}

				if((ret = rtk_mirror_isolationLeaky_set(DISABLED, DISABLED)) != RT_ERR_OK)
				{
					printk("rtk_mirror_isolationLeaky_set fail\r\n");
					goto Error;
				}
			}
		}
		else {
			cmd = "get";
			cmdLen = strlen(cmd);
			if (strncmp(val_string + preCmdLen, cmd, cmdLen) == 0) {
				if((ret = rtk_mirror_portBased_get(&mirset)) != RT_ERR_OK)
				{
					printk("rtk_mirror_portBased_get fail, ret:%d\r\n", ret);
					goto Error;
				}

				printk("mirror port mtp_port:%u\n", mirset.mtp_port);
				printk("mirror port tx_pmsk.bits[0]:0x%x\n", mirset.tx_pmsk.bits[0]);
				printk("mirror port rx_pmsk.bits[0]:0x%x\n", mirset.rx_pmsk.bits[0]);
				printk("mirror port rx_tx_sel:%d\n", mirset.rx_tx_sel);

				if((ret = rtk_mirror_portIso_get(&isolation)) != RT_ERR_OK)
				{
					printk("rtk_mirror_portIso_get fail, ret:%d\r\n", ret);
					goto Error;
				}
				printk("mirror port isolation:%d\n", isolation);
			}
			else {
				goto usage;
			}
		}
		
		break;
	default:
usage:
		printk("Unknown cmd, port support list:\n");
		printk("pvid get <portid>\npvid set <portid> <pvid> <priority>\n");
		printk("ptype get <portid>\nptype set <portid> <type>\n");
		printk("show <portid> \n");
		printk("green get \ngreen set <enable>\n");
		printk("iso set <portid> <port mask>\n");
		printk("iso get <portid> <port mask>\n");
		printk("mirror get\nmirror set <enable> <mirroring_port> <mirrored_port> <isolation>\n");
		break;
	}

Error:
	return usize;
}

static struct file_operations rtl8372vb_port_fops = {
	.owner		= THIS_MODULE,
	.open		= NULL,
	.read		= NULL,
	.write		= rtl8372vb_port_write,
	.llseek 	= NULL,  
	.release	= NULL,
};


rtk_api_ret_t dal_rtl8373_port_phyEnable_set(rtk_uint32 port, rtk_enable_t enable)
{
    rtk_api_ret_t retVal;

    /* Check initialization state */
    RTK_CHK_INIT_STATE();

    if (enable >= RTK_ENABLE_END || rtk_switch_isUtpPort(port) != RT_ERR_OK)
        return RT_ERR_ENABLE;


	    if (ENABLED == enable)
	    {
			if ((retVal = dal_rtl8373_phy_write(1UL<<port, 31, 0xa610, 0x2058)) != RT_ERR_OK)
				return retVal;

	    }
	    else
	    {
			if ((retVal = dal_rtl8373_phy_write(1UL<<port, 31, 0xa610, 0x2858)) != RT_ERR_OK)
				return retVal;
	    }

    return RT_ERR_OK;

}

rtk_api_ret_t dal_rtl8373_port_phyEnable_get(rtk_uint32 port, rtk_enable_t *pEnable)
{
    rtk_api_ret_t retVal;
    rtk_uint32 data;

    /* Check initialization state */
    RTK_CHK_INIT_STATE();

    if(NULL == pEnable || rtk_switch_isUtpPort(port) != RT_ERR_OK)
        return RT_ERR_NULL_POINTER;

    if ((retVal = dal_rtl8373_phy_read(port, 31, 0xa610, &data)) != RT_ERR_OK)
        return retVal;

    if (data == 0x2858)
    {
        *pEnable = DISABLED;
        return RT_ERR_OK;
    }

    *pEnable = ENABLED;
    return RT_ERR_OK;
}

rtk_api_ret_t rtk_port_phyEnable_set(rtk_uint32 port, rtk_enable_t enable)
{
    rtk_api_ret_t retVal;

    RTK_API_LOCK();
    retVal = dal_rtl8373_port_phyEnable_set(port, enable);
    RTK_API_UNLOCK();

    return retVal;
}

rtk_api_ret_t rtk_port_phyEnable_get(rtk_uint32 port, rtk_enable_t *pEnable)
{
    rtk_api_ret_t retVal;

    RTK_API_LOCK();
    retVal = dal_rtl8373_port_phyEnable_get(port, pEnable);
    RTK_API_UNLOCK();

    return retVal;
}


static ssize_t rtl8372vb_phy_control(struct file *file, const char __user *ubuf,
				size_t usize, loff_t *off)
{
	char val_string[128] = {0};
	int ret = -1;
	rtk_uint32 port = 0;
	rtk_enable_t enable = 0;
	uint32_t port_bitmap = 0;
	char buf[16] = {0};
	char *pBuf = NULL;
	char *cmd = NULL;
	int cmdLen = 0;
	char *substr = NULL;


	if (usize > sizeof(val_string) - 1)
		return -EINVAL;
	if (copy_from_user(val_string, ubuf, usize))
		return -EFAULT;

	printk("cmd is %s\n", val_string);

	switch (val_string[0]) {
	case 'g':
		cmd = "get";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			goto usage;
		}
		cmdLen += 1;
		if (copy_from_user(buf, ubuf + cmdLen, usize - cmdLen)) {
			printk("copy_from_user failed...\n");
			goto Error;
		}

		pBuf = buf;
		substr = strsep(&pBuf, " ");
		if (!substr) {
			goto usage;
		}

		if(kstrtouint(substr, 0, &port_bitmap))
		{
			printk("error!!!!\n");
			goto Error;
		}
		
		for(port = 0; port < RTK_SWITCH_PORT_NUM; port++) {
			if(port_bitmap & (1<<port)){
				if ((ret = rtk_port_phyEnable_get(port, &enable)) != RT_ERR_OK) {
					printk("get port %d phyEnable failed...ret=%d\n", port, ret);
					//goto Error;
				}else {
					printk("get port %d phyEnable %d \n", port, enable);
				}
			}
		}
		break;
	case 's':
		cmd = "set";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			goto usage;
		}
		cmdLen += 1;
		if (copy_from_user(buf, ubuf + cmdLen, usize - cmdLen)) {
			printk("copy_from_user failed...\n");
			goto Error;
		}
		pBuf = buf;
		substr = strsep(&pBuf, " ");
		if (!substr || !pBuf) {
			goto usage;
		}

		if (kstrtouint(substr, 0, &enable))
			goto Error;

		if (kstrtouint(pBuf, 0, &port_bitmap))
			goto Error;
		printk("enable:%d...\n",enable);
		printk("port_bitmap:%x...\n",port_bitmap);

        for(port = 0; port < RTK_SWITCH_PORT_NUM; port++) {
            if(port_bitmap & (1<<port)) {
                if ((ret = rtk_port_phyEnable_set(port, enable)) != RT_ERR_OK) {
                    printk("set port %d phyEnable %d failed...ret=%d\n", port, enable, ret);
                    //goto Error;
                }
            }
        }

		break;
	default:
usage:
		printk("Usage: get [bitmap]\n");
		printk("set <enable> [bitmap]\n"); 
		break;
	}

Error:
	return usize;
}

static struct file_operations rtl8372vb_port_phy_fops = {
	.owner		= THIS_MODULE,
	.open		= NULL,
	.read		= NULL,
	.write		= rtl8372vb_phy_control,
	.llseek 	= NULL,  
	.release	= NULL,
};




rtk_api_ret_t rtk_phy_read(rtk_uint32 phy_id, rtk_uint32 dev_addr, rtk_uint32 reg_addr, rtk_uint32 *pdata)
{
    rtk_api_ret_t retVal;

    RTK_API_LOCK();
    retVal = dal_rtl8373_phy_read(phy_id, dev_addr, reg_addr, pdata);
    RTK_API_UNLOCK();

    return retVal;
}



static ssize_t rtl8372vb_flow_control(struct file *file, const char __user *ubuf,
				size_t usize, loff_t *off)
{
	char val_string[128] = {0};
	rtk_port_phy_ability_t ability = {0};
	rtk_uint32  phyData = 0;
	int ret = -1;
	rtk_uint32 port = 0;
	int fc_status = 0;
	char buf[16] = {0};
	char *pBuf = NULL;
	char *cmd = NULL;
	int cmdLen = 0;
	char *substr = NULL;
	int argc=0;

	memset(&ability, 0 ,sizeof(rtk_port_phy_ability_t));

	if (usize > sizeof(val_string) - 1)
		return -EINVAL;
	if (copy_from_user(val_string, ubuf, usize))
		return -EFAULT;

	printk("cmd is %s\n", val_string);

	switch (val_string[0]) {
	case 'g':
		cmd = "get";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			goto usage;
		}
		cmdLen += 1;
		if (copy_from_user(buf, ubuf + cmdLen, usize - cmdLen)) {
			printk("copy_from_user failed...\n");
			goto Error;
		}

		pBuf = buf;
		substr = strsep(&pBuf, " ");
		if (!substr) {
			goto usage;
		}

		if(kstrtouint(substr, 0, &port))
		{
			printk("error!!!!\n");
			goto Error;
		}
		ability.FC = 0;
		ability.AsyFC = 0;
		if ((ret = rtk_phy_read(port, PHY_MMD_AN, 16, &phyData)) != RT_ERR_OK)
        return ret;

		if (phyData & (1 << 11))
        	ability.AsyFC = 1;
    	else
        	ability.AsyFC = 0;

    	if (phyData & (1 << 10))
       		 ability.FC = 1;
    	else
       		 ability.FC = 0;
		if(ability.FC && !ability.AsyFC)
		{
			printk("Both Tx and Rx Pause Enabled\n");
		}
		else if(!ability.FC && ability.AsyFC)
		{
			printk("Tx Pause Enabled\n");
		}
		else if(ability.FC && ability.AsyFC)
		{
			printk("Rx Pause Enabled\n");
		}
		else
		{
			printk("Pause Disabled\n");
		}

		break;
	case 's':
		cmd = "set";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			goto usage;
		}
		cmdLen += 1;
		if (copy_from_user(buf, ubuf + cmdLen, usize - cmdLen)) {
			printk("copy_from_user failed...\n");
			goto Error;
		}
		argc=sscanf(buf, "%d %d", &port, &fc_status);
		printk("port:%d...\n",port);
		printk("fc_status:%d...\n",fc_status);

		ability.Half_10=1;
		ability.Full_10=1;
		ability.Half_100=1;
		ability.Full_100=1;
		ability.Half_1000=1;
		ability.Full_1000=1;
		ability.adv_2_5G=1;
		ability.FC = 0;
		ability.AsyFC = 0;
		switch(fc_status) {
			case PAUSE_FLOW_CTRL_NONE:
				break;
			case PAUSE_FLOW_CTRL_BOTH:
				printk("set phyAutoNegoAbility 2\n");
				ability.FC = 1;
				break;
			case PAUSE_FLOW_CTRL_TX:
				printk("set phyAutoNegoAbility 3\n");
				ability.AsyFC = 1;
				break;
			case PAUSE_FLOW_CTRL_RX:
				printk("set phyAutoNegoAbility 4\n");
				ability.FC = 1;
				ability.AsyFC = 1;
				break;
			default:
				break;
		}
		if ((ret = rtk_phy_autoNegoAbility_set(port, &ability)) != RT_ERR_OK) {
			printk("set phyAutoNegoAbility failed...ret=%d\n", ret);
			goto Error;
		}
		break;
	default:
usage:
		printk("get <portid>\n");
		printk("set <portid> <fc_status>\n fc_status = 0-None, 1-Auto, 2-Both, 3-Tx only, 4-Rx only\n"); 
		break;
	}

Error:
	return usize;
}

static struct file_operations rtl8372vb_flow_control_fops = {
	.owner		= THIS_MODULE,
	.open		= NULL,
	.read		= NULL,
	.write		= rtl8372vb_flow_control,
	.llseek 	= NULL,  
	.release	= NULL,
};

static ssize_t rtl8372vb_eee_set(struct file *file, const char __user *buffer,	
	size_t count, loff_t * pPos)
{
	char val_string[128] = {0};
	rtk_enable_t rx_enable;
	rtk_enable_t tx_enable;
	int port = 0;
	int argc=0;
	
	if (count > sizeof(val_string) - 1)
		return -EINVAL;
	if (copy_from_user(val_string, buffer, count))
		return -EFAULT;

	argc=sscanf(val_string, "%x %x", &rx_enable, &tx_enable);

	PRINT("set eee rx:%s tx:%s", rx_enable == ENABLED ? "enable" : "disable", tx_enable == ENABLED ? "enable" : "disable");

	if(RT_ERR_OK != rtk_eee_init())
	{
		PRINT("rtk_eee_init error!!");
			return count;
	}
	for(port = UTP_PORT3; port < UTP_PORT7; port++)
	{
		if(RT_ERR_OK != rtk_eee_portTxRxEn_set(port, rx_enable, tx_enable))
		{
			PRINT("rtk_eee_portEnable_set error!!");
			return count;
		}
	}
	
	return count;
}

static struct file_operations rtl8372vb_eee_fops = {
	.owner		= THIS_MODULE,
	.open		= NULL,
	.read		= NULL,
	.write		= rtl8372vb_eee_set,
	.llseek 	= NULL,  
	.release	= NULL,
};


static ssize_t rtl8372vb_reg_read(struct file *file, const char __user *buffer,	
	size_t count, loff_t * pPos)
{
	char val_string[128] = {0};
	rtk_uint32 reg;
	rtk_uint32 bitsMask;
	rtk_uint32 pValue;
	int argc=0;
	
	if (count > sizeof(val_string) - 1)
		return -EINVAL;
	if (copy_from_user(val_string, buffer, count))
		return -EFAULT;

	argc=sscanf(val_string, "%x %x", &reg, &bitsMask);
	if(argc!=2)
	{
		printk("usage: reg bitsMask\n");
		return count;
	}

	if (bitsMask)
	{
		if(RT_ERR_OK != rtk_rtl8373_getAsicRegBits(reg, bitsMask, &pValue))
		{
			PRINT("rtl8373_getAsicRegBits error!!");
		}
	}
	else
	{
		if(RT_ERR_OK != rtk_rtl8373_getAsicReg(reg, &pValue))
		{
			PRINT("rtl8373_getAsicRegBits error!!");
		}
	}
	
	PRINT("reg=0x%x  bitsMask=0x%x  val=0x%x", reg, bitsMask, pValue);
	
	return count;
}


static struct file_operations rtl8372vb_reg_read_fops = {
	.owner		= THIS_MODULE,
	.open		= NULL,
	.read		= NULL,
	.write		= rtl8372vb_reg_read,
	.llseek 	= NULL,  
	.release	= NULL,
};

static ssize_t rtl8372vb_sds_reg_read(struct file *file, const char __user *buffer,	
	size_t count, loff_t * pPos)
{
	char val_string[128] = {0};
	rtk_uint32 sds_index;
	rtk_uint32 sds_page;
	rtk_uint32 sds_reg;
	rtk_uint32 bitsMask;
	rtk_uint32 pValue;
	int argc=0;
	
	if (count > sizeof(val_string) - 1)
		return -EINVAL;
	if (copy_from_user(val_string, buffer, count))
		return -EFAULT;

	argc=sscanf(val_string, "%x %x %x %x", &sds_index, &sds_page, &sds_reg, &bitsMask);
	if(argc!=4)
	{
		printk("usage: sds_index sds_page sds_reg bitsMask\n");
		return count;
	}

	if (bitsMask)
	{
		if(RT_ERR_OK != rtk_rtl8373_sds_regbits_read(sds_index, sds_page, sds_reg, bitsMask, &pValue))
		{
			PRINT("rtk_rtl8373_sds_regbits_read error!!");
		}
	}
	else
	{
		if(RT_ERR_OK != rtk_rtl8373_sds_reg_read(sds_index, sds_page, sds_reg, &pValue))
		{
			PRINT("rtk_rtl8373_sds_reg_read error!!");
		}
	}
	
	PRINT("sds=0x%x  sds_page=0x%x  reg=0x%x  bitsMask=0x%x  val=0x%x", sds_index, sds_page, sds_reg, bitsMask, pValue);
	
	return count;
}

static struct file_operations rtl8372vb_sds_reg_read_fops = {
	.owner		= THIS_MODULE,
	.open		= NULL,
	.read		= NULL,
	.write		= rtl8372vb_sds_reg_read,
	.llseek 	= NULL,  
	.release	= NULL,
};


static ssize_t rtl8372vb_reg_write(struct file *file, const char __user *buffer,	
	size_t count, loff_t * pPos)
{
	char val_string[128] = {0};
	rtk_uint32 reg;
	rtk_uint32 bitsMask;
	rtk_uint32 value;
	int argc=0;
	
	if (count > sizeof(val_string) - 1)
		return -EINVAL;
	if (copy_from_user(val_string, buffer, count))
		return -EFAULT;

	argc=sscanf(val_string, "%x %x %x", &reg, &bitsMask, &value);
	if(argc!=3)
	{
		printk("usage: reg bitsMask value\n");
		return count;
	}

	PRINT("reg=0x%x  bitsMask=0x%x  val=0x%x", reg, bitsMask, value);
	
	if (bitsMask)
	{
		if(RT_ERR_OK != rtk_rtl8373_setAsicRegBits(reg, bitsMask, value))
		{
			PRINT("rtk_rtl8373_setAsicRegBits error!!");
		}
	}
	else
	{
		if(RT_ERR_OK != rtk_rtl8373_setAsicReg(reg, value))
		{
			PRINT("rtk_rtl8373_setAsicReg error!!");
		}
	}
	
	return count;
}


static struct file_operations rtl8372vb_reg_write_fops = {
	.owner		= THIS_MODULE,
	.open		= NULL,
	.read		= NULL,
	.write		= rtl8372vb_reg_write,
	.llseek 	= NULL,  
	.release	= NULL,
};

static ssize_t rtl8372vb_sds_reg_write(struct file *file, const char __user *buffer,	
	size_t count, loff_t * pPos)
{
	char val_string[128] = {0};
	rtk_uint32 sds_index;
	rtk_uint32 sds_page;
	rtk_uint32 sds_reg;
	rtk_uint32 bitsMask;
	rtk_uint32 pValue;

	int argc=0;
	
	if (count > sizeof(val_string) - 1)
		return -EINVAL;
	if (copy_from_user(val_string, buffer, count))
		return -EFAULT;

	argc=sscanf(val_string, "%x %x %x %x %x", &sds_index, &sds_page, &sds_reg, &bitsMask, &pValue);
	if(argc!=5)
	{
		printk("usage: sds_index sds_page sds_reg bitsMask value\n");
		return count;
	}
	PRINT("sds=0x%x  sds_page=0x%x	reg=0x%x  bitsMask=0x%x  val=0x%x", sds_index, sds_page, sds_reg, bitsMask, pValue);
	
	if (bitsMask)
	{
		if(RT_ERR_OK != rtk_rtl8373_sds_regbits_write(sds_index, sds_page, sds_reg, bitsMask, pValue))
		{
			PRINT("rtk_rtl8373_sds_regbits_write error!!");
		}
	}
	else
	{
		if(RT_ERR_OK != rtk_rtl8373_sds_reg_write(sds_index, sds_page, sds_reg, pValue))
		{
			PRINT("rtk_rtl8373_sds_reg_write error!!");
		}
	}
	
	return count;

}

	
static struct file_operations rtl8372vb_sds_reg_write_fops = {
	.owner		= THIS_MODULE,
	.open		= NULL,
	.read		= NULL,
	.write		= rtl8372vb_sds_reg_write,
	.llseek 	= NULL,  
	.release	= NULL,
};

static int rtl8372vb_mib_cnt_partila_get(struct seq_file *s, void *unused)
{
	const char* port_strs[] = {
		"UTP3",
		"UTP4",
		"UTP5",
		"UTP6",
		"UTP7",
	};

	const rtk_port_t ports[] = {
		UTP_PORT3,
		UTP_PORT4,
		UTP_PORT5,
		UTP_PORT6,
		UTP_PORT7,
	};
	
	const char* ptype_strs[] = {
		"InUcast_L     ",
		"InMulticast_L ",
		"InBroadcast_L ",

		"OutUcast_L    ",
		"OutMulticast_L",
		"OutBroadcast_L",

		"InOctets_L",
		"OutOctets_L",

		"OutDiscards",
		"dotInDiscards",

		"dot3InPause",
		"dot3OutPause",
	};
	
	const rtk_stat_port_type_t ptypes[] = {
		ifInUcastPkts_L,
		ifInMulticastPkts_L,
		ifInBroadcastPkts_L,
		
		ifOutUcastPkts_L,
		ifOutMulticastPkts_L,
		ifOutBroadcastPkts_L,

		ifInOctets_L,
		ifOutOctets_L,

		ifOutDiscards,  
		dot1dTpPortInDiscards,

		dot3InPauseFrames,
		dot3OutPauseFrames,
	};

#if 0
	const char* ptype_strs[] = {
	"ifInOctets_H",
    "ifInOctets_L",
    "ifOutOctets_H",
    "ifOutOctets_L",
    "ifInUcastPkts_H",
    "ifInUcastPkts_L",
    "ifInMulticastPkts_H",
    "ifInMulticastPkts_L",
    "ifInBroadcastPkts_H",
    "ifInBroadcastPkts_L",
    "ifOutUcastPkts_H",
    "ifOutUcastPkts_L",
    "ifOutMulticastPkts_H",
    "ifOutMulticastPkts_L",
    "ifOutBroadcastPkts_H",
    "ifOutBroadcastPkts_L",
    
    "ifOutDiscards",  
    "dot1dTpPortInDiscards",
    "dot3StatsSingleCollisionFrames",
    "dot3StatMultipleCollisionFrames",
    "dot3sDeferredTransmissions",
    "dot3StatsLateCollisions",
    "dot3StatsExcessiveCollisions",
    "dot3StatsSymbolErrors",
    "dot3ControlInUnknownOpcodes",
    "dot3InPauseFrames",
    "dot3OutPauseFrames",
    "etherStatsDropEvents",
    "tx_etherStatsBroadcastPkts",       
    "tx_etherStatsMulticastPkts",       
    "tx_etherStatsCRCAlignErrors",      
    "rx_etherStatsCRCAlignErrors",      
    "tx_etherStatsUndersizePkts",       
    "rx_etherStatsUndersizePkts",       
    "tx_etherStatsOversizePkts",        
    "rx_etherStatsOversizePkts",        
    "tx_etherStatsFragments",           
    "rx_etherStatsFragments",           
    "tx_etherStatsJabbers",             
    "rx_etherStatsJabbers",             
    "tx_etherStatsCollisions",          
    "tx_etherStatsPkts64Octets",        
    "rx_etherStatsPkts64Octets",        
    "tx_etherStatsPkts65to127Octets",   
    "rx_etherStatsPkts65to127Octets",   
    "tx_etherStatsPkts128to255Octets",  
    "rx_etherStatsPkts128to255Octets",  
    "tx_etherStatsPkts256to511Octets",  
    "rx_etherStatsPkts256to511Octets",  
    "tx_etherStatsPkts512to1023Octets", 
    "rx_etherStatsPkts512to1023Octets", 
    "tx_etherStatsPkts1024to1518Octets",
    "rx_etherStatsPkts1024to1518Octets",

    "rx_etherStatsUndersizedropPkts",        
    "tx_etherStatsPkts1519toMaxOctets",      
    "rx_etherStatsPkts1519toMaxOctets",      
    "tx_etherStatsPktsOverMaxOctets",        
    "rx_etherStatsPktsOverMaxOctets",        
    "tx_etherStatsPktsFlexibleOctetsSET1",   
    "rx_etherStatsPktsFlexibleOctetsSET1",   
    "tx_etherStatsPktsFlexibleOctetsCRCSET1",
    "rx_etherStatsPktsFlexibleOctetsCRCSET1",
    "tx_etherStatsPktsFlexibleOctetsSET0",   
    "rx_etherStatsPktsFlexibleOctetsSET0",   
    "tx_etherStatsPktsFlexibleOctetsCRSET0C",
    "rx_etherStatsPktsFlexibleOctetsCRSET0C",
    "lengthFieldError",                      
    "falseCarrieimes",                       
    "underSizeOctets",                       
    "framingErrors",                         

    "rxMacDiscards",      
    "rxMacIPGShortDropRT",

    "dot1dTpLearnedEntryDiscards",
    "egrQueue7DropPktRT",         
    "egrQueue6DropPktRT",         
    "egrQueue5DropPktRT",         
    "egrQueue4DropPktRT",         
    "egrQueue3DropPktRT",         
    "egrQueue2DropPktRT",         
    "egrQueue1DropPktRT",         
    "egrQueue0DropPktRT",         
    "egrQueue7OutPktRT",          
    "egrQueue6OutPktRT",          
    "egrQueue5OutPktRT",          
    "egrQueue4OutPktRT",          
    "egrQueue3OutPktRT",          
    "egrQueue2OutPktRT",          
    "egrQueue1OutPktRT",          
    "egrQueue0OutPktRT",          
    "TxGoodCnt_H",   
    "TxGoodCnt_L", 
    "RxGoodCnt_H",  
    "RxGoodCnt_L"
    "RxErrorCnt",                 
    "TxErrorCnt",  
    "TxGoodCnt_phy_H",   
    "TxGoodCnt_phy_L", 
    "RxGoodCnt_phy_H",  
    "RxGoodCnt_phy_L",
    "RxErrorCnt_phy",                 
    "TxErrorCnt_phy", 
	};

	
	const rtk_stat_port_type_t ptypes[] = {
	ifInOctets_H,
    ifInOctets_L,
    ifOutOctets_H,
    ifOutOctets_L,
    ifInUcastPkts_H,
    ifInUcastPkts_L,
    ifInMulticastPkts_H,
    ifInMulticastPkts_L,
    ifInBroadcastPkts_H,
    ifInBroadcastPkts_L,
    ifOutUcastPkts_H,
    ifOutUcastPkts_L,
    ifOutMulticastPkts_H,
    ifOutMulticastPkts_L,
    ifOutBroadcastPkts_H,
    ifOutBroadcastPkts_L,
    
    ifOutDiscards,  
    dot1dTpPortInDiscards,
    dot3StatsSingleCollisionFrames,
    dot3StatMultipleCollisionFrames,
    dot3sDeferredTransmissions,
    dot3StatsLateCollisions,
    dot3StatsExcessiveCollisions,
    dot3StatsSymbolErrors,
    dot3ControlInUnknownOpcodes,
    dot3InPauseFrames,
    dot3OutPauseFrames,
    etherStatsDropEvents,
    tx_etherStatsBroadcastPkts,       
    tx_etherStatsMulticastPkts,       
    tx_etherStatsCRCAlignErrors,      
    rx_etherStatsCRCAlignErrors,      
    tx_etherStatsUndersizePkts,       
    rx_etherStatsUndersizePkts,       
    tx_etherStatsOversizePkts,        
    rx_etherStatsOversizePkts,        
    tx_etherStatsFragments,           
    rx_etherStatsFragments,           
    tx_etherStatsJabbers,             
    rx_etherStatsJabbers,             
    tx_etherStatsCollisions,          
    tx_etherStatsPkts64Octets,        
    rx_etherStatsPkts64Octets,        
    tx_etherStatsPkts65to127Octets,   
    rx_etherStatsPkts65to127Octets,   
    tx_etherStatsPkts128to255Octets,  
    rx_etherStatsPkts128to255Octets,  
    tx_etherStatsPkts256to511Octets,  
    rx_etherStatsPkts256to511Octets,  
    tx_etherStatsPkts512to1023Octets, 
    rx_etherStatsPkts512to1023Octets, 
    tx_etherStatsPkts1024to1518Octets,
    rx_etherStatsPkts1024to1518Octets,

    rx_etherStatsUndersizedropPkts,        
    tx_etherStatsPkts1519toMaxOctets,      
    rx_etherStatsPkts1519toMaxOctets,      
    tx_etherStatsPktsOverMaxOctets,        
    rx_etherStatsPktsOverMaxOctets,        
    tx_etherStatsPktsFlexibleOctetsSET1,   
    rx_etherStatsPktsFlexibleOctetsSET1,   
    tx_etherStatsPktsFlexibleOctetsCRCSET1,
    rx_etherStatsPktsFlexibleOctetsCRCSET1,
    tx_etherStatsPktsFlexibleOctetsSET0,   
    rx_etherStatsPktsFlexibleOctetsSET0,   
    tx_etherStatsPktsFlexibleOctetsCRSET0C,
    rx_etherStatsPktsFlexibleOctetsCRSET0C,
    lengthFieldError,                      
    falseCarrieimes,                       
    underSizeOctets,                       
    framingErrors,                         

    rxMacDiscards,      
    rxMacIPGShortDropRT,

    dot1dTpLearnedEntryDiscards,
    egrQueue7DropPktRT,         
    egrQueue6DropPktRT,         
    egrQueue5DropPktRT,         
    egrQueue4DropPktRT,         
    egrQueue3DropPktRT,         
    egrQueue2DropPktRT,         
    egrQueue1DropPktRT,         
    egrQueue0DropPktRT,         
    egrQueue7OutPktRT,          
    egrQueue6OutPktRT,          
    egrQueue5OutPktRT,          
    egrQueue4OutPktRT,          
    egrQueue3OutPktRT,          
    egrQueue2OutPktRT,          
    egrQueue1OutPktRT,          
    egrQueue0OutPktRT,          
    TxGoodCnt_H,   
    TxGoodCnt_L, 
    RxGoodCnt_H,  
    RxGoodCnt_L,
    RxErrorCnt,                 
    TxErrorCnt,  
    TxGoodCnt_phy_H,   
    TxGoodCnt_phy_L, 
    RxGoodCnt_phy_H,  
    RxGoodCnt_phy_L,
    RxErrorCnt_phy,                 
    TxErrorCnt_phy, 
	};
#endif

	static rtk_stat_counter_t counters[sizeof(ports)/sizeof(ports[0])]
		[sizeof(ptypes)/sizeof(ptypes[0])] = { 0 };
	
	int p = 0;
	int t = 0;
	
	rtk_stat_counter_t cnt;

	seq_printf(s, "MIB Counter\t\t\t\t\t");
	
	for(p=0; p<(sizeof(ports)/sizeof(ports[0])); p++)
	{
		seq_printf(s, "%s\t\t", port_strs[p]);
	}
	seq_printf(s, "\r\n");

	for(t=0; t<(sizeof(ptypes)/sizeof(ptypes[0])); t++)
	{
		seq_printf(s, "%s\t\t\t\t\t", ptype_strs[t]);

		for(p=0; p<(sizeof(ports)/sizeof(ports[0])); p++)
		{
			if(RT_ERR_OK != rtk_stat_port_get(ports[p], ptypes[t], &cnt))
			{
				PRINT("rtk_stat_port_get fail %s %s\r\n", port_strs[p], ptype_strs[t]);
				goto next;
			}

			seq_printf(s, "%lld\t\t", (rtk_int64)(cnt-counters[p][t]));
			counters[p][t] = cnt;
		}

		seq_printf(s, "\r\n");
	}

next:

#if 0
	/* reset counter */
	for(p=0; p<(sizeof(ports)/sizeof(ports[0])); p++)
	{
		if(RT_ERR_OK != rtk_stat_port_reset(ports[p]))
		{
			PRINT("rtk_stat_port_reset fail %s\r\n", port_strs[p]);
		}
	}
#endif

    return 0;
}

static int rtl8372vb_mib_cnt_partial_open(struct inode *inode, struct file *file)  
{  
    return single_open(file, rtl8372vb_mib_cnt_partila_get, file->f_path.dentry->d_iname);
}

static ssize_t rtl8372vb_mib_cnt_partial_write(struct file *file, const char __user *buffer,	
	size_t count, loff_t * pPos)
{
	char val_string[128] = {0};
	rtk_uint32 val;

	rtk_port_t p;
	
	if (count > sizeof(val_string) - 1)
		return -EINVAL;
	if (copy_from_user(val_string, buffer, count))
		return -EFAULT;

	if (sscanf(val_string, "%d", &val) != 1)
	{
		printk("usage: <action>\n");
		return count;
	}

	/* reset counter */
	RTK_SCAN_ALL_LOG_PORT(p)
	{
		if(RT_ERR_OK != rtk_stat_port_reset(p))
		{
			PRINT("rtk_stat_port_reset fail\r\n");
			return 0;
		}
	}
	
	return count;
}

static struct file_operations rtl8372vb_mib_cnt_partial_fops = {
	.owner 		= THIS_MODULE,
	.open		= rtl8372vb_mib_cnt_partial_open,
	.read	 	= seq_read,
	.write		= rtl8372vb_mib_cnt_partial_write,
	.llseek 	= seq_lseek,  
	.release	= single_release,
};



static void rtl8372vb_gpio_reset(int gpio_num)
{
	gpio_direction_output(gpio_num, 1);
	msleep(500);
	gpio_set_value(gpio_num, 0);
	msleep(200);
	gpio_set_value(gpio_num, 1);
	msleep(1000);

	return;
}

static int rtl8372vb_phyStatus_get(struct seq_file *s, void *unused)
{
    int ret = -1;
    rtk_uint32 port = 0;
	rtk_port_status_t status;
    rtk_port_linkStatus_t pLinkStatus[8] = {PORT_LINKSTATUS_END, PORT_LINKSTATUS_END, PORT_LINKSTATUS_END, PORT_LINKSTATUS_END, PORT_LINKSTATUS_END, PORT_LINKSTATUS_END, PORT_LINKSTATUS_END, PORT_LINKSTATUS_END};
    rtk_port_speed_t pSpeed[8] = {PORT_SPEED_END, PORT_SPEED_END, PORT_SPEED_END, PORT_SPEED_END, PORT_SPEED_END, PORT_SPEED_END, PORT_SPEED_END, PORT_SPEED_END};
    rtk_port_duplex_t pDuplex[8] = {PORT_DUPLEX_END, PORT_DUPLEX_END, PORT_DUPLEX_END, PORT_DUPLEX_END, PORT_DUPLEX_END, PORT_DUPLEX_END, PORT_DUPLEX_END, PORT_DUPLEX_END};
    char *speed_str[] = {"10M", "100M", "1000M", "500M", "10G", "2500M", "5G", "None"};
    char *duplex_str[] = {"HD", "FD", "None"};

	memset(&status, 0, sizeof(rtk_port_status_t));

    for (port = 4; port < 8; port++) {
        if ((ret = rtk_port_macStatus_get(port, &status)) != RT_ERR_OK) {		
            printk("rtk_port_macStatus_get failed...ret=%d\n", ret);
            goto Error;
        }
			pLinkStatus[port] = status.link;
			pSpeed[port] = status.speed;
			pDuplex[port] = status.duplex;
    }

    for (port = 4; port < 8; port++) {

		if(pLinkStatus[port]>=0 && pLinkStatus[port]<3){
			seq_printf(s, "%u ", pLinkStatus[port]);
		}
		else{
			printk("portStatus link error...\n");
			goto Error;
		}

    }
    seq_printf(s, "\n");

    for (port = 4; port < 8; port++) {

		if(pSpeed[port]>=0 && pSpeed[port]<8){
			seq_printf(s, "%s ", speed_str[pSpeed[port]]);
		}
		else{
			printk("portStatus speed error...\n");
			goto Error;
		}

    }
    seq_printf(s, "\n");

    for (port = 4; port < 8; port++) {

		if(pDuplex[port]>=0 && pDuplex[port]<3){
			seq_printf(s, "%s ", duplex_str[pDuplex[port]]);
		}
		else{
			printk("portStatus duplex error...\n");
			goto Error;
		}

    }
    seq_printf(s, "\n");

    return 0;

Error:
    printk("Usage: phyStatus <portid>\n");
    return ret;
}


static int rtl8372vb_phyStatus_get_open(struct inode *inode, struct file *file)
{
    return single_open(file, rtl8372vb_phyStatus_get, file->f_path.dentry->d_iname);
}

static const struct file_operations rtl8372vb_phyStatus_get_fops = {  
    .open       = rtl8372vb_phyStatus_get_open,
    .read       = seq_read,
    .llseek     = seq_lseek,
    .release    = single_release,
};

static int rtl8372vb_ucast_tbl_get(struct seq_file *s, void *unused)
{
	rtk_uint32 address=0;
	rtk_l2_ucastAddr_t ucastAddr;

	while(1)
	{
		if(RT_ERR_OK != rtk_l2_addr_next_get(READMETHOD_NEXT_L2UC, UTP_PORT0, &address, &ucastAddr))
		{
			printk("rtk_l2_addr_next_get error %u\n",address);
			break;
		}
		seq_printf(s, 
			"%d) mac=%02x-%02x-%02x-%02x-%02x-%02x, ivl=%d, vid_fid=%d, port=%d, auth=%04x, static=%d, age=%d\n", 
			ucastAddr.address,
			ucastAddr.mac.octet[0], 
			ucastAddr.mac.octet[1],
			ucastAddr.mac.octet[2],
			ucastAddr.mac.octet[3],
			ucastAddr.mac.octet[4],
			ucastAddr.mac.octet[5],
			ucastAddr.ivl,
			ucastAddr.vid_fid,
			ucastAddr.port,
			ucastAddr.auth,
			ucastAddr.is_static,
			ucastAddr.age);

		address++;
	}
	
	return 0;
}

static int rtl8372vb_ucast_tbl_open(struct inode *inode, struct file *file)  
{  
    return single_open(file, rtl8372vb_ucast_tbl_get, file->f_path.dentry->d_iname);
}


static ssize_t rtl8372vb_ucast_tbl_write(struct file *file, const char __user *buffer,	
	size_t count, loff_t * pPos)
{
	char val_string[128] = {0};
	rtk_l2_ucastAddr_t ucastAddr;
	char buf[128] = {0};
	char *pBuf = NULL;
	char *cmd = NULL;
	int cmdLen = 0;
	char *substr = NULL;
	int argc=0;
	struct net_device *br_dev = NULL;
	static char* br_name = "br-lan";
	rtk_l2_ucastAddr_t l2_entry;
	rtk_mac_t mac; 
	rtk_uint32 address = 0;
	rtk_uint32 port = 0;
	rtk_uint32 ivl = 0;
	rtk_uint32 vid_fid = 0;
	rtk_uint32 is_static = 0;

	
	if (count > sizeof(val_string) - 1)
		return -EINVAL;
	if (copy_from_user(val_string, buffer, count))
		return -EFAULT;

	printk("cmd is %s\n", val_string);	

	switch (val_string[0]) {
	case 'a':
		cmd = "add";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			goto usage;
		}
		cmdLen += 1;
		memcpy(buf, val_string + cmdLen, count - cmdLen);
		argc=sscanf(buf, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx %u %u %u %u",
			&mac.octet[0],&mac.octet[1],&mac.octet[2], &mac.octet[3], \
			&mac.octet[4],&mac.octet[5], &port, &ivl, &vid_fid, &is_static);

		if (argc != 10)
		{
			goto Error;
		}

		memset(&l2_entry, 0x00, sizeof(rtk_l2_ucastAddr_t)); 
		l2_entry.port = port; 
		l2_entry.ivl = ivl; 
		l2_entry.vid_fid = vid_fid; 
		l2_entry.is_static = is_static; 
		rtk_l2_addr_add(&mac, &l2_entry); 
		break;
	case 'd':
		cmd = "del";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			goto usage;
		}
		cmdLen += 1;
		memcpy(buf, val_string + cmdLen, count - cmdLen);
		
		pBuf = buf;
		substr = strsep(&pBuf, " ");
		if (!substr) {
			goto usage;
		}
		
		cmd = "all";
		cmdLen = strlen(cmd);
		
		if (strncmp(substr, cmd, cmdLen) != 0) {
			cmd = "address";
			cmdLen = strlen(cmd);
			
			if (strncmp(substr, cmd, cmdLen) != 0){
				goto usage;
			}
			else{
				if (kstrtouint(pBuf, 0, &address)) {
					goto Error;
				}
				if(RT_ERR_OK != rtk_l2_addr_next_get(READMETHOD_NEXT_L2UC, UTP_PORT0, &address, &ucastAddr))
				{
					printk("rtk_l2_addr_next_get fail\r\n");
					return count;
				}
				rtk_l2_addr_del(&ucastAddr.mac, &ucastAddr);

				printk("rtk_l2_addr_del %02x-%02x-%02x-%02x-%02x-%02x done\r\n",
					ucastAddr.mac.octet[0], ucastAddr.mac.octet[1], ucastAddr.mac.octet[2], \
					ucastAddr.mac.octet[3], ucastAddr.mac.octet[4], ucastAddr.mac.octet[5]);
				break;
			}
		}
		
		while(1)
		{
			address=0;
			if(RT_ERR_OK != rtk_l2_addr_next_get(READMETHOD_NEXT_L2UC, UTP_PORT0, &address, &ucastAddr))
			{
				printk("rtk_l2_addr_next_get fail\r\n");
				break;
			}
			rtk_l2_addr_del(&ucastAddr.mac, &ucastAddr);
		}
		printk("rtk_l2_addr_del delete all done\r\n");
		break;
	
	case 's':
		cmd = "set";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			goto usage;
		}
		
		cmdLen += 1;
		memcpy(buf, val_string + cmdLen, count - cmdLen);
		pBuf = buf;
		substr = strsep(&pBuf, " ");
		if (!substr) {
			goto usage;
		}

		cmd = "br-lan";
		cmdLen = strlen(cmd);
		if (strncmp(substr, cmd, cmdLen) != 0) {
			goto usage;
		}
		
		memset(&l2_entry, 0x00, sizeof(rtk_l2_ucastAddr_t)); 
		br_dev = dev_get_by_name(&init_net, br_name);
		if(br_dev) {
			printk("br-lan Mac Addr = %pMF\n", br_dev->dev_addr);
			memcpy(mac.octet, br_dev->dev_addr, ETHER_ADDR_LEN);
			l2_entry.port = UTP_PORT3; 
			l2_entry.ivl = 0; 
			l2_entry.vid_fid = 0; 
			l2_entry.is_static = 1; 
			rtk_l2_addr_add(&mac, &l2_entry); 
			dev_put(br_dev);
		}
		break;
	default:
usage:
		printk("add <mac> <port> <ivl> <vid_fid> <is_static> \n");
		printk("del all / del address <address> \n");
		printk("set br-lan \n"); 
		break;
	}
Error:
	return count;

}

static struct file_operations rtl8372vb_ucast_tbl_fops = {
	.owner		= THIS_MODULE,
	.open		= rtl8372vb_ucast_tbl_open,
	.read		= seq_read,
	.write		= rtl8372vb_ucast_tbl_write,
	.llseek 	= seq_lseek,  
	.release	= single_release,
};

#define SVLAN_TPID 	0x8100

#define CPU_PORT	UTP_PORT3

static ssize_t rtl8372vb_svlan_write(struct file *filp, const char __user *ubuf,	
	size_t usize, loff_t * off)
{
	int ret = -1;
	rtk_port_t service_port = CPU_PORT;
	rtk_vlan_t svid = 0;
	rtk_uint32 member = 0;
	rtk_uint32 untag = 0;
	rtk_svlan_memberCfg_t svlan;
	rtk_uint32 port = 0;
	rtk_portmask_t servicePort;
	rtk_filter_field_t field;
	rtk_filter_cfg_t cfg;
	rtk_filter_action_t act;
	rtk_uint32 ruleNum = 0;
	int enable = 0;
	rtk_uint32 port_mask = 0;
	rtk_port_t des_port = CPU_PORT;
	rtk_filter_cfg_raw_t filterCfg;

	char buf[16] = {0};
	char *pBuf = NULL;
	char *cmd = NULL;
	int cmdLen = 0;
	int preCmdLen = 0;
	char *substr = NULL;
	char val_string[128] = {0};

	if (usize > sizeof(val_string) - 1)
		return -EINVAL;
	if (copy_from_user(val_string, ubuf, usize))
		return -EFAULT;

	printk("cmd is %s\n", val_string);

	switch (val_string[0]) {
	case 'i':
		cmd = "init";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			goto usage;
		}
		
		cmdLen += 1;
		if (copy_from_user(buf, ubuf + cmdLen, usize - cmdLen)) {
			printk("copy_from_user failed...\n");
			goto Error;
		}

		pBuf = buf;
		substr = strsep(&pBuf, " ");
		if (!substr) {
			goto usage;
		}

		if(kstrtouint(substr, 0, &service_port))
		{
			printk("error!!!!\n");
			goto Error;
		}

		if(service_port < UTP_PORT0 || service_port >= RTK_PORT_MAX)
		{
			printk("service_port out of range\r\n");
			goto Error;
		}

		if ((ret = rtk_svlan_init()) != RT_ERR_OK) {
		    printk("[%s][%d]:rtk_svlan_init failed, ret:%d\n",__FUNCTION__,__LINE__, ret);
		    goto Error;
		}

		if ((ret = rtk_vlan_egrFilterEnable_set(ENABLED)) != RT_ERR_OK) {
			printk("[%s][%d]:rtk_vlan_egrFilterEnable_set failed, ret:%d\n",__FUNCTION__,__LINE__, ret);
			goto Error;
		}

		if ((ret = rtk_svlan_servicePort_add(service_port)) != RT_ERR_OK) {
			printk("[%s][%d]:rtk_svlan_servicePort_add failed, service_port:%d, ret:%d\n",__FUNCTION__, __LINE__, service_port, ret);
			goto Error;
		}

		if ((ret = rtk_svlan_tpidEntry_set(SVLAN_TPID)) != RT_ERR_OK) {
			printk("[%s][%d]:rtk_svlan_tpidEntry_set failed, ret:%d\n",__FUNCTION__,__LINE__, ret);
			goto Error;
		}
		printk("[%s][%d]tpid:0x%x, service_port:%d\n", __FUNCTION__, __LINE__, SVLAN_TPID, service_port);		
		break;
	case 'g':
		cmd = "get";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			goto usage;
		}
		
		cmdLen += 1;
		if (copy_from_user(buf, ubuf + cmdLen, usize - cmdLen)) {
			printk("copy_from_user failed...\n");
			goto Error;
		}

		pBuf = buf;
		substr = strsep(&pBuf, " ");
		if (!substr) {
			goto usage;
		}

		if(kstrtouint(substr, 0, &svid))
		{
			printk("error!!!!\n");
			goto Error;
		}
		
		if ((ret = dal_rtl8373_svlanMbrPortEntry_get(svid, &svlan)) != RT_ERR_OK) {
	        printk("get vlan %d failed...ret=%d\n", svid, ret);
	        goto Error;
	    }

	    printk("mbr=0x%x\n", svlan.memberport.bits[0]);
	    printk("untag=0x%x\n", svlan.untagport.bits[0]);
	    printk("fiden=%hu\n", svlan.fiden);
	    printk("fid=%hu\n", svlan.fid);
	    printk("priority=%hu\n", svlan.priority);
	    printk("efiden=%hu\n", svlan.efiden);
	    printk("efid=%hu\n", svlan.efid);
		printk("chk_ivl_svl=%hu\n", svlan.chk_ivl_svl);
		printk("ivl_svl=%hu\n", svlan.ivl_svl);
		
		break;
	case 's':
		cmd = "set";
		cmdLen = strlen(cmd);
		if (strncmp(val_string, cmd, cmdLen) != 0) {
			goto usage;
		}

		cmdLen += 1;
		if (copy_from_user(buf, ubuf + cmdLen, usize - cmdLen)) {
			printk("copy_from_user failed...\n");
			goto Error;
		}

		pBuf = buf;
		substr = strsep(&pBuf, " ");
		if (!substr) {
			goto usage;
		}
		if (kstrtouint(substr, 0, &svid))
			goto Error;

		substr = strsep(&pBuf, " ");
		if (!substr || !pBuf) {
			goto usage;
		}

		if (kstrtouint(substr, 0, &member))
			goto Error;

		if (kstrtouint(pBuf, 0, &untag))
			goto Error;	

		if ((ret = rtk_svlan_servicePort_get(&servicePort)) != RT_ERR_OK) {
			printk("[%s][%d]:rtk_svlan_servicePort_get failed, ret:%d\n",__FUNCTION__,__LINE__, ret);
			goto Error;
		}

	    memset(&svlan, 0x0, sizeof(rtk_svlan_memberCfg_t));
		svlan.svid = svid;
		svlan.chk_ivl_svl = 0;
		svlan.ivl_svl = 1;

	    for (port = 0; port < RTK_PORT_MAX; port++) {
	        if (member & (0x1 << port)) {
	            RTK_PORTMASK_PORT_SET(svlan.memberport, port);
	        }
	    }

	    for (port = 0; port < RTK_PORT_MAX; port++) {
	        if (untag & (0x1 << port)) {
	            RTK_PORTMASK_PORT_SET(svlan.untagport, port);
	        }
	    }

	    if ((ret = dal_rtl8373_svlanMbrPortEntry_set(svid, &svlan)) != RT_ERR_OK) {
	        printk("set svlan %d failed...ret=%d\n", svid, ret);
	        goto Error;
	    }

		member = member & (~servicePort.bits[0]);
		for (port = 0; port < RTK_PORT_MAX; port++) {
	        if (member & (0x1 << port)) {
				if ((ret = rtk_svlan_defaultSvlan_set(port, svid)) != RT_ERR_OK) {
					printk("rtk_svlan_defaultSvlan_set failed!port:%d, svid:%d, ret:%d\n", port, svid, ret);
					goto Error;
				}
				printk("rtk_svlan_defaultSvlan_set:port:%d, svid:%d\n", port, svid);
	        }
	    }
		break;
	case 'r':
		cmd = "redirect";
		cmdLen = strlen(cmd);

		if (strncmp(val_string, cmd, cmdLen) != 0) {
			printk("[%s][%d]\n",__FUNCTION__,__LINE__);
			goto usage;
		}
		
		preCmdLen = cmdLen;
		preCmdLen += 1;
		cmd = "set";
		cmdLen = strlen(cmd);
		
		if (strncmp(val_string + preCmdLen, cmd, cmdLen) == 0) {
			preCmdLen += cmdLen;
			preCmdLen += 1;

			if (copy_from_user(buf, ubuf + preCmdLen, usize - preCmdLen)) {
				printk("copy_from_user failed...\n");
				goto Error;
			}

			pBuf = buf;
			substr = strsep(&pBuf, " ");
			if (!substr) {
				printk("[%s][%d]\n",__FUNCTION__,__LINE__);
				goto usage;
			}

			if (kstrtouint(substr, 0, &enable))
			{
				printk("[%s][%d]\n",__FUNCTION__,__LINE__);
				goto Error;
			}	
			printk("enable ；%d\n", enable);

			if (0 == enable)
			{
			    if((ret = rtk_filter_igrAcl_cfg_del(0)) != RT_ERR_OK)
			    {
			        printk("rtk_filter_igrAcl_cfg_del fail...ret=%d\n", ret);
			        goto Error;
			    }
			    else
			    {
			        printk("rtk_filter_igrAcl_cfg_del\n");
			    }
			}
			else
			{
				substr = strsep(&pBuf, " ");
				if (!substr || !pBuf) {
					goto usage;
				}

				if (kstrtouint(substr, 0, &port_mask))
				{
					goto Error;
				}
				printk("port_mask ；0x%x\n", port_mask);

				if (kstrtouint(pBuf, 0, &des_port))
				{
					goto Error;
				}
				printk("des_port ；%d\n", des_port);
				
			    /*redirect all packet to cpu port*/
			    if((ret=rtk_filter_igrAcl_init()) != RT_ERR_OK)
			    {
			        printk("rtk_filter_igrAcl_init failed!\n");
			        goto Error;
			    }

			    memset(&cfg, 0x00, sizeof(rtk_filter_cfg_t));
			    memset(&act, 0x00, sizeof(rtk_filter_action_t));
			    memset(&field, 0x00, sizeof(rtk_filter_field_t));

			    field.fieldType = FILTER_FIELD_DMAC;
			    if((ret = rtk_filter_igrAcl_field_add(&cfg, &field)) != RT_ERR_OK)
			    {
			        printk("rtk_filter_igrAcl_field_add fail...ret=%d\n", ret);
			        goto Error;
			    }

				cfg.activeport.value.bits[0] = 0x0;
				RTK_PORTMASK_ALLPORT_SET(cfg.activeport.mask);
				
				for (port = 0; port < RTK_PORT_MAX; port++) {
				   if (port_mask & (0x1 << port)) {
					   RTK_PORTMASK_PORT_CLEAR(cfg.activeport.mask, port);
				   }
				}

			    cfg.invert = FALSE;
			    act.actEnable[FILTER_ENACT_REDIRECT] = TRUE;
			    act.filterPortmask.bits[0] = (1<<des_port);
				printk("port:0x%x, port_mask:0x%x, des_port:0x%x\n", cfg.activeport.value.bits[0], cfg.activeport.mask.bits[0], act.filterPortmask.bits[0]);
			    if((ret = rtk_filter_igrAcl_cfg_add(0, &cfg, &act, &ruleNum)) != RT_ERR_OK)
			    {
			        printk("rtk_filter_igrAcl_cfg_add fail...ret=%d\n", ret);
			        goto Error;
			    }
			}
		}
		else {
			cmd = "get";
			cmdLen = strlen(cmd);

			if (strncmp(val_string + preCmdLen, cmd, cmdLen) == 0) {
				memset(&filterCfg, 0x00, sizeof(rtk_filter_cfg_raw_t));
			    memset(&act, 0x00, sizeof(rtk_filter_action_t));

				if((ret = rtk_filter_igrAcl_cfg_get(0, &filterCfg, &act)) != RT_ERR_OK)
			    {
			        printk("rtk_filter_igrAcl_cfg_get fail...ret=%d\n", ret);
			        goto Error;
			    }
				printk("port:0x%x, port_mask:0x%x, des_port:0x%x\n", 
						filterCfg.activeport.value.bits[0], filterCfg.activeport.mask.bits[0], act.filterPortmask.bits[0]);
			}
			else {
				goto usage;
			}
		}
		break;
	default:
usage:
		printk("Unknown cmd, vlan support list:\n");
		printk("init <service_port>\nget <vid>\nset <vid> <membermap> <untagmap>\n");
		printk("redirect set <enable> [<port mask> <des port>]\n");
		printk("redirect get\n");
		break;
	}

Error:
	return usize;	
}

static struct file_operations rtl8372vb_svlan_fops = {
	.owner		= THIS_MODULE,
	.open		= NULL,
	.read		= NULL,
	.write		= rtl8372vb_svlan_write,
	.llseek 	= NULL,  
	.release	= NULL,
};

static int rtl8372vb_proc_init(void)
{
	struct proc_dir_entry * procRegDir = NULL;

	PRINT("init\r\n");

	procRegDir = proc_mkdir("rtl8372vb", NULL);


	proc_create("mib_cnt_partial", 0, procRegDir, &rtl8372vb_mib_cnt_partial_fops);

	proc_create("vlan", 0, procRegDir, &rtl8372vb_vlan_fops);

	proc_create("port", 0, procRegDir, &rtl8372vb_port_fops);

	proc_create("flow_control", 0, procRegDir, &rtl8372vb_flow_control_fops);

	proc_create("eee", 0, procRegDir, &rtl8372vb_eee_fops);

	proc_create("reg_read", 0, procRegDir, &rtl8372vb_reg_read_fops);

	proc_create("reg_write", 0, procRegDir, &rtl8372vb_reg_write_fops);

	proc_create("phyStatus_get", 0, procRegDir, &rtl8372vb_phyStatus_get_fops);
	
	proc_create("phy", 0, procRegDir, &rtl8372vb_port_phy_fops);
	
	proc_create("sds_reg_read", 0, procRegDir, &rtl8372vb_sds_reg_read_fops);

	proc_create("sds_reg_write", 0, procRegDir, &rtl8372vb_sds_reg_write_fops);

	proc_create("ucast_tbl", 0, procRegDir, &rtl8372vb_ucast_tbl_fops);
	
	proc_create("svlan", 0, procRegDir, &rtl8372vb_svlan_fops);

	return 0;
}

static int rtl8372vb_proc_exit(void)
{
    struct proc_dir_entry * procRegDir = NULL;

    PRINT("proc exit\r\n");

    if (rtl8372_proc_file)
    {
        remove_proc_entry("ucast_tbl", rtl8372_proc_file);
        remove_proc_entry("sds_reg_write", rtl8372_proc_file);
        remove_proc_entry("sds_reg_read", rtl8372_proc_file);
        remove_proc_entry("phy", rtl8372_proc_file);
        remove_proc_entry("phyStatus_get", rtl8372_proc_file);
        remove_proc_entry("reg_write", rtl8372_proc_file);
        remove_proc_entry("reg_read", rtl8372_proc_file);
        remove_proc_entry("eee", rtl8372_proc_file);
        remove_proc_entry("flow_control", rtl8372_proc_file);
        remove_proc_entry("port", rtl8372_proc_file);
        remove_proc_entry("vlan", rtl8372_proc_file);
        remove_proc_entry("mib_cnt_partial", rtl8372_proc_file);
        remove_proc_entry(EXT_SWITCH_PROC_FILE, NULL);
        rtl8372_proc_file = NULL;
    }

    return 0;
}

rtk_api_ret_t rtk_portSaMovingForbid_set(rtk_uint32 port, rtk_uint32 forbid)
{
    rtk_api_ret_t retVal;

    RTK_API_LOCK();
    retVal = dal_rtl8373_l2_portSaMovingForbid_set(port, forbid);
    RTK_API_UNLOCK();

    return retVal;
}
#endif

#endif /* defined(CONFIG_TP_EXT_SWITCH_RTL8367S) || defined(CONFIG_TP_EXT_SWITCH_RTL8367_ALL) || defined(CONFIG_TP_EXT_SWITCH_RTL8372)*/

static void extphy_proc_exit(void)
{
#if defined(CONFIG_TP_EXT_SWITCH_RTL8367S) || defined(CONFIG_TP_EXT_SWITCH_RTL8367_ALL)
    if (rtl8367s_proc_file) {
        remove_proc_entry(EXT_SWITCH_PROC_FILE, proc_dir);
        rtl8367s_proc_file = NULL;
    }

    if (rtl8367s_proc_phyStatus_file) {
        remove_proc_entry(EXT_SWITCH_PROC_PHYSTATUS_FILE, proc_dir);
        rtl8367s_proc_phyStatus_file = NULL;
    }
#endif

#if defined(CONFIG_TP_EXT_SWITCH_RTL8372)
    rtl8372vb_proc_exit();
#endif

    if (proc_dir)
    {
        remove_proc_entry(PROC_DIR, NULL);
        proc_dir = NULL;
    }
}

int extphy_proc_init(void)
{
    int status = 0;

    proc_dir = proc_mkdir(PROC_DIR, NULL);
    if (!proc_dir)
    {
        pr_err("Failed to create PROC directory %s.\n",
            PROC_DIR);
        goto error;
    }

#if defined(CONFIG_TP_EXT_SWITCH_RTL8367S) || defined(CONFIG_TP_EXT_SWITCH_RTL8367_ALL)
    rtl8367s_proc_file = proc_create_cmd(EXT_SWITCH_PROC_FILE, proc_dir,
        &rtl8367s_command_table);
    if (!rtl8367s_proc_file) {
        pr_err("Failed to create %s\n", EXT_SWITCH_PROC_FILE);
        goto error;
    }

    rtl8367s_proc_phyStatus_file = proc_create(EXT_SWITCH_PROC_PHYSTATUS_FILE, S_IRUGO, proc_dir, &rtl8367s_proc_fops);
    if (!rtl8367s_proc_phyStatus_file) {
        pr_err("Failed to create %s\n", EXT_SWITCH_PROC_PHYSTATUS_FILE);
        goto error;
    }
#endif

#if defined(CONFIG_TP_EXT_SWITCH_RTL8372)
    rtl8372vb_proc_init();
#endif

    return status;

error:
    if (proc_dir)
        extphy_proc_exit();

    status = -EIO;
    return status;
}
#endif /* PHY_PROC_FS */

#if 0
int phy_devices_toextsw_init(void)
{
    int ret = 0;
    uint32_t i = 0;
    phy_dev_t *phy_dev = NULL;

    for (i = 0; i < MAX_PHY_DEVS; i++)
    {
        phy_dev = &phy_devices[i];

        if (phy_dev->phy_drv == NULL)
            continue;

        if (!PhyIsExtPhyId(phy_dev) || !PhyIsPortConnectedToExternalSwitch(phy_dev))
            continue;

        printk("[%s:%d]dev(0x%p) addr %d name %s init\n", __FUNCTION__, __LINE__,
                phy_dev, phy_dev->addr, phy_dev->name);

        /*
         * power down as same as in port_mac_phy_init()
         */
        if((ret = phy_dev_init(phy_dev))
            || (ret = phy_dev_power_set(phy_dev, 0))) {
            printk("[%s:%d]dev(0x%p) addr %d name %s init fail\n", __FUNCTION__, __LINE__,
                phy_dev, phy_dev->addr, phy_dev->name);
            goto Error;
        }

        /*
         * TODO: add flag to identify extsw type
         *  only for rtl8367s now
         */
#if defined(CONFIG_TP_EXT_SWITCH_RTL8367S) || defined(CONFIG_TP_EXT_SWITCH_RTL8367_ALL)
        /* 
         * temporal fixup for BCM50901E
         * corrected in phy fw 0.2.0
         */
        //phy_dev_polarity_compat(phy_dev);

        phy_register_polling_timer(phy_dev, rtl8367s_extphy_link_change_cb);
#endif
    }

Error:
    return ret;
}
EXPORT_SYMBOL(phy_devices_toextsw_init);
#endif

#define SERDES_TOEXT_ADDR       6
static void local_dt_gpio_set_value(dt_gpio_desc desc, int value)
{
    gpiod_set_value(desc, value);
}

static int local_dt_gpio_exists(dt_gpio_desc desc)
{
    return !!desc;
}

static void extphy_reset_lift(void)
{
    phy_dev_t *phy_dev = NULL;
    int ms = 120;

    phy_dev = phy_dev_get(PHY_TYPE_UNKNOWN, SERDES_TOEXT_ADDR);
    if(!phy_dev)
        return;

    if (local_dt_gpio_exists(phy_dev->gpiod_phy_power))
    {
        printk("Power up PHY at address 0x%x\n", phy_dev->addr);
        local_dt_gpio_set_value(phy_dev->gpiod_phy_power, 1);
        udelay(5000);
        udelay(5000);
    }

    if (local_dt_gpio_exists(phy_dev->gpiod_phy_reset))
    {
        printk("Un-reset PHY at address 0x%x\n", phy_dev->addr);
        local_dt_gpio_set_value(phy_dev->gpiod_phy_reset, 1);
        while (ms--)
            udelay(1000);
        local_dt_gpio_set_value(phy_dev->gpiod_phy_reset, 0);
        udelay(5000);
        udelay(5000);
    }
}

#if defined(CONFIG_TP_EXT_SWITCH_RTL8367S) || defined(CONFIG_TP_EXT_SWITCH_RTL8367_ALL)
int extsw_rtk_init(void)
{
    int ret = 0;
    rtk_port_mac_ability_t portability;

    //extphy_reset_lift();

    if ((ret = rtk_switch_init()) != RT_ERR_OK) {
        printk("initial external switch rtl8367s failed...ret=%d\n", ret);
        goto end;
    }

    portability.forcemode = MAC_FORCE;
    portability.speed = PORT_SPEED_2500M;
    portability.duplex = FULL_DUPLEX;
    portability.link = PORT_LINKUP;
    portability.nway = DISABLED;
    portability.txpause = ENABLED;
    portability.rxpause = ENABLED;

    if ((ret = rtk_port_macForceLinkExt_set(EXT_PORT0, MODE_EXT_HSGMII, &portability)) != RT_ERR_OK) {
        printk("port %d force external mac link failed...ret=%d\n", EXT_PORT0, ret);
        goto end;
    }

    if ((ret = rtk_port_sgmiiNway_set(EXT_PORT0, DISABLED)) != RT_ERR_OK) {
        printk("port %d set sgmii nway failed...ret=%d\n", EXT_PORT0, ret);
        goto end;
    }

#if 0
    if ((ret = rtk_port_macForceLinkExt_set(EXT_PORT1, MODE_EXT_HSGMII, &portability)) != RT_ERR_OK) {
        printk("port %d force external mac link failed...ret=%d\n", EXT_PORT1, ret);
        goto end;
    }
    
    if ((ret = rtk_port_sgmiiNway_set(EXT_PORT1, DISABLED)) != RT_ERR_OK) {
        printk("port %d set sgmii nway failed...ret=%d\n", EXT_PORT1, ret);
        goto end;
    }
#endif

    if ((ret = rtk_vlan_init()) != RT_ERR_OK) {
        printk("init vlan failed...ret=%d\n", ret);
        goto end;
    }

    printk("rtl8367s initial done!\n");

end:
    return ret;
}
#elif defined(CONFIG_TP_EXT_SWITCH_RTL8372)
int extsw_rtk_init(void)
{
	uint32_t ret = 0;

	//rtl8372vb_gpio_reset(25); //hardware reset

	PRINT("init 8372vb!!!!\r\n");

	if ((ret = rtk_switch_init()) != RT_ERR_OK) {
		PRINT("!!!rtk_switch_init failed...ret=%d\n", ret);
		return ret;
	}

	if ((ret = rtk_sdsMode_set(SERDES_ID0, SERDES_10GR)) != RT_ERR_OK) {
		PRINT("!!!sdsMode set failed...ret=%d\n", ret);
		return ret;
	}

	if (rtk_port_sdsNway_set(SERDES_ID0, SERDES_10GR, 0) != RT_ERR_OK)
	{
		PRINT("!!!sdsNway set failed...ret=%d\n", ret);
	}
	
	if ((ret = rtk_vlan_init()) != RT_ERR_OK) {
		PRINT("!!!init vlan failed...ret=%d\n", ret);
		return ret;
	}

	if ((ret = rtk_l2_limitLearningCnt_set(UTP_PORT3, 0)) != RT_ERR_OK) {
		PRINT("!!!close cpu port learning failed...ret=%d\n", ret);
		return ret;
	}

	if ((ret = rtk_portSaMovingForbid_set(UTP_PORT3, 0)) != RT_ERR_OK) {
		PRINT("!!!close SA moving failed...ret=%d\n", ret);
		return ret;
	}

	//rtl8372vb_proc_init();

	delay_loop(2000);
	RTK_API_LOCK();
	fw_reset_flow_tgr(0);
	RTK_API_UNLOCK();


	PRINT("done!!!\n");

	return 0;

}
#endif

int __init extphysw_init(void)
{
	int rc = 0;

#if defined(CONFIG_TP_EXT_SWITCH_RTL8367S) || defined(CONFIG_TP_EXT_SWITCH_RTL8367_ALL) || defined(CONFIG_TP_EXT_SWITCH_RTL8372)
    if((rc = extsw_rtk_init()) != 0)
    {
        goto end;
    }
#endif

    //phy_devices_toextsw_init();

#if 1//defined(PHY_PROC_FS)
    extphy_proc_init();
#endif

end:
    return rc;
}

static void extphysw_exit(void)
{
#if 1//defined(PHY_PROC_FS)
    extphy_proc_exit();
#endif
}

module_init(extphysw_init);
module_exit(extphysw_exit);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("external phy/switch driver");
MODULE_INFO(intree, "Y");

