/*
 * mon_ver.h
 *
 *  Created on: Jan 23, 2026
 *      Author: Matthaios Giannoutsos
 */

#ifndef M9N_QMC5883P_INC_UBX_MON_VER_H_
#define M9N_QMC5883P_INC_UBX_MON_VER_H_

#include <stdint.h>

#define MON_VER_STRLEN     30
#define MON_VER_MAX_EXT    10   // safe upper bound

typedef struct {
    char swVersion[MON_VER_STRLEN + 1];
    char hwVersion[MON_VER_STRLEN + 1];

    uint8_t ext_count;
    char ext[MON_VER_MAX_EXT][MON_VER_STRLEN + 1];
} mon_ver_t;

void init_mon_ver(mon_ver_t **p);

void deinit_mon_ver(mon_ver_t **p);

uint8_t decode_mon_ver(const uint8_t *pl, uint16_t len, mon_ver_t *out);

uint16_t print_mon_ver(char *str, mon_ver_t *p);

#endif /* M9N_QMC5883P_INC_UBX_MON_VER_H_ */
