/*
 * gngga.h
 *
 *  Created on: Jan 26, 2026
 *      Author: Matthaios Giannoutsos
 */

#ifndef M9N_QMC5883P_INC_NMEA_GNGGA_H_
#define M9N_QMC5883P_INC_NMEA_GNGGA_H_

#include <stdint.h>

#define GNGGA_TIME				0U
#define GNGGA_LAT				1U
#define GNGGA_LAT_NS			2U
#define GNGGA_LON				3U
#define GNGGA_LON_EW			4U
#define GNGGA_QUALITY			5U
#define GNGGA_NUM_SV			6U
#define GNGGA_HDOP				7U
#define GNGGA_ALT				8U
#define GNGGA_ALT_UNIT			9U
#define GNGGA_SEP				10U
#define GNGGA_SEP_UNIT			11U
#define GNGGA_DIFF_AGE			12U
#define GNGGA_DIFF_STA			13U

typedef struct {
	uint8_t		time_hour;
	uint8_t		time_min;
	uint8_t		time_sec;
	uint8_t		time_ms;
	uint8_t		lat_d;
	uint32_t	lat_m;
	char		lat_ns;
	uint8_t		lon_d;
	uint32_t	lon_m;
	char		lon_ew;
	uint8_t		quality;
	uint8_t		num_sv;
	uint32_t	hdop;
	uint32_t	alt;
	char		alt_unit;
	uint32_t	sep;
	char		sep_unit;
	uint32_t	diff_age;
	uint16_t	diff_sta;
} gngga_t;

void init_nmea_gngga(gngga_t **p);

void deinit_nmea_gngga(gngga_t **p);

uint16_t decode_nmea_gngga(const char *data, gngga_t *out);

uint16_t print_nmea_gngga(char *str, gngga_t *out);

#endif /* M9N_QMC5883P_INC_NMEA_GNGGA_H_ */
