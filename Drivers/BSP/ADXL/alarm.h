/******************************************************************************
* Copyright (C), 2016-2020 
* All rights reserved 
*
* File name: alarm.h
* Description: 告警模块头文件
*      
* Version: V1.00
* Author: 王新亮
* Creating Date: 2016.08.24 
*
* History: 	        
*			              
******************************************************************************/

#ifndef ALARM_H
#define ALARM_H

#include <stdint.h>
#include <stdbool.h>

#define ALARM_EVENT_NUM 3

#define ALARM_INDEX_ANGLE_1 0
#define ALARM_INDEX_ACC_3 1
#define ALARM_INDEX_EXTERNAL_20 2 

#if 1
/*预警参数*/
typedef struct	
{
    uint8_t ucAlarmCheck;					/*是否启动报警标志*/
    uint16_t uwAlarmIndex;				/*报警上报编号*/
    float flAlarmUpLimit;					/*报警上限阈值*/
    float flAlarmSuperUpLimit;		/*报警上上限阈值*/
    float flAlarmLowLimit;				/*报警下限阈值*/
    uint8_t ucAlarmLedColor;			/*报警超上限颜色*/
    uint8_t ucAlarmLedSuperColor;	/*报警超上上限颜色*/
    uint8_t ucAlarmLastLimit;			/*保留字节*/
    uint8_t ucAlarmsGradValue;		/*告警梯度预警值        此值为浮点数不可用*/
    uint8_t ucAlarmsGradNum;			/*加密次数*/
	uint8_t ucAlarmsGradInterval;  /*加密间隔*/
}ALARM_PARAM;

/*预警信息*/
typedef struct	
{
	uint8_t ucAlarmSymbol;
	float flAlarmData;
	uint8_t ucAlarmStartCount;
	uint8_t ucAlarmLastCount;
	uint8_t ucAlarmStartLimit;		
	uint8_t ucAlarmStopLimit;
	uint8_t xyz_limit;
	uint8_t ucAlarmStopCount;   
    ALARM_PARAM stAlarmParam;
}ALARM_DB;

#else
/*预警参数*/
typedef struct	
{
    uint8_t ucAlarmCheck;
    uint16_t uwAlarmIndex;
    float flAlarmUpLimit;
    float flAlarmSuperUpLimit;
    float flAlarmLowLimit;
    uint8_t ucAlarmLedColor;
    uint8_t ucAlarmLedSuperColor;
    uint8_t ucAlarmStartLimit;
    uint8_t ucAlarmLastLimit;
    uint8_t ucAlarmStopLimit;
	uint8_t xyz_limit;
}ALARM_PARAM;

/*预警信息*/
typedef struct	
{
    uint8_t ucAlarmSymbol;
    float flAlarmData;
    uint8_t ucAlarmStartCount;
    uint8_t ucAlarmLastCount;
    uint8_t ucAlarmStopCount;   
    ALARM_PARAM stAlarmParam;
}ALARM_DB;
#endif


extern uint8_t ucSendType;

void vAlarmMgr(void);
void vSetAlarmSymbol(uint16_t ucSymbol);
void vAlarmCheck(ALARM_DB* pstAlarmDB, uint8_t type);
void vGetAlarmInfo(uint8_t ucAlarmIndex, ALARM_DB* pstAlarmDB);
void vAlarmCount(uint8_t ucAlarmIndex);
uint8_t ucReadAlarmDB(void);

#endif

