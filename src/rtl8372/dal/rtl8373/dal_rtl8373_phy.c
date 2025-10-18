/* MDIO Manageable Device(MDD) address*/
#include <dal_rtl8373_phy.h>

#include <dal_rtl8373_drv.h>
#include <linux/string.h>
#include <rtk_error.h>

//#include "port.h"



/* Function Name:
*      phy_common_c45_an_restart
* Description:
*      Get ability advertisement for auto-negotiation of the specific port
* Input:
*      port - port id
* Output:
*      pAbility - pointer to PHY auto-negotiation abWility
* Return:
*      RT_ERR_OK     - OK
*      RT_ERR_FAILED - invalid parameter
* Note:
*      1000 is vendor specific in C45.
*/
rtk_api_ret_t dal_rlt8373_phy_common_c45_an_restart(rtk_port_t port)
{
    rtk_int32   ret;
    rtk_uint32 phyData = 0;

    if ((ret = dal_rtl8373_phy_read(port, PHY_MMD_AN, 0, &phyData)) != RT_ERR_OK)
        return ret;

    if (phyData & BIT_12) /*AN is enabled*/
    {
        phyData |= BIT_9; /*AN restart*/
        if ((ret = dal_rtl8373_phy_write( 1UL<<port, PHY_MMD_AN, 0, phyData)) != RT_ERR_OK)
            return ret;
    }
    
    return ret;
}

/* Function Name:
 *      phy_common_c45_autoNegoEnable_get
 * Description:
 *      Get the auto-negotiation state of the specific port
 * Input:
 *      port - port id
 * Output:
 *      pEnable - pointer to output the auto-negotiation state
 * Return:
 *      RT_ERR_OK     - OK
 *      RT_ERR_FAILED - invalid parameter
 * Note:
 *      None
 */
rtk_api_ret_t dal_rlt8373_phy_common_c45_autoNegoEnable_get( rtk_port_t port, rtk_enable_t *pEnable)
{
    rtk_api_ret_t   ret;
    rtk_uint32 phyData = 0;

    if ((ret = dal_rtl8373_phy_read( port, PHY_MMD_AN, 0, &phyData)) != RT_ERR_OK)
        return ret;

    *pEnable = (phyData & BIT_12) ? ENABLED : DISABLED;

    return ret;
}

/* Function Name:
 *      phy_common_c45_autoNegoEnable_set
 * Description:
 *      Set the auto-negotiation state of the specific port and restart auto-negotiation for enabled state.
 * Input:
 *      port - port id
 *      enable - auto-negotiation state
 * Output:
 *      None
 * Return:
 *      RT_ERR_OK     - OK
 *      RT_ERR_FAILED - invalid parameter
 * Note:
 *      None
 */
rtk_api_ret_t dal_rlt8373_phy_common_c45_autoNegoEnable_set(rtk_port_t port, rtk_enable_t enable)
{
    rtk_api_ret_t   ret;
    rtk_uint32  phyData = 0;

    if ((ret = dal_rtl8373_phy_read(port, PHY_MMD_AN, 0, &phyData)) != RT_ERR_OK)
        return ret;
    phyData &= (~(BIT_12 | BIT_9));
    phyData |= (enable == ENABLED) ? (BIT_12 | BIT_9) : (0);

    ret = dal_rtl8373_phy_write(1UL<<port, PHY_MMD_AN, 0, phyData);
    return ret;
}

/* Function Name:
 *      phy_autoNegoAbility_set
 * Description:
 *      Set ability advertisement for auto-negotiation of the specific port
 * Input:
 *      unit - unit id
 *      port - port id
 *      pAbility  - auto-negotiation ability that is going to set to PHY
 * Output:
 *      None
 * Return:
 *      RT_ERR_OK     - OK
 *      RT_ERR_FAILED - invalid parameter
 * Note:
 *      None
 */
rtk_api_ret_t dal_rlt8373_phy_autoNegoAbility_set(rtk_port_t port, rtk_port_phy_ability_t *pAbility)
{
    rtk_api_ret_t   ret = RT_ERR_OK;
    rtk_uint32  phyData = 0;

    if ((ret = dal_rtl8373_phy_read( port, PHY_MMD_AN, 16, &phyData)) != RT_ERR_OK)
        return ret;

    phyData &= (~(BIT_5 | BIT_6 | BIT_7 | BIT_8 | BIT_10 | BIT_11));

    phyData |= (pAbility->Half_10) ? (BIT_5) : (0);
    phyData |= (pAbility->Full_10) ? (BIT_6) : (0);
    phyData |= (pAbility->Half_100) ? (BIT_7) : (0);
    phyData |= (pAbility->Full_100) ? (BIT_8) : (0);
    phyData |= (pAbility->FC) ? (BIT_10) : (0);
    phyData |= (pAbility->AsyFC) ? (BIT_11) : (0);

    if ((ret = dal_rtl8373_phy_write(1UL<<port, PHY_MMD_AN, 16, phyData)) != RT_ERR_OK)
        return ret;

    if ((ret = dal_rtl8373_phy_read(port, PHY_MMD_AN, 32, &phyData)) != RT_ERR_OK)
        return ret;

    phyData &= (~(BIT_7 | BIT_8 | BIT_12));
    phyData |= (pAbility->adv_2_5G) ? (BIT_7) : (0);
#if defined(RTL8261N_SDS0)||defined(RTL8261N_SDS1)
    phyData |= (pAbility->adv_5G) ? (BIT_8) : (0);
    phyData |= (pAbility->adv_10GBase_T) ? (BIT_12) : (0);
#endif
    if ((ret = dal_rtl8373_phy_write(1UL<<port, PHY_MMD_AN, 32, phyData)) != RT_ERR_OK)

        return ret;

    if ((ret = dal_rtl8373_phy_read(port, PHY_MMD_VEND2, 0xA412, &phyData)) != RT_ERR_OK)
        return ret;

    phyData &= (~(BIT_9));
    phyData |= (pAbility->Full_1000) ? (BIT_9) : (0);

    if ((ret = dal_rtl8373_phy_write( 1UL<<port, PHY_MMD_VEND2, 0xA412, phyData)) != RT_ERR_OK)
        return ret;
    if ((ret = dal_rlt8373_phy_common_c45_an_restart(port) != RT_ERR_OK))
    {
    //printf("line %d\n",(uint16)__LINE__);
    return ret;
    }

    return ret;
}

/* Function Name:
 *      dal_rlt8373_phy_conmmon_c45_autoSpeed_set
 * Description:
 *      Set phy ability for the specific port
 * Input:
 *      port - port id
 *      pAbility  - phy ability
 * Output:
 *      None
 * Return:
 *      RT_ERR_OK     - OK
 *      RT_ERR_FAILED - invalid parameter
 * Note:
 *      None
 */

rtk_api_ret_t dal_rlt8373_phy_conmmon_c45_autoSpeed_set(rtk_port_t port, rtk_port_phy_ability_t *pAbility)
{
	rtk_uint32 ret = RT_ERR_FAILED;
	rtk_enable_t AutoNegotiationEn = 1;
	rtk_port_phy_ability_t ability;
	
	memset(&ability,0,sizeof(rtk_port_phy_ability_t));
		
	ability.Half_10 		= pAbility->Half_10;
	ability.Full_10 		= pAbility->Full_10;
	ability.Half_100		= pAbility->Half_100;
	ability.Full_100		= pAbility->Full_100;
	ability.Half_1000		= pAbility->Half_1000;
	ability.Full_1000		= pAbility->Full_1000;
	ability.adv_2_5G   = pAbility->adv_2_5G;
	ability.adv_5G   = pAbility->adv_5G;
	ability.adv_10GBase_T	=  pAbility->adv_10GBase_T;
	ability.FC				= pAbility->FC;
	ability.AsyFC			= pAbility->AsyFC;

	if ((ret = dal_rlt8373_phy_common_c45_autoNegoEnable_set(port, AutoNegotiationEn)) != RT_ERR_OK)
	{
		return ret;
	}
	
	if ((ret = dal_rlt8373_phy_autoNegoAbility_set(port, &ability)) != RT_ERR_OK)
	{
		return ret;
	}

	return RT_ERR_OK;

}

