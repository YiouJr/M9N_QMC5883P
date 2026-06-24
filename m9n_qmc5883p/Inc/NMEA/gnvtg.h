/*
 * gnvtg.h
 *
 *  Created on: Jan 26, 2026
 *      Author: Matthaios Giannoutsos
 */

#ifndef M9N_QMC5883P_INC_NMEA_GNVTG_H_
#define M9N_QMC5883P_INC_NMEA_GNVTG_H_

#include <stdint.h>

#define GNVTG_COG_TRUE			0U
#define GNVTG_COG_REF_T			1U
#define GNVTG_COG_MAG			2U
#define GNVTG_COG_REF_M			3U
#define GNVTG_SOG_KNOT			4U
#define GNVTG_SOG_UNIT_N		5U
#define GNVTG_SOG_KPH			6U
#define GNVTG_SOG_UNIT_K		7U
#define GNVTG_MODE				8U

typedef struct {
	uint32_t	cog_true;
	char		cog_ref_t;
	uint32_t	cog_mag;
	char		cog_ref_m;
	uint32_t	sog_knot;
	char		sog_unit_n;
	uint32_t	sog_kph;
	char		sog_unit_k;
	char		mode;
} gnvtg_t;

void init_nmea_gnvtg(gnvtg_t **p);

void deinit_nmea_gnvtg(gnvtg_t **p);

uint16_t decode_nmea_gnvtg(const char *data, gnvtg_t *out);

uint16_t print_nmea_gnvtg(char *str, gnvtg_t *out);

#endif /* M9N_QMC5883P_INC_NMEA_GNVTG_H_ */
