/*
 * nav_pvt.c
 *
 *  Created on: Jan 22, 2026
 *      Author: Matthaios Giannoutsos
 */

#include "../../../m9n_qmc5883p/Inc/UBX/nav_pvt.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void init_nav_pvt(nav_pvt_t **p){
	if (*p == 0){
		*p = malloc(sizeof(nav_pvt_t));
		memset(*p, 0, sizeof(nav_pvt_t));
	}
}
void deinit_nav_pvt(nav_pvt_t **p){
	if (*p != 0){
		free(*p);
		*p = 0;
	}
}

uint8_t decode_nav_pvt(const uint8_t *pl, uint16_t len, nav_pvt_t *out){
    if (!pl || !out || len != 92) return 0;
    memcpy(out, pl, len);
    return 1;
}

static uint32_t uint8_t_bin(uint8_t value){
	uint32_t res = 0;
	for (uint8_t i=0; i<7; i++){
		res += value & (0x80 >> i) ? 1 : 0;
		res *= 10;
	}
	res += value & (0x01) ? 1 : 0;
	return res;
}

uint16_t print_nav_pvt(char *str, nav_pvt_t *p){
	uint16_t l = 0;
    l += sprintf(str+l, "iTOW_ms   : %lu\r\n", p->iTOW_ms);
    l += sprintf(str+l, "date      : %02u/%02u/%04u\r\n", p->day, p->month, p->year);
    l += sprintf(str+l, "time      : %02u:%02u:%02u\r\n", p->hour, p->min, p->sec);
    l += sprintf(str+l, "valid     : %08lu\r\n", uint8_t_bin(p->valid));
    l += sprintf(str+l, "tAcc      : %lu\r\n", p->tAcc);
    l += sprintf(str+l, "nano      : %li\r\n", p->nano);
    l += sprintf(str+l, "fixType   : %u\r\n", p->fixType);
    l += sprintf(str+l, "flags     : %08lu\r\n", uint8_t_bin(p->flags));
    l += sprintf(str+l, "flags2    : %08lu\r\n", uint8_t_bin(p->flags2));
    l += sprintf(str+l, "numSV     : %u\r\n", p->numSV);
    l += sprintf(str+l, "lat       : %li\r\n", p->lat_e7);
    l += sprintf(str+l, "lon       : %li\r\n", p->lon_e7);
    l += sprintf(str+l, "height_mm : %li\r\n", p->height_mm);
    l += sprintf(str+l, "hMSL (m)  : %li\r\n", p->hMSL_mm);
    l += sprintf(str+l, "hAcc (m)  : %lu\r\n", p->hAcc_mm);
    l += sprintf(str+l, "vAcc (m)  : %lu\r\n", p->vAcc_mm);
    l += sprintf(str+l, "velN_mms  : %li\r\n", p->velN_mms);
    l += sprintf(str+l, "velE_mms  : %li\r\n", p->velE_mms);
    l += sprintf(str+l, "velD_mms  : %li\r\n", p->velD_mms);
    l += sprintf(str+l, "speed_mms : %li\r\n", p->gSpeed_mms);
    l += sprintf(str+l, "head deg  : %li\r\n", p->headMot_e5);
    l += sprintf(str+l, "sAcc      : %lu\r\n", p->sAcc);
    l += sprintf(str+l, "headAcc   : %lu\r\n", p->headAcc);
    l += sprintf(str+l, "pDOP_centi: %u\r\n", p->pDOP_centi);
    l += sprintf(str+l, "headVeh   : %lu\r\n", p->headVeh);
    return l;
}


