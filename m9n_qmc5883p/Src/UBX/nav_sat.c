/*
 * nav_sat.c
 *
 *  Created on: Jan 26, 2026
 *      Author: Matthaios Giannoutsos
 */

#include "../../../m9n_qmc5883p/Inc/UBX/nav_sat.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void init_nav_sat(nav_sat_t **p){
	if (*p == 0){
		*p = malloc(sizeof(nav_sat_t));
		memset(*p, 0, sizeof(nav_sat_t));
	}
}
void deinit_nav_sat(nav_sat_t **p){
	if (*p != 0){
		free(*p);
		*p = 0;
	}
}

static inline uint16_t le_u16(const uint8_t *p){
    return (uint16_t)p[0]
         | (uint16_t)p[1] << 8;
}

static inline uint32_t le_u32(const uint8_t *p){
    return (uint32_t)p[0]
         | (uint32_t)p[1] << 8
         | (uint32_t)p[2] << 16
         | (uint32_t)p[3] << 24;
}

static inline int16_t le_i16(const uint8_t *p){
    return (int16_t)le_u16(p);
}

static inline int32_t le_i32(const uint8_t *p){
    return (int32_t)le_u32(p);
}

uint8_t decode_nav_sat(const uint8_t *pl, uint16_t len, nav_sat_t *out)
{
    if (!pl || !out /*|| len != 92*/) return 0;
    out->iTOW_ms	= le_u32(pl);
    out->version	= pl[4];
    out->numSvs		= pl[5];
    out->rsv		= le_u16(pl+6);

    for (uint8_t i=0; i<out->numSvs; i++){
    	out->gnssId[i]	= pl[8 + i*12];
    	out->svId[i]	= pl[9 + i*12];
    	out->cno[i]		= pl[10 + i*12];
    	out->elev[i]	= (int8_t) pl[11 + i*12];
    	out->azim[i]	= le_i16(pl + 12 + i*12);
    	out->prRes[i]	= le_i16(pl + 14 + i*12);
    	out->flags[i]	= le_i32(pl + 16 + i*12);
    }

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

uint16_t print_nav_sat(char *str, nav_sat_t *p){
	uint16_t l = 0;
    l += sprintf(str+l, "iTOW_ms   : %lu\r\n", p->iTOW_ms);
    l += sprintf(str+l, "version   : %u\r\n", p->version);
    l += sprintf(str+l, "numSvs    : %u\r\n", p->numSvs);
    l += sprintf(str+l, "rsv       : %lu%lu\r\n", uint8_t_bin((uint8_t)(p->rsv) >> 8), uint8_t_bin((uint8_t)(p->rsv)));
    for (uint8_t j=0; j<=((p->numSvs)-1)/8; j++){
    	l += sprintf(str+l, "gnssId    : ");
		for (uint8_t i=j*8; i<(j*8+8) && i<p->numSvs; i++) l += sprintf(str+l, "%u\t", p->gnssId[i]);
		l += sprintf(str+l, "\r\n");
		l += sprintf(str+l, "svId      : ");
		for (uint8_t i=j*8; i<(j*8+8) && i<p->numSvs; i++) l += sprintf(str+l, "%u\t", p->svId[i]);
		l += sprintf(str+l, "\r\n");
		l += sprintf(str+l, "cno       : ");
		for (uint8_t i=j*8; i<(j*8+8) && i<p->numSvs; i++) l += sprintf(str+l, "%u\t", p->cno[i]);
		l += sprintf(str+l, "\r\n");
		l += sprintf(str+l, "elev      : ");
		for (uint8_t i=j*8; i<(j*8+8) && i<p->numSvs; i++) l += sprintf(str+l, "%d\t", p->elev[i]);
		l += sprintf(str+l, "\r\n");
		l += sprintf(str+l, "azim      : ");
		for (uint8_t i=j*8; i<(j*8+8) && i<p->numSvs; i++) l += sprintf(str+l, "%d\t", p->azim[i]);
		l += sprintf(str+l, "\r\n");
		l += sprintf(str+l, "prRes     : ");
		for (uint8_t i=j*8; i<(j*8+8) && i<p->numSvs; i++) l += sprintf(str+l, "%d\t", p->prRes[i]);
		l += sprintf(str+l, "\r\n");
		l += sprintf(str+l, "flags     :\r\n");
		for (uint8_t i=j*8; i<(j*8+8) && i<p->numSvs; i++) l += sprintf(str+l, "%08lu%08lu%08lu\r\n", uint8_t_bin((uint8_t)p->flags[i]>>16), uint8_t_bin((uint8_t)p->flags[i]>>8), uint8_t_bin((uint8_t)p->flags[i]));
    }
	l += sprintf(str+l, "\r\n");
    return l;
}
