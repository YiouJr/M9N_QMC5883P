/*
 * gnrmc.h
 *
 *  Created on: Jan 26, 2026
 *      Author: Matthaios Giannoutsos
 */

#ifndef M9N_QMC5883P_INC_NMEA_GNRMC_H_
#define M9N_QMC5883P_INC_NMEA_GNRMC_H_

#include "nmea_utils.h"
#include <stdint.h>

#define GNRMC_TIME				0U
#define GNRMC_STATUS			1U
#define GNRMC_LAT				2U
#define GNRMC_LAT_NS			3U
#define GNRMC_LON				4U
#define GNRMC_LON_EW			5U
#define GNRMC_SPEED				6U
#define GNRMC_COURSE			7U
#define GNRMC_DATE				8U
#define GNRMC_MAGVAR			9U
#define GNRMC_MAGVAR_EW			10U
#define GNRMC_MODE				11U
#define GNRMC_NAV_STATUS		12U

typedef struct {
	uint8_t		time_hour;
	uint8_t		time_min;
	uint8_t		time_sec;
	uint8_t		time_ms;
	char		status;			//A: valid V: not valid
	uint8_t		lat_d;
	uint32_t	lat_m;
	char		lat_ns;
	uint8_t		lon_d;
	uint32_t	lon_m;
	char		lon_ew;
	uint32_t	speed;
	uint32_t	course;
	uint8_t		date_day;
	uint8_t		date_month;
	uint8_t		date_year;
	char		mode;			//N: no fix E: dead reckon F:RTK float R:RTK fixed A: autonomous
	char		nav_status;
} gnrmc_t;

void init_nmea_gnrmc(gnrmc_t **p);

void deinit_nmea_gnrmc(gnrmc_t **p);

uint16_t decode_nmea_gnrmc(const char *data, gnrmc_t *out);

uint16_t print_nmea_gnrmc(char *str, gnrmc_t *out);

#endif /* M9N_QMC5883P_INC_NMEA_GNRMC_H_ */
