/*
 * gps_lib.c
 *
 *  Created on: Jan 21, 2026
 *      Author: Matthaios Giannoutsos
 */

#include "../../m9n_qmc5883p/Inc/gps_lib.h"

#include <stdio.h>

#include "../../m9n_qmc5883p/Inc/nmea.h"
#include "../../m9n_qmc5883p/Inc/ubx.h"

void GPS_Update(uint8_t *data, uint16_t data_len)
{
	uint16_t pos = 0;
	do {
		uint16_t decode_ok = 0;
		if (data[pos] == '$'){
			decode_ok = decode_nmea((char *)&data[pos]);
		}
		else if(data[pos] == 0xB5 && data[pos+1] == 0x62){
			decode_ok = decode_UBX(&data[pos]);
		}
		else{
			pos++; continue;
		}

		if (decode_ok == 0) pos++;
		else pos += decode_ok;
	}while(pos < data_len);

}

uint16_t print_gps_data(char *str){
	uint16_t len = 0;
	len += print_nmea(str+len);
	len += print_ubx(str+len);
	return len;
}

uint16_t debug_gps_data(uint8_t *dump, char *str, uint16_t len){
	uint16_t p = 0;
	uint16_t l = 0;
	uint16_t s_p = 0;
	do{
		if (dump[p] == '$'){
			s_p = p;
			debug_nmea((char *)dump, str, &p, &l);
			l += sprintf(&str[l], "%u\r\n", p-s_p);
		}
		else if(dump[p] == 0xB5 && dump[p+1] == 0x62){
			s_p = p;
			debug_ubx(dump, str, &p, &l);
			l += sprintf(&str[l], "\r\n%u\r\n", p-s_p);
		}
		else{
			if (dump[p] != 0) l += sprintf(&str[l], "%02X ", dump[p]);
			p++;
		}
	}while (p < len);
	return l;
}
