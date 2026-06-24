/*
 * gnvtg.c
 *
 *  Created on: Jan 26, 2026
 *      Author: Matthaios Giannoutsos
 */

#include "../../Inc/NMEA/gnvtg.h"
#include "../../Inc/NMEA/nmea_utils.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void init_nmea_gnvtg(gnvtg_t **p){
	if (*p == 0) *p = malloc(sizeof(gnvtg_t));
	memset(*p, 0, sizeof(gnvtg_t));
}
void deinit_nmea_gnvtg(gnvtg_t **p){
	if (*p != 0){
		free(*p);
		*p = 0;
	}
}

uint16_t decode_nmea_gnvtg(const char *data, gnvtg_t *out){
	uint16_t ptr = 0;
	uint8_t field_num = 0;
	char array[MAX_SENTENCE_LEN][MAX_WORD_LEN];

	ptr += decode_nmea_field(&data[ptr], array[0]);

	while(data[ptr] != '*'){
		memset(array[field_num], 0, MAX_WORD_LEN);
		ptr += decode_nmea_field(&data[ptr], array[field_num]);
		field_num ++;
	}

	out->cog_true	= parse_float(array[GNVTG_COG_TRUE]);
	out->cog_ref_t	= *array[GNVTG_COG_REF_T];
	out->cog_mag	= parse_float(array[GNVTG_COG_MAG]);
	out->cog_ref_m	= *array[GNVTG_COG_REF_M];
	out->sog_knot	= parse_float(array[GNVTG_SOG_KNOT]);
	out->sog_unit_n	= *array[GNVTG_SOG_UNIT_N];
	out->sog_kph	= parse_float(array[GNVTG_SOG_KPH]);
	out->sog_unit_k	= *array[GNVTG_SOG_UNIT_K];
	out->mode		= *array[GNVTG_MODE];

	while (data[ptr-2] != 0x0D && data[ptr-1] != 0x0A) ptr++;
	return ptr;
}

uint16_t print_nmea_gnvtg(char *str, gnvtg_t *out){
	uint16_t l = 0;
	l += sprintf(str, "NMEA GNVTG\r\n");
	l += sprintf(str+l, "cog_true: %ld\tcog_ref_t: %c\r\n", out->cog_true, out->cog_ref_t);
	l += sprintf(str+l, "cog_mag: %ld\tcog_ref_m: %c\r\n", out->cog_mag, out->cog_ref_m);
	l += sprintf(str+l, "sog_knot: %ld\tsog_unit_n: %c\tsog_kph: %ld\tsog_unit_k: %c\r\nmode: %c", out->sog_knot, out->sog_unit_n, out->sog_kph, out->sog_unit_k, out->mode);
	return l;
}
