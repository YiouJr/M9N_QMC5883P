/*
 * nav_sat.h
 *
 *  Created on: Jan 26, 2026
 *      Author: Matthaios Giannoutsos
 */

#ifndef M9N_QMC5883P_INC_UBX_NAV_SAT_H_
#define M9N_QMC5883P_INC_UBX_NAV_SAT_H_

#include <stdint.h>

#define	NAV_SAT_MAX_SVS		64

#pragma pack(push, 1)
typedef struct __attribute__((packed)) {
						//offset
    uint32_t iTOW_ms;	//0		GPS time of week [ms]
    uint8_t	 version;
    uint8_t	 numSvs;
    uint16_t rsv;

    uint8_t	 gnssId[NAV_SAT_MAX_SVS];	// GNSS identifier
    uint8_t	 svId[NAV_SAT_MAX_SVS];		// Satellite identifier
    uint8_t	 cno[NAV_SAT_MAX_SVS];		// Carrier to noise ratio (signal strength)
    int8_t	 elev[NAV_SAT_MAX_SVS];		// Elevation (range: +/-90), unknown if out of range
    int16_t	 azim[NAV_SAT_MAX_SVS];		// Azimuth (range 0-360), unknown if elevation is out of range
    int16_t	 prRes[NAV_SAT_MAX_SVS];	// Pseudorange residual
    uint32_t flags[NAV_SAT_MAX_SVS];	/*	bits 2…0 U:3 qualityInd - - Signal quality indicator:
											• 0 = no signal
											• 1 = searching signal
											• 2 = signal acquired
											• 3 = signal detected but unusable
											• 4 = code locked and time synchronized
											• 5, 6, 7 = code and carrier locked and time synchronized
											bit 3 U:1 svUsed - - 1 = Signal in the subset specified in Signal Identifiers
											is currently being used for navigation
											bits 5…4 U:2 health - - Signal health flag:
											• 0 = unknown
											• 1 = healthy
											• 2 = unhealthy
											bit 6 U:1 diffCorr - - 1 = differential correction data is available for this SV
											bit 7 U:1 smoothed - - 1 = carrier smoothed pseudorange used
											bits 10…8 U:3 orbitSource - - Orbit source:
											• 0 = no orbit information is available for this SV
											• 1 = ephemeris is used
											• 2 = almanac is used
											• 3 = AssistNow Offline orbit is used
											• 4 = AssistNow Autonomous orbit is used
											• 5, 6, 7 = other orbit information is used
											bit 11 U:1 ephAvail - - 1 = ephemeris is available for this SV
											bit 12 U:1 almAvail - - 1 = almanac is available for this SV
											bit 13 U:1 anoAvail - - 1 = AssistNow Offline data is available for this SV
											bit 14 U:1 aopAvail - - 1 = AssistNow Autonomous data is available for this	SV
											bit 16 U:1 sbasCorrUsed - - 1 = SBAS corrections have been used for a signal in the
											subset specified in Signal Identifiers
											bit 17 U:1 rtcmCorrUsed - - 1 = RTCM corrections have been used for a signal in
											the subset specified in Signal Identifiers
											bit 18 U:1 slasCorrUsed - - 1 = QZSS SLAS corrections have been used for a signal
											in the subset specified in Signal Identifiers
											bit 19 U:1 spartnCorrUsed - - 1 = SPARTN corrections have been used for a signal in
											the subset specified in Signal Identifiers
											bit 20 U:1 prCorrUsed - - 1 = Pseudorange corrections have been used for a
											signal in the subset specified in Signal Identifiers
											bit 21 U:1 crCorrUsed - - 1 = Carrier range corrections have been used for a
											signal in the subset specified in Signal Identifiers
											bit 22 U:1 doCorrUsed - - 1 = Range rate (Doppler) corrections have been used
											for a signal in the subset specified in Signal Identifiers
											bit 23 U:1 clasCorrUsed - - 1 = CLAS corrections have been used for a signal in the
											subset specified in Signal Identifiers */

    //total bytes 16+numSvs*12

} nav_sat_t;
#pragma pack(pop)

void init_nav_sat(nav_sat_t **p);

void deinit_nav_sat(nav_sat_t **p);

uint8_t decode_nav_sat(const uint8_t *pl, uint16_t len, nav_sat_t *out);

uint16_t print_nav_sat(char *str, nav_sat_t *p);

#endif /* M9N_QMC5883P_INC_UBX_NAV_SAT_H_ */
