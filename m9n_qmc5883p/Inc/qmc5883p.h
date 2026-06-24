/*
 * qmc5883p.h
 *
 *  Created on: Jan 23, 2026
 *      Author: Matthaios Giannoutsos
 */

/*
 * 0A: 	OSR2 7,6		OSR1 5,4 		ODR 3,2		MODE 1,0
 * 		00	1 Sample	00	8 Samples	00	10Hz	00	Suspend
 * 		01	2 Samples	01	4 Samples	01	50Hz	01	Normal
 * 		10	4 Samples	10	2 Samples	10	100Hz	10	Single
 * 		11	8 Samples	11	1 Sample	11	200Hz	11	Continuous
 *
 * 0B:	Soft Reset 7	Self Test 6		RNG 3,2			Set/Reset 1,0
 * 		1: Enable		1: Enable		00	30 Gauss	00 ON/ON
 *		0: Disabled		0: Disabled		01	12 Gauss	01 ON/OFF
 * 										10	8 Gauss		10 OFF
 * 										11	2 Gauss		11 OFF
 */

#ifndef M9N_QMC5883P_INC_QMC5883P_H_
#define M9N_QMC5883P_INC_QMC5883P_H_

#include "stm32f7xx_hal.h"
#include <stdint.h>

#define	TIMEOUT			150

#define	REG_DEV_ID		0x00
#define	X_LSB			0x01
#define	X_MSB			0x02
#define	Y_LSB			0x03
#define	Y_MSB			0x04
#define	Z_LSB			0x05
#define	Z_MSB			0x06
#define	REG_STATUS		0x09
#define	REG_CFG_A		0x0A
#define	REG_CFG_B		0x0B

//REG_CFG_A	0x0A
#define	MODE_SUSPEND	0x00
#define MODE_NORMAL		0x01
#define	MODE_SINGLE		0x02
#define	MODE_CONTINUOUS	0x03

#define	ODR_10HZ		0x00
#define	ODR_50HZ		0x04
#define	ODR_100HZ		0x08
#define	ODR_200HZ		0x0C

#define	OSR_1_8			0x00
#define	OSR_1_4			0x10
#define	OSR_1_2			0x20
#define	OSR_1_1			0x30

#define	OSR_2_1			0x00
#define	OSR_2_2			0x40
#define	OSR_2_4			0x80
#define	OSR_2_8			0xC0

//REG_CFG_B	0x0B
#define	SETRESET_ON		0x00	//default
#define SETRESET_OFF	0x03

#define	RNG_30G			0x00
#define	RNG_12G			0x04
#define	RNG_8G			0x08
#define	RNG_2G			0x0C

#define	SOFT_RESET		0x80
#define	SELF_TEST		0x40

void qmc5883p_cfg_a(I2C_HandleTypeDef *i2c, uint8_t cfg);

void qmc5883p_cfg_b(I2C_HandleTypeDef *i2c, uint8_t cfg);

void qmc5883p_reset(I2C_HandleTypeDef *i2c);

void qmc5883p_set_signs(I2C_HandleTypeDef *i2c);

void qmc5883p_read(I2C_HandleTypeDef *i2c, int16_t *x, int16_t *y, int16_t *z);

void qmc5883p_read_single(I2C_HandleTypeDef *i2c, int16_t *x, int16_t *y, int16_t *z);

uint8_t qmc5883p_ready(I2C_HandleTypeDef *i2c);

uint16_t qmc5883p_debug(I2C_HandleTypeDef *i2c, char *str);

uint8_t qmc5883p_wait(I2C_HandleTypeDef *i2c);

uint16_t norm_int(int16_t x, int16_t y);

int16_t atan2_deg_int(int16_t y, int16_t x);

#endif /* M9N_QMC5883P_INC_QMC5883P_H_ */
