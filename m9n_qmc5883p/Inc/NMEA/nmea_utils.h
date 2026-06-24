/*
 * nmea_utils.h
 *
 *  Created on: Jan 26, 2026
 *      Author: Matthaios Giannoutsos
 */

#ifndef M9N_QMC5883P_INC_NMEA_NMEA_UTILS_H_
#define M9N_QMC5883P_INC_NMEA_NMEA_UTILS_H_

#include <stdint.h>

#define MAX_SENTENCE_LEN		20
#define MAX_WORD_LEN			16

uint8_t validate_checksum(const char *data);

uint16_t decode_nmea_void(const char *data);

uint16_t decode_nmea_field(const char *data, char *value);

uint32_t parse_float(char *string);

#endif /* M9N_QMC5883P_INC_NMEA_NMEA_UTILS_H_ */
