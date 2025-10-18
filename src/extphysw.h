#ifndef __EXTPHYSW_H__
#define __EXTPHYSW_H__

extern int bus_sf2_ethsw_c22_read(uint32_t addr, uint16_t reg, uint16_t *val);
extern int bus_sf2_ethsw_c22_write(uint32_t addr, uint16_t reg, uint16_t val);

extern switch_chip_t g_switch_chip;

#endif /* __EXTPHYSW_H__ */
