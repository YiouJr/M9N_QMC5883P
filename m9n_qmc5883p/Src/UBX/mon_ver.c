/*
 * mon_ver.c
 *
 *  Created on: Jan 23, 2026
 *      Author: Matthaios Giannoutsos
 */

#include "../../../m9n_qmc5883p/Inc/UBX/mon_ver.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void init_mon_ver(mon_ver_t **p){
	if (*p == 0){
		*p = malloc(sizeof(mon_ver_t));
		memset(*p, 0, sizeof(mon_ver_t));
	}
}
void deinit_mon_ver(mon_ver_t **p){
	if (*p != 0){
		free(*p);
		*p = 0;
	}
}

uint8_t decode_mon_ver(const uint8_t *pl, uint16_t len, mon_ver_t *out)
{
    if (!pl || !out || len < 40) return 0;

    // SW version
    memcpy(out->swVersion, &pl[0], MON_VER_STRLEN);
    out->swVersion[MON_VER_STRLEN] = '\0';

    // HW version
    memcpy(out->hwVersion, &pl[30], MON_VER_STRLEN);
    out->hwVersion[MON_VER_STRLEN] = '\0';

    // Extensions
    out->ext_count = 0;

    uint16_t offset = 40;
    while ((offset + MON_VER_STRLEN) <= len &&
           out->ext_count < MON_VER_MAX_EXT)
    {
        memcpy(out->ext[out->ext_count], &pl[offset], MON_VER_STRLEN);
        out->ext[out->ext_count][MON_VER_STRLEN] = '\0';

        out->ext_count++;
        offset += MON_VER_STRLEN;
    }

    return 1;
}

uint16_t print_mon_ver(char *str, mon_ver_t *p){
	uint16_t l = 0;
	l += sprintf(str+l, "  SW  : %s\r\n", p->swVersion);
	l += sprintf(str+l, "  HW  : %s\r\n", p->hwVersion);

    for (uint8_t i = 0; i < p->ext_count; i++) {
    	l += sprintf(str+l, "  EXT[%u]: %s\r\n", i, p->ext[i]);
    }
    return l;
}
