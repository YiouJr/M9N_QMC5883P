/*
 * nmea_utils.c
 *
 *  Created on: Jan 26, 2026
 *      Author: Matthaios Giannoutsos
 */

#include "../../Inc/NMEA/nmea_utils.h"
#include <string.h>

static uint8_t hex2nibble(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return 0xFF; // invalid
}

uint8_t validate_checksum(const char *data){
	uint16_t ptr = 1;
	uint8_t cs = 0xFF;
	uint8_t cs_calc = 0;
	if (data[0] != '$') return 0;
	while (data[ptr] != '*'){
		cs_calc ^= data[ptr];
		ptr++;
		if (ptr > MAX_SENTENCE_LEN*MAX_WORD_LEN) return 0;
	}
	uint8_t hi = hex2nibble(data[ptr+1]);
	uint8_t lo = hex2nibble(data[ptr+2]);
	if (hi == 0xFF || lo == 0xFF) return 0;

	cs = (hi << 4) | lo;
	return cs == cs_calc;
}

uint16_t decode_nmea_void(const char *data){
	uint16_t ptr = 1;
	while (data[ptr-2] != 0x0D && data[ptr-1] != 0x0A) ptr++;
	return ptr;
}

uint16_t decode_nmea_field(const char *data, char *value){
	uint16_t word_len = 0;
	while (data[word_len] != ',' && data[word_len] != '*') word_len++;
	memcpy(value, data, word_len);
	if (data[word_len] == '*') return word_len;
	else return word_len + 1;
}

uint32_t parse_float(char *string){
	uint32_t value = 0;
	for (uint8_t i=0; i<strlen(string); i++){
		if (string[i] == '.') continue;
		value *= 10;
		value += string[i]-'0';
	}
	return value;
}
