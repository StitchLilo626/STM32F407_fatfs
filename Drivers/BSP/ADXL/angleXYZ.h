/******************************************************************************
* Copyright (C), 2020-2025
* All rights reserved 
*
* File name: angleXYZ.h
* Description: 三轴倾角计算驱动头文件
*      
* Version: V1.00
* Author: sgc
* Creating Date: 2020.06.16
*
* History: 	        
*			              
******************************************************************************/

#ifndef ANGLEXYZ_H
#define ANGLEXYZ_H
#include "db.h"

uint8_t ucGetAngleXYZ(FL_ACC stflAccIni, FL_ACC stflAccReal,FL_ANGLE * pstflAngle);

#endif 

