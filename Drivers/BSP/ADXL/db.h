/******************************************************************************
* Copyright (C), 2016-2020
* All rights reserved 
*
* File name: db.h
* Description: 数据库头文件
*      
* Version: V1.00
* Author: 王新亮
* Creating Date: 2016.08.24 
*
* History: 	        
*			              
******************************************************************************/

#ifndef DB_H
#define DB_H

#include <stdint.h>
#include <string.h>

/*数据库错误码*/
#define DB_ERR_NONE 1	//数据库操作无错误
#define DB_ERR_READ_FAILD -1	//数据库读出错
#define DB_ERR_WRITE_FAILD -2	//数据库写出错

/*数据库初始化命令定义*/
#define DB_INIT_ALL 0x01	//初始化数据库
#define DB_INIT_RTD 0x02	//初始化实时数据

/*数据库用户数据类型索引定义*/
/*实时数据*/
#define DB_INDEX_RTD_WACC 0x01	//加速度
#define DB_INDEX_RTD_VOLTAGE 0x02	//电压
#define DB_INDEX_RTD_EXTERNAL 0x03	//外加模块
#define DB_INDEX_RTD_ANGLE 0x04	//倾角
#define DB_INDEX_RTD_DIRECTION 0x05	//倾向
#define DB_INDEX_RTD_MAX_ACC_G 0x06   //最大加速度
#define DB_INDEX_RTD_MAX_ACC_INSTANT_G 0x07//瞬时最大加速度
#define DB_INDEX_RTD_TEMP 0x08   //温度
#define DB_INDEX_RTD_FLACC 0x09   //当前加速度
#define DB_INDEX_RTD_FLISD 0x0A   //瞬间位移
#define DB_INDEX_RTD_FLA 0x0B   //最大振幅
#define DB_INDEX_RTD_FLFFTA 0x0C   //和方向固有频率
#define DB_INDEX_RTD_FLFFTX 0x0D   //X方向固有频率
#define DB_INDEX_RTD_FLFFTY 0x0E   //Y方向固有频率
#define DB_INDEX_RTD_FLFFTZ 0x0F   //Z方向固有频率
#define DB_INDEX_RTD_MAX_3ACC_G 0x10   //3轴最大加速度
#define DB_INDEX_RTD_MAX_3ACC_INSTANT_G 0x11//3轴瞬时最大加速度
#define DB_INDEX_RTD_FLCOMPASS 0x12   //当前磁场强度
#define DB_INDEX_RTD_3ANGLE 0x13   //三轴角度
#define DB_INDEX_RTD_DIRECTION_O 0x14//未加电子罗盘的计算倾向
#define DB_INDEX_RTD_LAC 0x15   //LAC
#define DB_INDEX_RTD_CI 0x16   //CI
#define DB_INDEX_RTD_RTK 0x17   //GNSS RTK

#define DB_INDEX_ALL 0xFF	//全部数据



/*三轴角度*/
typedef struct	
{
	float flAngleX;
	float flAngleY;
	float flAngleZ;
}FL_ANGLE;

/*磁强度*/
typedef struct	
{
	float flCompassX;
	float flCompassY;
	float flCompassZ;
}FL_COMPASS;
/*加速度*/
typedef struct	
{
	float flAccX;
	float flAccY;
	float flAccZ;
}FL_ACC;

/*加速度*/
typedef struct	
{
	int16_t wAccX;
	int16_t wAccY;
	int16_t wAccZ;
}W_ACC;

/*加速度*/
typedef struct	
{
	int32_t dwAccX;
	int32_t dwAccY;
	int32_t dwAccZ;
}DW_ACC;

/*GNSS RTK*/
typedef struct	
{
	float x;
	float y;
	float z;	
	float gpsTotalX;
	float gpsTotalY;
	float gpsTotalZ;
}GNSS_RTK;


void vInitDB(uint8_t ucInitCmd);
int16_t wReadRTD(uint8_t ucIndex, void* pucDataDest);	//读取实时数据	
int16_t wWriteRTD(uint8_t ucIndex, void* pucDataSrc);	//更新实时数据
int16_t wReadWxlRTD(uint8_t ucIndex, uint8_t ucType,void* pucDataDest);
int16_t wWriteWxlRTD(uint8_t ucIndex, uint8_t ucLen,void* pucDataSrc);
void ClearMaxAcc(void);
#endif

