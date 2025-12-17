/******************************************************************************
* Copyright (C), 2016-2020
* All rights reserved 
*
* File name: acc.h
* Description: 加速度模块头文件
*		(1)采集加速度计原始数据
*		(2)计算加速度
*		(3)更新加速度实时数据
*      
* Version: V1.00
* Author: 王新亮
* Creating Date: 2016.08.24 
*
* History: 	        
*			              
******************************************************************************/

#ifndef ACC_H
#define ACC_H

//#define Direction_HIS_DATA_NUM 10
#include "param.h"

#define ANGLE_HIS_DATA_NUM 2
#define ANGLE_SAMPLE_MAX  20    //倾角计算采样加速度组数

void vAccMgr(uint8_t ucSign);
void vMaxAccMgr(void);
void vInitstAngleAcc(void);
void vAngleMgr(void);
void vInstantMaxAccMgr(void);
void vSetTakeInstant(void);
uint8_t ucResetXYZStandard(void);
void vTakeStandardAccMg(FL_ACC * stflStandardAccMg);
#endif

