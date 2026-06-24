/*
 * nmea->c
 *
 *  Created on: Jan 22, 2026
 *      Author: Matthaios Giannoutsos
 */

#include "../../m9n_qmc5883p/Inc/nmea.h"
#include "../../m9n_qmc5883p/Inc/NMEA/nmea_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static NMEA_typedef *nmea = 0;


static inline void nmea_init(void){
	if (nmea == 0) nmea = malloc(sizeof(NMEA_typedef));
	memset(nmea, 0, sizeof(NMEA_typedef));
}

//static void deinit(){
//	if (nmea->gnrmc != 0) free(nmea->gnrmc);
//	nmea->gnrmc = 0;
//	if (nmea->gngga != 0) free(nmea->gngga);
//	nmea->gngga = 0;
//	if (nmea->gnvtg != 0) free(nmea->gnvtg);
//	nmea->gnvtg = 0;
//	free(nmea);
//	nmea = 0;
//}

uint16_t decode_nmea(const char *data){
	if (validate_checksum(data) != 1) return 1;
	nmea_init();

	if ( strncmp(data, "$GNRMC", 6 ) == 0){
		init_nmea_gnrmc(&nmea->gnrmc);
		return decode_nmea_gnrmc(data, nmea->gnrmc);
	}
	else if ( strncmp(data, "$GNGGA", 6 ) == 0){
		init_nmea_gngga(&nmea->gngga);
		return decode_nmea_gngga(data, nmea->gngga);
	}
	else if ( strncmp(data, "$GNVTG", 6 ) == 0){
		init_nmea_gnvtg(&nmea->gnvtg);
		return decode_nmea_gnvtg(data, nmea->gnvtg);
	}
	else return decode_nmea_void(data);
}

uint16_t print_nmea(char *str){
	uint16_t len = 0;
	if (nmea){
		if (nmea->gnrmc) len += print_nmea_gnrmc(str, nmea->gnrmc);
		if (nmea->gngga) len += print_nmea_gngga(str, nmea->gngga);
		if (nmea->gnvtg) len += print_nmea_gnvtg(str, nmea->gnvtg);
	}
	return len;
}

void debug_nmea(char *dump, char *str, uint16_t *p, uint16_t *l){
	do{
		str[*l] = dump[*p];
		(*p)++; (*l)++;
	}while (dump[(*p)-2] != 0x0D && dump[(*p)-1] != 0x0A);
}
