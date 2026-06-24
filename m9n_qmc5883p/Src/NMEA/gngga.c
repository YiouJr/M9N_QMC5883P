/*
 * gngga.c
 *
 *  Created on: Jan 26, 2026
 *      Author: Matthaios Giannoutsos
 */

#include "../../Inc/NMEA/gngga.h"
#include "../../Inc/NMEA/nmea_utils.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void init_nmea_gngga(gngga_t **p){
	if (*p == 0) *p = malloc(sizeof(gngga_t));
	memset(*p, 0, sizeof(gngga_t));
}
void deinit_nmea_gngga(gngga_t **p){
	if (*p != 0){
		free(*p);
		*p = 0;
	}
}

uint16_t decode_nmea_gngga(const char *data, gngga_t *out){
	uint16_t ptr = 0;
	uint8_t field_num = 0;
	char array[MAX_SENTENCE_LEN][MAX_WORD_LEN];

	ptr += decode_nmea_field(&data[ptr], array[0]);

	while(data[ptr] != '*'){
		memset(array[field_num], 0, MAX_WORD_LEN);
		ptr += decode_nmea_field(&data[ptr], array[field_num]);
		field_num ++;
	}

	out->time_hour	= (uint8_t) ( (uint32_t) atoi( array[GNGGA_TIME] ) / 10000 );
	out->time_min	= (uint8_t) ( (uint32_t) atoi( array[GNGGA_TIME] ) % 10000 / 100 );
	out->time_sec	= (uint8_t) ( (uint32_t) atoi( array[GNGGA_TIME] ) % 100 );
	out->time_ms	= 0;//( (uint8_t) atoi( data[GNGGA_TIME]+7 ) );
	out->lat_d		= (uint8_t) ( (uint32_t) atoi( array[GNGGA_LAT] ) / 100 );
	out->lat_m		= parse_float( array[GNGGA_LAT]+2 );
	out->lat_ns		= *array[GNGGA_LAT_NS];
	out->lon_d		= (uint8_t) ( (uint32_t) atoi( array[GNGGA_LON] ) / 100 );
	out->lon_m		= parse_float( array[GNGGA_LON]+3 );
	out->lon_ew		= *array[GNGGA_LON_EW];
	out->quality	= (uint8_t) atoi( array[GNGGA_QUALITY] );
	out->num_sv		= (uint8_t) atoi( array[GNGGA_NUM_SV] );
	out->hdop		= parse_float( array[GNGGA_HDOP] );
	out->alt		= parse_float( array[GNGGA_ALT] );
	out->alt_unit	= *array[GNGGA_ALT_UNIT];
	out->sep		= 0;//*data[GNGGA_SEP]);
	out->sep_unit	= 0;//*data[GNGGA_SEP_UNIT]);
	out->diff_age	= parse_float( array[GNGGA_DIFF_AGE] );
	out->diff_sta	= (uint16_t) atoi( array[GNGGA_DIFF_STA] );

	while (data[ptr-2] != 0x0D && data[ptr-1] != 0x0A) ptr++;
	return ptr;
}

uint16_t print_nmea_gngga(char *str, gngga_t *out){
	uint16_t l = 0;
	l += sprintf(str+l, "NMEA GNGGA\r\n");
	l += sprintf(str, "Altitude: %ld\r\nSatellites: %d\r\n", out->alt, out->num_sv);
	return l;
}
