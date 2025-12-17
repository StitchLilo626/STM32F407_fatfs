/******************************************************************************
* Copyright (C), 2016-2020
* All rights reserved 
*
* File name: accelerometer.c
* Description: 加速度计驱动
*      
* Version: V1.00
* Author: 王新亮
* Creating Date: 2016.08.24 
*
* History: 	        
*			              
******************************************************************************/

#include "accelerometer.h"

/******************************************************************************
* Function: wInitAccelerometer
* Description: 加速度计初始化
*
*       
* Input: 无
* Output: wErrCode-错误码
*
* Author: 王新亮
* Create Date: 2016.09.04
* 
* History: 
*		
******************************************************************************/
int16_t wInitAccelerometer(void)
{
	int16_t wErrCode = BSP_INIT_ERR_NONE;

	//#if ACCELEROMETER_IC == LIS2HH12
	//wErrCode = wInitLis2hh12();
	//#endif

	// #if ACCELEROMETER_IC1 == IIS328DQ
	// wErrCode = wInitIIS328DQ();
	// #endif
//	 	
//	 #if ACCELEROMETER_IC == SCA3300
//	 wErrCode = wInitSCA3300();
//	 #endif

	#if ACCELEROMETER_IC == ADXL355
	wErrCode = wInitADXL355();
	#endif	
	
	return wErrCode;
}

/******************************************************************************
* Function: vTakeAcc
* Description: 采集加速度原始实时数据，计算加速度
*		
*       
* Input: pflAcc-指针，指向存储加速度的数据缓存
* Output: 无
*
* Author: 王新亮
* Create Date: 2016.09.04
* 
* History: 
*		
******************************************************************************/
void vTakeAcc(DW_ACC *pstwAcc)
{

	#if ACCELEROMETER_IC == ADXL355
					vTakeAccADXL355(pstwAcc);
	#endif

	return;
}
/******************************************************************************
* Function: void vwAccLSBToflAccMg(FL_ACC* pstflAccLSB,FL_ACC* pstflAccMg)
* Description: 将加速度原始实时数据转为实际数据
*		
*       
* Input: pstwAcc-指针，指向存储加速度的原始数据缓存
*        pstflAcc-指针，指向存储加速度的实际数据缓存
* Output: 无
*
* Author: 王志强
* Create Date: 2016.12.13
* 
* History: 
*		
******************************************************************************/
void vAccLSBToMg(FL_ACC* pstflAccLSB,FL_ACC* pstflAccMg)
{
  vADXL355LSBToMg(pstflAccLSB,pstflAccMg);
	return;
}

