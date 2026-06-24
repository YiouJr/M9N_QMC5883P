/*
 * nav_status.h
 *
 *  Created on: Jan 25, 2026
 *      Author: Matthaios Giannoutsos
 */

#ifndef M9N_QMC5883P_INC_UBX_NAV_STATUS_H_
#define M9N_QMC5883P_INC_UBX_NAV_STATUS_H_

#include <stdint.h>

#pragma pack(push, 1)
typedef struct __attribute__((packed)) {
							//offset
    uint32_t	iTOW_ms;	//0		GPS time of week [ms]
    uint8_t	 	gpsFix;		//4
    								/*	• 0x00 = no fix
										• 0x01 = dead reckoning only
										• 0x02 = 2D-fix
										• 0x03 = 3D-fix
										• 0x04 = GPS + dead reckoning combined
										• 0x05 = Time only fix
										• 0x06..0xff = reserved */
    uint8_t		flags;		//5
    								/*	Navigation Status Flags
										bit 0 U:1 gpsFixOk - - 1 = position and velocity valid and within DOP and ACC
										Masks.
										bit 1 U:1 diffSoln - - 1 = differential corrections were applied
										bit 2 U:1 wknSet - - 1 = Week Number valid (see section Time validity in the
										integration manual for details)
										bit 3 U:1 towSet - - 1 = Time of Week valid (see section Time validity in the
										integration manual for details) */
    uint8_t		fixStat;	//6
    								/*	Fix Status Information
										bit 0 U:1 diffCorr - - 1 = differential corrections available
										bit 1 U:1 carrSolnValid - - 1 = valid carrSoln
										bits 7…6 U:2 mapMatching - - map matching status:
										• 00: none
										• 01: valid but not used, i.e. map matching data was
										received, but was too old
										• 10: valid and used, map matching data was
										applied
										• 11: valid and used, map matching data was
										applied. In case of sensor unavailability map
										matching data enables dead reckoning. This
										requires map matched latitude/longitude or
										heading data. */
    uint8_t		flags2;		//7
    								/*	further information about navigation output
										bits 1...0 U:2 psmState - - power save mode state (not supported for protocol
										versions less than 13.01)
										• 0 = ACQUISITION [or when psm disabled]
										• 1 = TRACKING
										• 2 = POWER OPTIMIZED TRACKING
										• 3 = INACTIVE
										bits 4...3 U:2 spoofDetState - - Spoofing detection state (not supported for protocol
										versions less than 18.00)
										• 0: Unknown or deactivated
										• 1: No spoofing indicated
										• 2: Spoofing indicated
										• 3: Multiple spoofing indications
										Note that the spoofing state value only reflects the
										detector state for the current navigation epoch. As
										spoofing can be detected most easily at the transition
										from real signal to spoofing signal, this is also where
										the detector is triggered the most. I.e. a value of 1 - No
										spoofing indicated does not mean that the receiver is
										not spoofed, it simply states that the detector was not
										triggered in this epoch.
										bits 7...6 U:2 carrSoln - - Carrier phase range solution status:
										• 0 = no carrier phase range solution
										• 1 = carrier phase range solution with floating
										ambiguities
										• 2 = carrier phase range solution with fixed
										ambiguities */
    uint32_t	ttff;		//8			Time to first fix (millisecond time tag)
    uint32_t	msss;		//12		Milliseconds since Startup / Reset
    //total bytes 16

} nav_status_t;
#pragma pack(pop)

void init_nav_status(nav_status_t **p);

void deinit_nav_status(nav_status_t **p);

uint8_t decode_nav_status(const uint8_t *pl, uint16_t len, nav_status_t *out);

uint16_t print_nav_status(char *str, nav_status_t *p);

#endif /* M9N_QMC5883P_INC_UBX_NAV_STATUS_H_ */
