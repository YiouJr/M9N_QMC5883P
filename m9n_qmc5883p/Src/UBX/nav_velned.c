/*
 * nav_velned.c
 *
 *  Created on: Jan 25, 2026
 *      Author: Matthaios Giannoutsos
 */

#include "../../../m9n_qmc5883p/Inc/UBX/nav_velned.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void init_nav_velned(nav_velned_t **p){
	if (*p == 0){
		*p = malloc(sizeof(nav_velned_t));
		memset(*p, 0, sizeof(nav_velned_t));
	}
}
void deinit_nav_velned(nav_velned_t **p){
	if (*p != 0){
		free(*p);
		*p = 0;
	}
}

uint8_t decode_nav_velned(const uint8_t *pl, uint16_t len, nav_velned_t *out)
{
    if (!pl || !out || len != 36) return 0;
    memcpy(out, pl, len);
    return 1;
}

uint16_t print_nav_velned(char *str, nav_velned_t *p){
	uint16_t l = 0;
    l += sprintf(str+l, "iTOW_ms   : %lu\r\n", p->iTOW_ms);
    l += sprintf(str+l, "velN      : %li\r\n", p->velN);
    l += sprintf(str+l, "velE      : %li\r\n", p->velE);
    l += sprintf(str+l, "velD      : %li\r\n", p->velD);
    l += sprintf(str+l, "speed     : %lu\r\n", p->speed);
    l += sprintf(str+l, "gSpeed    : %lu\r\n", p->gSpeed);
    l += sprintf(str+l, "heading   : %li\r\n", p->heading);
    l += sprintf(str+l, "sAcc      : %lu\r\n", p->sAcc);
    l += sprintf(str+l, "cAcc      : %lu\r\n", p->cAcc);
    return l;
}
