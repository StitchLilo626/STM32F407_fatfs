/******************************************************************************
* Copyright (C), 2016-2020
* All rights reserved 
*
* File name: calculation.h
* Description: 数据计算头文件
*      
* Version: V1.00
* Author: 王志强
* Creating Date: 2016.12.07 
*
* History: 	        
*			              
******************************************************************************/
#ifndef CALCULATION_H
#define CALCULATION_H

#include <stdint.h>
void vCalculationMgr(void);
void vInstantCalculationMgr(uint8_t ucTimerCount);
void vSetTakeInstant(void);
uint16_t uwMemCpyWave(uint8_t *pucBuf, uint16_t uwNumber);
extern uint8_t ucTakeInstant;
uint8_t ucCalculationTimeJudg(void);
#endif
