/*
 * nmea.h
 *
 *  Created on: Jan 22, 2026
 *      Author: Matthaios Giannoutsos
 */

#ifndef INC_NMEA_H_
#define INC_NMEA_H_

#include "../../m9n_qmc5883p/Inc/NMEA/gnrmc.h"
#include "../../m9n_qmc5883p/Inc/NMEA/gngga.h"
#include "../../m9n_qmc5883p/Inc/NMEA/gnvtg.h"
#include <stdint.h>

typedef struct {
	gnrmc_t	*gnrmc;
	gngga_t	*gngga;
	gnvtg_t	*gnvtg;
} NMEA_typedef;

uint16_t decode_nmea(const char *data);

uint16_t decode_nmea_void(const char *data);

uint16_t decode_nmea_field(const char *data, char *value);

uint8_t validate_checksum(const char *data);

uint16_t print_nmea(char *str);

void debug_nmea(char *dump, char *str, uint16_t *p, uint16_t *l);

NMEA_typedef *nmea_get(void);

#endif /* INC_NMEA_H_ */
