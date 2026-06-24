/*
 * ubx.c
 *
 *  Created on: Jan 22, 2026
 *      Author: Matthaios Giannoutsos
 */

#include "../../m9n_qmc5883p/Inc/ubx.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

UBX_typedef ubx;

uint16_t decode_UBX(uint8_t *data){
	uint8_t decode_ok = 0;

	uint8_t class = data[2];
	uint8_t id = data[3];
	uint16_t len = data[4];
	len |= (uint16_t) data[5] << 8;

	if (calculate_ck(data+2, len) != (uint16_t)((data[len+6] << 8) | data[len+7])) return 0;

	if (class == 0x01){		//NAV
		if (id == 0x03){	//STATUS
			init_nav_status(&ubx.nav_status);
			decode_ok = decode_nav_status(data+6, len, ubx.nav_status);
		}
		else if (id == 0x07){	//PVT
			init_nav_pvt(&ubx.nav_pvt);
			decode_ok = decode_nav_pvt(data+6, len, ubx.nav_pvt);
		}
		else if (id == 0x12){	//VELNED
			init_nav_velned(&ubx.nav_velned);
			decode_ok = decode_nav_velned(data+6, len, ubx.nav_velned);
		}
		else if (id == 0x35){	//SAT
			init_nav_sat(&ubx.nav_sat);
			decode_ok = decode_nav_sat(data+6, len, ubx.nav_sat);
		}
	}
	else if(class == 0x0A)	//MON
	{
		if (id == 0x04){	//VER
			init_mon_ver(&ubx.mon_ver);
			decode_ok = decode_mon_ver(data+6, len, ubx.mon_ver);
		}
	}

	//header 6 bytes + 2 bytes CRC
	if (decode_ok) return len+8;
	return 0;
}

uint16_t calculate_ck(uint8_t *data, uint16_t len){
	uint8_t ck_a = 0;
	uint8_t ck_b = 0;
	for (uint16_t i=0; i<len+4; i++){ //4 header fields
		ck_a += data[i];
		ck_b += ck_a;
	}
	return (uint16_t)(ck_a << 8) | ck_b;
}

uint16_t print_ubx(char *str){
	uint16_t len = 0;
	if (ubx.mon_ver){
		len += sprintf(str+len, "MON-VER\r\n");
		len += print_mon_ver(str, ubx.mon_ver);
		len += sprintf(str+len, "\r\n\r\n");
	}
	if (ubx.nav_pvt){
		len += sprintf(str+len, "NAV-PVT\r\n");
		len += print_nav_pvt(str+len, ubx.nav_pvt);
		len += sprintf(str+len, "\r\n\r\n");
	}
	if (ubx.nav_sat){
		len += sprintf(str+len, "NAV-SAT\r\n");
		len += print_nav_sat (str+len, ubx.nav_sat);
		len += sprintf(str+len, "\r\n\r\n");
	}
	if (ubx.nav_status){
		len += sprintf(str+len, "NAV-STATUS\r\n");
		len += print_nav_status(str+len, ubx.nav_status);
		len += sprintf(str+len, "\r\n\r\n");
	}
	if (ubx.nav_velned){
		len += sprintf(str+len, "NAV-VELNED\r\n");
		len += print_nav_velned (str+len, ubx.nav_velned);
		len += sprintf(str+len, "\r\n\r\n");
	}
	return len;
}

void debug_ubx(uint8_t *dump, char *str, uint16_t *p, uint16_t *l){
	uint16_t cnt = 0;
	uint16_t pl_l = 0;
	do{
		if (cnt == 4) pl_l = dump[*p];
		else if (cnt == 5) pl_l |= dump[*p] << 8;
		*l += sprintf(&str[*l], "%02X ", dump[*p]);
		(*p)++; cnt++;
	}while(cnt < pl_l + 8);
}
