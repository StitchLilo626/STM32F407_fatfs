/******************************************************************************
* Copyright (C), 2016-2020
* All rights reserved 
*
* File name: calculation.c
* Description: 数据计算文件
*		数据计算封装在本模块内，其他功能模块只能通过本模块的函数计算数据
*      
* Version: V1.00
* Author: 王新亮
* Creating Date: 2016.08.24 
*  Up      Data:  2017.5.5   sgc
* History: 	        
*			              
******************************************************************************/

#include "db.h"
#include "acc.h"
#include "calculation.h"
#include "usart.h"
#include "rtc.h"

uint8_t ucTakeInstant=false;
uint8_t ucTakeWave;
uint8_t ucTakingWave=false;
uint8_t uWaveTimeCount=0;

/******************************************************************************
* Function: vInstantCalculationMgr
* Description: 实时加速度采集管理
*       
* Input: null		
* Output: null
*
* Author: 
* Create Date: 2016.08.25
* 
* History: 
*		
******************************************************************************/
void vInstantCalculationMgr(uint8_t ucTimerCount)
{
	float flMaxAccData;	
	/*判断是否有振动*/
	if(ucTakeInstant)
	{     
		/*采集加速度*/
		vAccMgr(ucTakeInstant);
		/*获取最大瞬时加速度*/
		vInstantMaxAccMgr();
    //瞬时加速度数据		
		wReadRTD(DB_INDEX_RTD_MAX_ACC_INSTANT_G, &flMaxAccData);
    //采集完加速度并计算之后再置0				
		ucTakeInstant=false;	
	}
	else
	{
		vAccMgr(ucTakeInstant);        
	}
	vAngleMgr();     
}
/******************************************************************************
* Function: vCalculationMgr
* Description: 指标计算管理（倾角倾向）
*       
* Input: null		
* Output: null
*
* Author: 
* Create Date: 2016.08.25
* 
* History: 
*		
******************************************************************************/
void vCalculationMgr(void)
{   		
	if(!ucTakeInstant)
	{
		/*获取加速度*/
		vAccMgr(ucTakeInstant);		
	}
	/*计算倾角倾向*/
	vAngleMgr();	
}

/******************************************************************************
* Function: vSetTakeInstant
* Description: 获取瞬时冲击状态
*       
* Input: null		
* Output: null
*
* Author: 
* Create Date: 2016.08.25
* 
* History: 
*		
******************************************************************************/
void vSetTakeInstant(void)
{
    ucTakeInstant=true;
}
/******************************************************************************
* Function: ucCalculationTimeJudg
* Description: 指标计算周期判断管理
*       
* Input: null		
* Output: null
*
* Author: 
* Create Date: 2016.08.25
* 
* History: 
*		
******************************************************************************/
uint8_t ucCalculationTimeJudg(void)
{
	static uint32_t udwCalTimer=0;
	uint8_t ucCalculationSign=0;


	if(udwCalTimer==0)
	{
//		udwCalTimer = udwGetTimetamp();	  
	}

//	if((udwGetTimetamp()-udwCalTimer)>sg_stSysParam.PerPa.claPeriod)
//	{
//		udwCalTimer = udwGetTimetamp();
//		ucCalculationSign=1;
//	}
	
	return ucCalculationSign;
}


uint8_t ucAlarmCheckTime(void)
{
	static uint32_t udwCalTimer=0;
	uint8_t ucCalculationSign=0;


	if(udwCalTimer==0)
	{
//		udwCalTimer = udwGetTimetamp();	  
	}

//	if((udwGetTimetamp()-udwCalTimer)>sg_stSysParam.PerPa.claPeriod)
//	{
//		udwCalTimer = udwGetTimetamp();
//		ucCalculationSign=1;
//	}
	
	return ucCalculationSign;
}
