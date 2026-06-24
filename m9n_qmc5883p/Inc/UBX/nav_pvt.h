/*
 * nav_pvt.h
 *
 *  Created on: Jan 22, 2026
 *      Author: Matthaios Giannoutsos
 */

#ifndef M9N_QMC5883P_INC_UBX_NAV_PVT_H_
#define M9N_QMC5883P_INC_UBX_NAV_PVT_H_

#include <stdint.h>

#pragma pack(push, 1)
typedef struct __attribute__((packed)) {
						//offset
    uint32_t iTOW_ms;	//0		GPS time of week [ms]
    uint16_t year;  	//4		[y]
    uint8_t  month;  	//6		[1..12]
    uint8_t  day;    	//7		[1..31]
    uint8_t  hour;      //8		[0..23]
    uint8_t  min;       //9		[0..59]
    uint8_t  sec;       //10	[0..60] incl leap sec
    uint8_t  valid;     //11	validity flags
    							/*	bit 0 U:1 validDate - - 1 = valid UTC Date (see section Time validity in the
									integration manual for details)
									bit 1 U:1 validTime - - 1 = valid UTC time of day (see section Time validity in
									the integration manual for details)
									bit 2 U:1 fullyResolved - - 1 = UTC time of day has been fully resolved (no
									seconds uncertainty). Cannot be used to check if time
									is completely solved.
									bit 3 U:1 validMag - - 1 = valid magnetic declination */

    uint32_t tAcc;		//12	Time accuracy estimate (UTC)
    int32_t nano;		//16	Fraction of second, range -1e9 .. 1e9 (UTC)

    // Fix
    uint8_t  fixType;	//20	0=no, 1=DR, 2=2D, 3=3D, 4=GNSS+DR, 5=time-only
    uint8_t  flags;		//21
    							/*	bit 0 U:1 gnssFixOK - - 1 = valid fix (i.e within DOP & accuracy masks)
									bit 1 U:1 diffSoln - - 1 = differential corrections were applied
									bits 4...2 U:3 psmState - - Power save mode state (see Power management
									section in the integration manual for details.
									• 0 = PSM is not active
									• 1 = Enabled (an intermediate state before Acquisition state
									• 2 = Acquisition
									• 3 = Tracking
									• 4 = Power Optimized Tracking
									• 5 = Inactive */
    uint8_t  flags2;	//22
    							/*	bit 5 U:1 confirmedAvai - - 1 = information about UTC Date and Time of Day
									validity confirmation is available (see section Time
									validity in the integration manual for details)
									This flag is only supported in Protocol Versions 19.00,
									19.10, 20.10, 20.20, 20.30, 22.00, 23.00, 23.01, 27 and
									28.
									bit 6 U:1 confirmedDate - - 1 = UTC Date validity could be confirmed (see section
									Time validity in the integration manual for details)
									bit 7 U:1 confirmedTime - - 1 = UTC Time of Day could be confirmed (see section
									Time validity in the integration manual for details) */
    uint8_t  numSV;		//23	satellites used

    // Position
    int32_t  lon_e7;	//24	[1e-7 deg]
    int32_t  lat_e7;	//28	[1e-7 deg]
    int32_t  height_mm;	//32	height above ellipsoid [mm]
    int32_t  hMSL_mm;	//36	height above mean sea level [mm]

    // Accuracy
    uint32_t hAcc_mm;	//40	horizontal accuracy estimate [mm]
    uint32_t vAcc_mm;	//44	vertical accuracy estimate [mm]

    // Velocity
    int32_t  velN_mms;	//48	NED north velocity [mm/s]
    int32_t  velE_mms;	//52	NED east velocity [mm/s]
    int32_t  velD_mms;	//56	NED down velocity [mm/s]
    int32_t  gSpeed_mms;//60	ground speed [mm/s]
    int32_t  headMot_e5;//64	heading of motion [1e-5 deg]

    uint32_t sAcc;		//68
    uint32_t headAcc;	//72

    // DOP (optional nice-to-have)
    uint16_t pDOP_centi;//76	position DOP [0.01]
    uint32_t flags3;	//78
    							/*	bit 0 U:1 invalidLlh - - 1 = Invalid lon, lat, height and hMSL (applicable to heading products only)
									bits 4..1 U:4 lastCorrection Age
									- - Age of the most recently received differential correction:
									• 0 = Not available
									• 1 = Age between 0 and 1 second
									• 2 = Age between 1 (inclusive) and 2 seconds
									• 3 = Age between 2 (inclusive) and 5 seconds
									• 4 = Age between 5 (inclusive) and 10 seconds
									• 5 = Age between 10 (inclusive) and 15 seconds
									• 6 = Age between 15 (inclusive) and 20 seconds
									• 7 = Age between 20 (inclusive) and 30 seconds
									• 8 = Age between 30 (inclusive) and 45 seconds
									• 9 = Age between 45 (inclusive) and 60 seconds
									• 10 = Age between 60 (inclusive) and 90 seconds
									• 11 = Age between 90 (inclusive) and 120 seconds
									• >=12 = Age greater or equal than 120 seconds
									bit 13 U:1 authTime - - Flag that indicates if the output time has been
									validated against an external trusted time source
									• 0 = Time is not authenticated
									• 1 = Time is authenticated
									bit 14 U:1 nmaFixStatus - - Indicates that the PVT fix has been verified with the
									NMA data
									• 0 = Not Verified
									• 1 = Verified */
    uint16_t rsv02;

    uint32_t headVeh;	//84
									/*	Heading of vehicle (2-D), this is only valid when
									headVehValid is set, otherwise the output is set to the
									heading of motion */
    int16_t magDeg;		//88		Magnetic declination. Only supported in ADR 4.10 and later.
    uint16_t magAcc;	//90		Magnetic declination accuracy. Only supported in ADR 4.10 and later.
    //total bytes 92

} nav_pvt_t;
#pragma pack(pop)

void init_nav_pvt(nav_pvt_t **p);

void deinit_nav_pvt(nav_pvt_t **p);

uint8_t decode_nav_pvt(const uint8_t *pl, uint16_t len, nav_pvt_t *out);

uint16_t print_nav_pvt(char *str, nav_pvt_t *p);

#endif /* M9N_QMC5883P_INC_UBX_NAV_PVT_H_ */
