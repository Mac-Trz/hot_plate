/*
 * TMP102xxDRL.c
 *
 *  Created on: Nov 7, 2024
 *      Author: mac
 */

#include "TMP102xxDRL.h"

#define I2C_HANDLE hi2c1
extern I2C_HandleTypeDef I2C_HANDLE;

#define TEMP_I2C_DELAY 100000
#define DIV_13_BIT_RES 3
#define DIV_12_BIT_RES 4

int res_div=DIV_12_BIT_RES;

HAL_StatusTypeDef temp_write_reg(uint8_t h,uint8_t l,uint8_t reg_addr){
	HAL_StatusTypeDef ret;
	uint8_t buf[2]={0};
	buf[0]=reg_addr;

	ret=HAL_I2C_Master_Transmit(&I2C_HANDLE,TMP_102_ADDR,buf,1,TEMP_I2C_DELAY);//set reg pointer to register addr
	if(ret!=HAL_OK)return ret;

	buf[0]=h;
	buf[1]=l;

	ret=HAL_I2C_Master_Transmit(&I2C_HANDLE,TMP_102_ADDR,buf,2,TEMP_I2C_DELAY);//set reg pointer to configuration register

	return ret;

}

uint16_t temp_read_reg(uint8_t reg_addr){
	uint8_t buf[2]={0};
	buf[0]=reg_addr;

	HAL_I2C_Master_Transmit(&I2C_HANDLE,TMP_102_ADDR,buf,1,TEMP_I2C_DELAY);//set reg pointer to register addr

	HAL_I2C_Master_Receive(&I2C_HANDLE,TMP_102_ADDR,buf,2,TEMP_I2C_DELAY);//set reg pointer to configuration register
	uint16_t ret=(buf[0]<<8)+buf[1];
	return ret;
}

HAL_StatusTypeDef is_termom(){
	uint8_t buf[2]={0};
	buf[0]=0;

	return HAL_I2C_Master_Transmit(&I2C_HANDLE,TMP_102_ADDR,buf,1,TEMP_I2C_DELAY);

}





HAL_StatusTypeDef init_temp(){
	return temp_write_reg(INIT_REG_HIGH,INIT_REG_LOW,CONF_REG);
}

float get_temp(){
	//using 13 bit data format

	uint16_t reg= temp_read_reg(TEMP_REG);
	reg=reg>>res_div;

	//negative numbers
	if( ((reg>>12) & 0x01) ==1){
		reg=~reg;
		reg &=0x0FFF;
		reg +=1;
	}


	float ret=(float)reg/16;
	return ret;

}

