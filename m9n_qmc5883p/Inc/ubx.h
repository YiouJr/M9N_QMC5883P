/*
 * ubx.h
 *
 *  Created on: Jan 22, 2026
 *      Author: Matthaios Giannoutsos
 */

#ifndef INC_UBX_H_
#define INC_UBX_H_

#include <stdint.h>

#include "../../m9n_qmc5883p/Inc/UBX/mon_ver.h"
#include "../../m9n_qmc5883p/Inc/UBX/nav_pvt.h"
#include "../../m9n_qmc5883p/Inc/UBX/nav_sat.h"
#include "../../m9n_qmc5883p/Inc/UBX/nav_status.h"
#include "../../m9n_qmc5883p/Inc/UBX/nav_velned.h"

typedef struct {
	nav_pvt_t		*nav_pvt;
	nav_sat_t		*nav_sat;
	nav_status_t	*nav_status;
	nav_velned_t	*nav_velned;
	mon_ver_t		*mon_ver;
} UBX_typedef;

uint16_t decode_UBX(uint8_t *data);

uint16_t calculate_ck(uint8_t *data, uint16_t len);

uint16_t print_ubx(char *str);

void debug_ubx(uint8_t *dump, char *str, uint16_t *p, uint16_t *l);

#endif /* INC_UBX_H_ */
