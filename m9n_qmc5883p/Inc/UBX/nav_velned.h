/*
 * nav_velned.h
 *
 *  Created on: Jan 25, 2026
 *      Author: Matthaios Giannoutsos
 */

#ifndef M9N_QMC5883P_INC_UBX_NAV_VELNED_H_
#define M9N_QMC5883P_INC_UBX_NAV_VELNED_H_

#include <stdint.h>

#pragma pack(push, 1)
typedef struct __attribute__((packed)) {
							//offset
    uint32_t	iTOW_ms;	//0		GPS time of week [ms]
    int32_t		velN;		//4		North velocity component
    int32_t		velE;		//8		East velocity component
    int32_t		velD;		//12	Down velocity component
    uint32_t	speed;		//16	Speed (3-D)
    uint32_t	gSpeed;		//20	Ground speed (2-D)
    int32_t		heading;	//24	Heading of motion 2-D
    uint32_t	sAcc;		//28	Speed accuracy Estimate
    uint32_t	cAcc;		//32	Course / Heading accuracy estimate
    //total bytes 36

} nav_velned_t;
#pragma pack(pop)

void init_nav_velned(nav_velned_t **p);

void deinit_nav_velned(nav_velned_t **p);

uint8_t decode_nav_velned(const uint8_t *pl, uint16_t len, nav_velned_t *out);

uint16_t print_nav_velned(char *str, nav_velned_t *p);

#endif /* M9N_QMC5883P_INC_UBX_NAV_VELNED_H_ */
