/*
 * gps_lib.h
 *
 *  Created on: Jan 21, 2026
 *      Author: Matthaios Giannoutsos
 */

#ifndef INC_GPS_LIB_H_
#define INC_GPS_LIB_H_

#include <stdlib.h>
#include <string.h>

#include "../../m9n_qmc5883p/Inc/nmea.h"

typedef struct {
	uint8_t		time_hour;
	uint8_t		time_min;
	uint8_t		time_sec;
	char		status;
	uint8_t		lat_d;
	uint32_t	lat_m;
	uint8_t		lon_d;
	uint32_t	lon_m;
	uint32_t	speed;
	uint32_t	course;
	uint8_t		date_day;
	uint8_t		date_month;
	uint8_t		date_year;
	char		mode;

	uint8_t		quality;
	uint8_t		num_sv;
	uint32_t	hdop;
	uint32_t	alt;
} GPS_typedef;

void GPS_Update(uint8_t *data, uint16_t data_len);

uint16_t print_gps_data(char *str);

uint16_t debug_gps_data(uint8_t *dump, char *str, uint16_t len);

uint32_t parse_float(char *string);

#endif /* INC_GPS_LIB_H_ */
