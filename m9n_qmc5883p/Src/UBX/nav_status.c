/*
 * nav_status.c
 *
 *  Created on: Jan 25, 2026
 *      Author: Matthaios Giannoutsos
 */

#include "../../../m9n_qmc5883p/Inc/UBX/nav_status.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void init_nav_status(nav_status_t **p){
	if (*p == 0){
		*p = malloc(sizeof(nav_status_t));
		memset(*p, 0, sizeof(nav_status_t));
	}
}
void deinit_nav_status(nav_status_t **p){
	if (*p != 0){
		free(*p);
		*p = 0;
	}
}

uint8_t decode_nav_status(const uint8_t *pl, uint16_t len, nav_status_t *out)
{
    if (!pl || !out || len != 16) return 0;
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

uint16_t print_nav_status(char *str, nav_status_t *p){
	uint16_t l = 0;
    l += sprintf(str+l, "iTOW_ms   : %lu\r\n", p->iTOW_ms);
    l += sprintf(str+l, "gpsFix    : %02u\r\n", p->gpsFix);
    l += sprintf(str+l, "flags     : %08lu\r\n", uint8_t_bin(p->flags));
    l += sprintf(str+l, "fixStat   : %08lu\r\n", uint8_t_bin(p->fixStat));
    l += sprintf(str+l, "flags2    : %08lu\r\n", uint8_t_bin(p->flags2));
    l += sprintf(str+l, "ttff      : %lu\r\n", p->ttff);
    l += sprintf(str+l, "msss      : %lu\r\n", p->msss);
    return l;
}
