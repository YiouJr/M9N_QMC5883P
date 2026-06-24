/*
 * qmc5883p.c
 *
 *  Created on: Jan 23, 2026
 *      Author: Matthaios Giannoutsos
 */

#include "../../m9n_qmc5883p/Inc/qmc5883p.h"
#include <stdio.h>

static const uint16_t i2c_address = 0x2C << 1;	//default address
static uint8_t cfg_a = 0;
static uint8_t cfg_b = 0;
int16_t x_offset = 670;
int16_t y_offset = -5000;
int16_t z_offset = -900;

void qmc5883p_cfg_a(I2C_HandleTypeDef *i2c, uint8_t cfg){
	HAL_I2C_Mem_Write(i2c, i2c_address, REG_CFG_A, I2C_MEMADD_SIZE_8BIT, &cfg, 1, 50);
	HAL_Delay(10);
	cfg_a = cfg;
}

void qmc5883p_cfg_b(I2C_HandleTypeDef *i2c, uint8_t cfg){
	HAL_I2C_Mem_Write(i2c, i2c_address, REG_CFG_B, I2C_MEMADD_SIZE_8BIT, &cfg, 1, 50);
	HAL_Delay(10);
	cfg_b = cfg;
}

void qmc5883p_reset(I2C_HandleTypeDef *i2c){
	qmc5883p_cfg_b(i2c, SOFT_RESET);
	qmc5883p_set_signs(i2c);
	if (cfg_b) HAL_I2C_Mem_Write(i2c, i2c_address, REG_CFG_B, I2C_MEMADD_SIZE_8BIT, &cfg_b, 1, 50);
	HAL_Delay(10);
	if (cfg_a) HAL_I2C_Mem_Write(i2c, i2c_address, REG_CFG_A, I2C_MEMADD_SIZE_8BIT, &cfg_a, 1, 50);
	HAL_Delay(10);
}

void qmc5883p_set_signs(I2C_HandleTypeDef *i2c){
	uint8_t data = 0x06;
	HAL_I2C_Mem_Write(i2c, i2c_address, 0x29, I2C_MEMADD_SIZE_8BIT, &data, 1, 50);
	HAL_Delay(10);
}

void qmc5883p_read(I2C_HandleTypeDef *i2c, int16_t *x, int16_t *y, int16_t *z){
	uint8_t array[6];
	HAL_I2C_Mem_Read(i2c, i2c_address, 0x01, I2C_MEMADD_SIZE_8BIT, array, 6, HAL_MAX_DELAY);
	*x = array[0];
	*x |= array[1]<<8;
	*x += x_offset;
	*y = array[2];
	*y |= array[3]<<8;
	*y += y_offset;
	*z = array[4];
	*z |= array[5]<<8;
	*z += z_offset;
}

void qmc5883p_read_single(I2C_HandleTypeDef *i2c, int16_t *x, int16_t *y, int16_t *z){
	if (cfg_b) qmc5883p_cfg_b(i2c, cfg_b);
	else qmc5883p_cfg_b(i2c, RNG_2G);
	if (cfg_a) qmc5883p_cfg_a(i2c, (cfg_a & 0xFC) | MODE_SINGLE);
	else qmc5883p_cfg_a(i2c, MODE_SINGLE | ODR_10HZ | OSR_1_8 | OSR_2_8);
	while(!qmc5883p_ready(i2c));
	qmc5883p_read(i2c, x, y, z);
}

uint8_t qmc5883p_ready(I2C_HandleTypeDef *i2c){
	uint8_t data = 0;
	HAL_I2C_Mem_Read(i2c, i2c_address, 0x09, I2C_MEMADD_SIZE_8BIT, &data, 1, 50);
	HAL_Delay(10);
	return data & 1;
}

uint16_t qmc5883p_debug(I2C_HandleTypeDef *i2c, char *str){
	uint8_t array[12];
	int16_t axis;
	uint16_t l = 0;
	HAL_I2C_Mem_Read(i2c, i2c_address, 0x00, I2C_MEMADD_SIZE_8BIT, array, 12, HAL_MAX_DELAY);
	l = sprintf(str, "%02X:%02X\r\n", 0, array[0]); //7
	axis = array[1];
	axis |= (int16_t)array[2] << 8;
	l += sprintf(&str[l], "X:%05d\r\n", axis); //9
	axis = array[3];
	axis |= (int16_t)array[4] << 8;
	l += sprintf(&str[l], "Y:%05d\r\n", axis); //9
	axis = array[5];
	axis |= (int16_t)array[6] << 8;
	l += sprintf(&str[l], "Z:%05d\r\n", axis); //9
	for (uint8_t i=0; i<5; i++) l += sprintf(&str[l], "%02X:%02X\r\n", i+7, array[i+7]);
	return l;
}

uint16_t qmc5883p_debug_axis(I2C_HandleTypeDef *i2c, char *str){
	uint8_t array[6];
	int16_t axis;
	uint16_t l = 0;
	HAL_I2C_Mem_Read(i2c, i2c_address, 0x01, I2C_MEMADD_SIZE_8BIT, array, 12, HAL_MAX_DELAY);
	axis = array[0];
	axis |= (int16_t)array[1] << 8;
	l += sprintf(&str[l], "X:%05d\r\n", axis); //9
	axis = array[2];
	axis |= (int16_t)array[3] << 8;
	l += sprintf(&str[l], "Y:%05d\r\n", axis); //9
	axis = array[4];
	axis |= (int16_t)array[5] << 8;
	l += sprintf(&str[l], "Z:%05d\r\n", axis); //9
	return l;
}

uint8_t qmc5883p_wait(I2C_HandleTypeDef *i2c){
	uint32_t time = HAL_GetTick();
	while (!qmc5883p_ready(i2c)){
		if (HAL_GetTick() - time > TIMEOUT) return 1;
	}
	return 0;
}

static uint32_t sqrt_int(uint32_t n)
{
    uint32_t x = n;
    uint32_t y = (x + 1) >> 1;
    while (y < x) {
        x = y;
        y = (x + n / x) >> 1;
    }
    return x;
}

uint16_t norm_int(int16_t x, int16_t y){
	uint32_t r2 = (uint32_t)(x*x) + (uint32_t)(y*y);
	return (uint16_t) sqrt_int(r2);
}

// returns angle in degrees, range: -180 .. +180
int16_t atan2_deg_int(int16_t x, int16_t y)
{
    int16_t abs_y = (y >= 0) ? y : -y;
    int16_t angle;

    if (x >= 0) {
        // first or fourth quadrant
        angle = 45 - (45 * (x - abs_y)) / (x + abs_y);
    } else {
        // second or third quadrant
        angle = 135 - (45 * (x + abs_y)) / (abs_y - x);
    }

    return (y < 0) ? -angle : angle;
}

