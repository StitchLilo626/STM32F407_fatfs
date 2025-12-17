/******************************************************************************
* Copyright (C), 2016-2020
* All rights reserved 
*
* File name: accelerometer.h
* Description: 加速度计驱动头文件
*      
* Version: V1.00
* Author: 王新亮
* Creating Date: 2016.08.24 
*
* History: 	        
*			              
******************************************************************************/

#ifndef ACCELEROMETER_H
#define ACCELEROMETER_H

#include <stdint.h>
#include <stdbool.h>
#include "acc.h"

/*支持的芯片列表*/
//#define LIS2HH12 1
//#define IIS328DQ 2
//#define SCA3300  3
#define ADXL355  4
///*指定芯片驱动*/
//#define ACCELEROMETER_IC LIS2HH12
/*指定芯片驱动*/
#define ACCELEROMETER_IC  ADXL355
// #define ACCELEROMETER_IC1  IIS328DQ
// //#define ACC_CALAULATION_ADXL355
// //#if ACCELEROMETER_IC == LIS2HH12
// //#include "lis2hh12.h"
// //#endif

// #if ACCELEROMETER_IC1 == IIS328DQ
// #include "iis328dq.h"
// #endif

//#if ACCELEROMETER_IC == SCA3300
//#include "sca3300.h"
//#endif

#if ACCELEROMETER_IC == ADXL355
#include "adxl355.h"
#endif

int16_t wInitAccelerometer(void);
void vTakeAcc(DW_ACC *pstwAcc);
void vAccLSBToMg(FL_ACC* pstflAccLSB,FL_ACC* pstflAccMg);

#endif

