/**
 * TDS (Total Dissolved Solids) Meter Driver
 */

#ifndef TDS_H
#define TDS_H

#include <stdint.h>

void tds_init(void);
float tds_read_ppm(float water_temp_c);
uint16_t tds_read_raw(void);

#endif /* TDS_H */
