/******************************************************************************
* Copyright (C), 2016-2020
* All rights reserved 
*
* File name: param.h
* Description: 
*      
* Version: V1.00
* Author: 王新亮
* Creating Date: 2016.08.24 
*
* History: 	        
*			              
******************************************************************************/

#ifndef PARAM_H
#define PARAM_H

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "db.h"
#include "main.h"
#include "alarm.h"

#define BOOT_SIZE			(8*FLASH_PAGE_SIZE)
#define APP_SIZE 			(56*FLASH_PAGE_SIZE)
#define UPDATE_SIZE 	(56*FLASH_PAGE_SIZE)
#define PARAM_SIZE 		(6*FLASH_PAGE_SIZE)
#define UPFLAG_SIZE		(2*FLASH_PAGE_SIZE)

#define BOOT_ADDRESS FLASH_BASE
#define APP_ADDRESS (BOOT_ADDRESS + BOOT_SIZE)
#define UPDATE_ADDRESS (APP_ADDRESS + APP_SIZE)
#define PARAM_ADDRESS (UPDATE_ADDRESS + UPDATE_SIZE)
#define UPFLAG_ADDRESS (PARAM_ADDRESS + PARAM_SIZE)

/*滤波（K值）结构体*/
typedef __packed struct	
{
	int8_t cLowTmp;	//滤波温度区间温度低
	int8_t cHighTmp;	//滤波温度区间温度高
	float flAccX_K;	//X轴滤波K值
	float flAccY_K;	//Y轴滤波K值
	float flAccZ_K;	//Z轴滤波K值
}K_STRUCTURE;

/*滤波（K值）参数*/
typedef __packed struct	
{      
	K_STRUCTURE  stKvalue[10];
	int8_t ucStandardTmp;	//滤波初始温度值
	uint8_t ucSFStandardNum;	//滤波温度实时采集间隔计数值
}SF_FILTER;


/*//倾角报警机制*/
typedef struct	
{
	float flAccWaveThreshold; //录波的震动阈值
	float flAccWaveThresholdS; //位移阶梯预警值
    uint8_t ucWaveTime; //录波的持续时间，单位秒
    uint8_t ucFreInt; //800hz频率的采样间隔，0全部采样，1间隔1个采样，2间隔2个采样
}WAVE_SAMPLE;

/*//485参数*/
typedef struct	
{
	uint8_t ucModbusAddr;									 /*modbus地址*/
	uint8_t ucBaudRate;									 /* 485串口波特率选择 */
}PARA_485;

#pragma pack(1)
/*系统参数结构定义*/
typedef struct	
{
	FL_ACC stAngleStandardAccMg;
	ALARM_PARAM stAlarmParam[ALARM_EVENT_NUM];
	WAVE_SAMPLE stWaveSample; //倾角报警机制	
	SF_FILTER stSoftwareFilter;
	uint8_t ucFftFlag; //瞬间位移与固有频率计算标志
	uint8_t ucAngleAverTimesNum;
	
	//增加485参数
	PARA_485 param485;
	//增加录波参数
	uint16_t crc16;	
}SYS_PARAM;
#pragma pack ()
extern SYS_PARAM sg_stSysParam;

void vInitParam(void);
void vDefaultSysParam(void);
void vGetStandardAccMg(float* pflStandardAccMg);
void vTakeWaveFlagParam(uint8_t * WaveFlag);
uint16_t uwTakeUpdataTime(void);
uint16_t crc16(const uint8_t * data, unsigned size);

#endif

