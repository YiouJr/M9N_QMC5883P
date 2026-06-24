/*
 * gnrmc.c
 *
 *  Created on: Jan 26, 2026
 *      Author: Matthaios Giannoutsos
 */

#include "../../Inc/NMEA/gnrmc.h"
#include "../../Inc/NMEA/nmea_utils.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void init_nmea_gnrmc(gnrmc_t **p){
	if (*p == 0) *p = malloc(sizeof(gnrmc_t));
	memset(*p, 0, sizeof(gnrmc_t));
}
void deinit_nmea_gnrmc(gnrmc_t **p){
	if (*p != 0){
		free(*p);
		*p = 0;
	}
}

uint16_t decode_nmea_gnrmc(const char *data, gnrmc_t *out){
	uint16_t ptr = 0;
	uint8_t field_num = 0;
	char array[MAX_SENTENCE_LEN][MAX_WORD_LEN];

	ptr += decode_nmea_field(data, array[0]);

	while(data[ptr] != '*'){
		memset(array[field_num], 0, MAX_WORD_LEN);
		ptr += decode_nmea_field(&data[ptr], array[field_num]);
		field_num ++;
	}

	out->time_hour	= ( (uint32_t) atoi( array[GNRMC_TIME] ) ) / 10000;
	out->time_min	= ( (uint32_t) atoi( array[GNRMC_TIME] ) ) % 10000 / 100;
	out->time_sec	= ( (uint32_t) atoi( array[GNRMC_TIME] ) ) % 100;
	out->time_ms	= 0;//( (uint8_t) atoi( data[GNRMC_TIME]+7 ) );
	out->status		= *array[GNRMC_STATUS];
	out->lat_d		= (uint8_t) ( (uint32_t) atoi( array[GNRMC_LAT] ) / 100 );
	out->lat_m		= parse_float( array[GNRMC_LAT]+2 );
	out->lat_ns		= *array[GNRMC_LAT_NS];
	out->lon_d		= (uint8_t) ( (uint32_t) atoi( array[GNRMC_LON] ) / 100 );
	out->lon_m		= parse_float( array[GNRMC_LON]+3 );
	out->lon_ew		= *array[GNRMC_LON_EW];
	out->speed		= parse_float( array[GNRMC_SPEED] );
	out->course		= parse_float( array[GNRMC_COURSE] );
	out->date_day	= (uint8_t) ( (uint32_t) atoi( array[GNRMC_DATE] ) / 10000 );
	out->date_month	= (uint8_t) ( (uint32_t) atoi( array[GNRMC_DATE] ) % 10000 / 100 );
	out->date_year	= (uint8_t) ( (uint32_t) atoi( array[GNRMC_DATE] ) % 100 );
	out->mode		= *array[GNRMC_MODE];
	out->nav_status	= *array[GNRMC_NAV_STATUS];

	while (data[ptr-2] != 0x0D && data[ptr-1] != 0x0A) ptr++;
	return ptr;
}

uint16_t print_nmea_gnrmc(char *str, gnrmc_t *out){
	uint16_t l = 0;
	l += sprintf(str+l, "NMEA GNRMC\r\n");
	l += sprintf(str+l, "Date: %02d/%02d/%02d\r\nTime: %02d:%02d:%02d\r\n",
			out->date_day, out->date_month, out->date_year, out->time_hour, out->time_min, out->time_sec);
	l += sprintf(str+l, "Status: %c\tMode: %c\r\nLat: %d.%ld\r\nLon: %d.%ld\r\nSpeed: %ld.%03ld\tCourse: %ld\r\n",
			out->status, out->mode, out->lat_d, out->lat_m, out->lon_d, out->lon_m, out->speed/1000, out->speed%1000, out->course);
	return l;
}
