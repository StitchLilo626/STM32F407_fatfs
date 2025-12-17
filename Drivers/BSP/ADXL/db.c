
/******************************************************************************
* Copyright (C), 2016-2020
* All rights reserved 
*
* File name: db.c
* Description: 数据库
*		实时数据封装在本模块内，其他功能模块只能通过本模块的函数读写实时数据
*		为保证效率，实时数据不再加数据校验
*      
* Version: V1.00
* Author: 王新亮
* Creating Date: 2016.08.24 
*
* History: 	        
*			              
******************************************************************************/


#include "acc.h" 
// #include "iis328dq.h"
#include "adxl355.h"
//#include "transport.h"
//#include "MqttClient.h"
//#include "cmsis_os.h"
#include "adc.h"
#include "db.h"
//#include "sht30beep.h"

/*实时数据*/
typedef struct	
{
	DW_ACC stwAcc[ADXL355_SAMPLE_NUM];
	float flVoltage[5];
	float flExternal[8];
	float flTemp;
	FL_ACC flAcc;
	FL_COMPASS flCompass;
	FL_ANGLE	stflAngle;
	GNSS_RTK gnssRTK;
	float flAngle;
	float flDirection;
	float flDirection_O;	
	float flMaxAccG;
	float flMaxAccInstantG;
	FL_ACC fl3MAXAccG;
	FL_ACC fl3MAXAccInstantG;
	float flIsd;
	float flFftA;
	float flFftX;
	float flFftY;
	float flFftZ;
	float flA;	
	uint8_t ucLAC[5];
	uint8_t ucCI[10];
}RTD;

static RTD  sg_stRTD;	//实时数据
//static RTD	Oldsg_stRTD={0};
extern SemaphoreHandle_t  Semaph_AccFlag;

/******************************************************************************
* Function: vInitDB
* Description: 数据库初始化	
*
*      
* Input: ucInitCmd-数据库索引
* Output: 无
*
* Author: 王新亮
* Create Date: 2016.09.20
* 
* History: 
*
*		
******************************************************************************/
void vInitDB(uint8_t ucInitCmd)
{
	switch (ucInitCmd)
	{
		case DB_INIT_RTD:	//实时数据初始化
			{
				memset((void *)&sg_stRTD, 0x00, sizeof(RTD));	
			}
			break;
		case DB_INIT_ALL: //数据库初始化，初始化实时数据，初始化历史数据(暂无)
			{
				/*初始化实时数据*/
				memset((void *)&sg_stRTD, 0x00, sizeof(RTD));
			}
		default:
			break;
	}
	return;	
}

/******************************************************************************
* Function: wReadRTD
* Description: 读取实时数据		
*      
* Input: ucIndex-数据库索
*		pucDatDest-指针，指向请求数据项的副本存储缓存
* Output: wErrCode
*
* Author: 王新亮
* update: sgc
* Create Date: 2016.09.20
* 
* History: 
*		
******************************************************************************/
int16_t wReadRTD(uint8_t ucIndex, void* pucDataDest)
{
	int16_t wErrCode = DB_ERR_READ_FAILD;
	
	switch (ucIndex)
	{
		case DB_INDEX_RTD_WACC:	//加速度
			{		
				memcpy(pucDataDest, sg_stRTD.stwAcc, sizeof(DW_ACC)*ADXL355_SAMPLE_NUM);
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_VOLTAGE:	//电压
			{		
				memcpy(pucDataDest, sg_stRTD.flVoltage, sizeof(float)*5);
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_EXTERNAL:	//外置设备
			{		
				memcpy(pucDataDest, &sg_stRTD.flExternal, 8*sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_ANGLE:	//计算角度
			{		
				memcpy(pucDataDest, &sg_stRTD.flAngle, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_DIRECTION:	//计算倾向
			{		
				memcpy(pucDataDest, &sg_stRTD.flDirection, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_MAX_ACC_G:	//最大加速度
			{		
				memcpy(pucDataDest, &sg_stRTD.flMaxAccG, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_MAX_ACC_INSTANT_G:	//瞬时最大加速度
			{		
				memcpy(pucDataDest, &sg_stRTD.flMaxAccInstantG, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;                        
		case DB_INDEX_RTD_TEMP:	//当前温度
			{		
				memcpy(pucDataDest, &sg_stRTD.flTemp, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;                        
		case DB_INDEX_RTD_FLACC:	//当前加速度
			{		
				memcpy(pucDataDest, &sg_stRTD.flAcc, sizeof(FL_ACC));
				wErrCode = DB_ERR_NONE;
			}
			break;   
		case DB_INDEX_RTD_FLISD:	//瞬间位移
			{		
				memcpy(pucDataDest, &sg_stRTD.flIsd, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_FLA:	//最大振幅
			{		
				memcpy(pucDataDest, &sg_stRTD.flA, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}			
		case DB_INDEX_RTD_FLFFTA:	//和方向固有频率
			{		
				memcpy(pucDataDest, &sg_stRTD.flFftA, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_FLFFTX:	//X方向固有频率
			{		
				memcpy(pucDataDest, &sg_stRTD.flFftX, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_FLFFTY:	//Y方向固有频率
			{		
				memcpy(pucDataDest, &sg_stRTD.flFftY, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_FLFFTZ:	//Z方向固有频率
			{		
				memcpy(pucDataDest, &sg_stRTD.flFftZ, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;  
		case DB_INDEX_RTD_MAX_3ACC_G:	//3轴最大加速度
			{		
				memcpy(pucDataDest, &sg_stRTD.fl3MAXAccG, sizeof(FL_ACC));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_MAX_3ACC_INSTANT_G:	//3轴瞬时最大加速度
			{		
				memcpy(pucDataDest, &sg_stRTD.fl3MAXAccInstantG, sizeof(FL_ACC));
				wErrCode = DB_ERR_NONE;
			}
			break;      			
		case DB_INDEX_ALL:	//全部数据
			{		
				memcpy((void *)pucDataDest, (const void *)&sg_stRTD, sizeof(RTD));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_FLCOMPASS:	//当前磁场强度
			{		
				memcpy(pucDataDest, &sg_stRTD.flCompass, sizeof(FL_COMPASS));
				wErrCode = DB_ERR_NONE;
			}
			break; 	
		case DB_INDEX_RTD_3ANGLE:	//当前三轴角度
			{
				memcpy(pucDataDest, &sg_stRTD.stflAngle, sizeof(FL_ANGLE));
				wErrCode = DB_ERR_NONE;
			}
			break; 	
		case DB_INDEX_RTD_DIRECTION_O:	//当前倾向（未加电子罗盘的计算值）
			{		
				memcpy(pucDataDest, &sg_stRTD.flDirection_O, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break; 	
		case DB_INDEX_RTD_LAC:	//当前倾向（未加电子罗盘的计算值）
			{		
				memcpy(pucDataDest, &sg_stRTD.ucLAC, 2);
				wErrCode = DB_ERR_NONE;
			}
			break; 
		case DB_INDEX_RTD_CI:	//当前倾向（未加电子罗盘的计算值）
			{		
				memcpy(pucDataDest, &sg_stRTD.ucCI, 2);
				wErrCode = DB_ERR_NONE;
			}
			break; 
		case DB_INDEX_RTD_RTK:
        {
				memcpy(pucDataDest, &sg_stRTD.gnssRTK, sizeof(GNSS_RTK));
				wErrCode = DB_ERR_NONE;			
		}	
        break;		
		default:
		break;
	}

	return wErrCode; 
}

/******************************************************************************
* Function: wWritetRTD
* Description: 更新实时数据
*
*
* Input: ucIndex-数据库索引
*		pstDatSrc-指针，指向写入的数据
* Output: wErrCode
*
* Author: 王新亮
* Create Date: 2016.09.20
* 
* History: 
*		
******************************************************************************/
int16_t wWriteRTD(uint8_t ucIndex, void* pucDataSrc)
{
	int16_t wErrCode = DB_ERR_WRITE_FAILD;

	switch (ucIndex)
	{
		case DB_INDEX_RTD_WACC:	//加速度
			{
				memcpy(sg_stRTD.stwAcc, pucDataSrc, sizeof(DW_ACC)*ADXL355_SAMPLE_NUM);
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_VOLTAGE:	//电压
			{
				memcpy(sg_stRTD.flVoltage, pucDataSrc, sizeof(float)*5);
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_EXTERNAL:	//外置设备
			{
				memcpy(&sg_stRTD.flExternal, pucDataSrc, 8*sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_ANGLE:	//计算角度
			{
				memcpy(&sg_stRTD.flAngle, pucDataSrc, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_DIRECTION:	//计算倾向
			{
				memcpy(&sg_stRTD.flDirection, pucDataSrc, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_MAX_ACC_G:	//最大加速度
			{
				memcpy(&sg_stRTD.flMaxAccG, pucDataSrc, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
    case DB_INDEX_RTD_TEMP:	//当前温度
			{		
				memcpy(&sg_stRTD.flTemp,pucDataSrc, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;                        
    case DB_INDEX_RTD_FLACC:	//当前加速度
			{		
				memcpy(&sg_stRTD.flAcc,pucDataSrc, sizeof(FL_ACC));
				wErrCode = DB_ERR_NONE;
			}
			break; 
		case DB_INDEX_RTD_MAX_ACC_INSTANT_G:	//瞬时最大加速度
			{
				memcpy(&sg_stRTD.flMaxAccInstantG, pucDataSrc, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_FLISD:	//瞬间位移
			{		
				memcpy(&sg_stRTD.flIsd, pucDataSrc, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_FLA:	//最大振幅
			{		
				memcpy( &sg_stRTD.flA, pucDataSrc, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}						
		case DB_INDEX_RTD_FLFFTA:	//和方向固有频率
			{		
				memcpy(&sg_stRTD.flFftA, pucDataSrc, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_FLFFTX:	//X方向固有频率
			{		
				memcpy(&sg_stRTD.flFftX, pucDataSrc, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_FLFFTY:	//Y方向固有频率
			{		
				memcpy(&sg_stRTD.flFftY, pucDataSrc, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_FLFFTZ:	//Z方向固有频率
			{		
				memcpy(&sg_stRTD.flFftZ, pucDataSrc, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break;  			
		case DB_INDEX_RTD_MAX_3ACC_G:	//3轴最大加速度
			{		
				memcpy(&sg_stRTD.fl3MAXAccG, pucDataSrc, sizeof(FL_ACC));
				wErrCode = DB_ERR_NONE;
			}
			break;
		case DB_INDEX_RTD_MAX_3ACC_INSTANT_G:	//3轴瞬时最大加速度
			{		
				memcpy( &sg_stRTD.fl3MAXAccInstantG, pucDataSrc, sizeof(FL_ACC));
				wErrCode = DB_ERR_NONE;
			}
			break; 			
		case DB_INDEX_RTD_FLCOMPASS:	//当前磁场强度
			{		
				memcpy(&sg_stRTD.flCompass, pucDataSrc, sizeof(FL_COMPASS));
				wErrCode = DB_ERR_NONE;
			}
			break; 		
		case DB_INDEX_RTD_3ANGLE:	//当前三轴角度
			{
				memcpy(&sg_stRTD.stflAngle, pucDataSrc, sizeof(FL_ANGLE));
				wErrCode = DB_ERR_NONE;
			}
			break; 	
		case DB_INDEX_RTD_DIRECTION_O:	//当前倾向（未加电子罗盘的计算值）
			{		
				memcpy(&sg_stRTD.flDirection_O, pucDataSrc, sizeof(float));
				wErrCode = DB_ERR_NONE;
			}
			break; 		
		case DB_INDEX_RTD_LAC:	//当前倾向（未加电子罗盘的计算值）
			{		
				memcpy(&sg_stRTD.ucLAC, pucDataSrc, 2);
				wErrCode = DB_ERR_NONE;
			}
			break; 				
		case DB_INDEX_RTD_CI:	//当前倾向（未加电子罗盘的计算值）
			{		
				memcpy(&sg_stRTD.ucCI, pucDataSrc, 4);
				wErrCode = DB_ERR_NONE;
			}
			break; 				
		case DB_INDEX_RTD_RTK:
        {
				memcpy(&sg_stRTD.gnssRTK,pucDataSrc,sizeof(GNSS_RTK));
				wErrCode = DB_ERR_NONE;			
		}	
        break;			
		default:
			break;
	}

	return wErrCode;
}

void ClearMaxAcc(void)
{
	memset(&sg_stRTD.flMaxAccG, 0, sizeof(float));
	memset(&sg_stRTD.fl3MAXAccG, 0, sizeof(FL_ACC));
}

//int8_t vPeriodDataPub(uint8_t type)
//{
//  uint8_t tempBub[880];
//	char *id = (char*)MQTT_Param.MQTT[0].id;		
//	
//  osEventFlagsSet(EventForAlarmHandle,BIT_5_SHT30); 	

//	DevRunParam.TakePeriodFlag=1;

//#if 0	
//	if ((int)(Oldsg_stRTD.stflAngle.flAngleX*1000) == (int)(sg_stRTD.stflAngle.flAngleX*1000)||0==(int)(sg_stRTD.stflAngle.flAngleX*1000))
//	sg_stRTD.stflAngle.flAngleX+=0.001f;
//	if ((int)(Oldsg_stRTD.stflAngle.flAngleY*1000) == (int)(sg_stRTD.stflAngle.flAngleY*1000)||0==(int)(sg_stRTD.stflAngle.flAngleY*1000))
//	sg_stRTD.stflAngle.flAngleY+=0.001f;
//	if ((int)(Oldsg_stRTD.stflAngle.flAngleZ*1000) == (int)(sg_stRTD.stflAngle.flAngleZ*1000)||0==(int)(sg_stRTD.stflAngle.flAngleZ*1000))
//	sg_stRTD.stflAngle.flAngleZ+=0.001f;
//	if ((int)(Oldsg_stRTD.flAngle*1000) == (int)(sg_stRTD.flAngle*1000))
//	sg_stRTD.flAngle+=0.001f;
//  
//	if (0 != (int)(sg_stRTD.fl3MAXAccG.flAccX*1000)||0 != (int)(sg_stRTD.fl3MAXAccG.flAccY*1000)||0 != (int)(sg_stRTD.fl3MAXAccG.flAccZ*1000))
//	{
//	if ((int)(Oldsg_stRTD.fl3MAXAccG.flAccX*1000) == (int)(sg_stRTD.fl3MAXAccG.flAccX*1000))
//	  sg_stRTD.fl3MAXAccG.flAccX = 0.0;
//	if ((int)(Oldsg_stRTD.fl3MAXAccG.flAccY*1000) == (int)(sg_stRTD.fl3MAXAccG.flAccY*1000))
//	  sg_stRTD.fl3MAXAccG.flAccY = 0.0;
//	if ((int)(Oldsg_stRTD.fl3MAXAccG.flAccZ*1000) == (int)(sg_stRTD.fl3MAXAccG.flAccZ*1000))
//	  sg_stRTD.fl3MAXAccG.flAccZ = 0.0;
//	if ((int)(Oldsg_stRTD.flMaxAccG*1000) == (int)(sg_stRTD.flMaxAccG*1000))
//	  sg_stRTD.flMaxAccG = 0.0;
//	}
//		
//	Oldsg_stRTD=sg_stRTD;		
//#endif
//	sprintf((char*)&tempBub[3],"{\"%s\":{\"L1_QJ_%s\":{\"X\":%0.3f,\"Y\":%0.3f,\"Z\":%0.3f,\"angle\":%0.3f,\"AZI\":%0.3f},\"L1_JS_%s\":{\"gX\":%0.3f,\"gY\":%0.3f,\"gZ\":%0.3f},\"L1_ZD_%s\":{\"zdvalue\":%0.3f,\"zdX\":%0.3f,\"zdY\":%0.3f,\"zdZ\":%0.3f},\"S1_ZT_%s\":{\"solar_volt\":%0.3f,\"voltage2\":%0.3f,\"ext_power_volt\":%0.3f,\"voltage1\":%0.3f,\"temp\":%0.3f,\"humidity\":%0.3f,\"signal_4G\":%d,\"lon\":%0.3f,\"lat\":%0.3f},\"type\":%d}}",		
//	id,	
//	id,sg_stRTD.stflAngle.flAngleX,sg_stRTD.stflAngle.flAngleY,sg_stRTD.stflAngle.flAngleZ,//当前三轴角度
//	sg_stRTD.flAngle,//计算角度
//	sg_stRTD.flDirection_O,//当前倾角(未加电子罗盘的计算数值)
//	id,sg_stRTD.flAcc.flAccX,sg_stRTD.flAcc.flAccY,sg_stRTD.flAcc.flAccZ,//当前三轴加速度
//	id,sg_stRTD.flMaxAccG,
//	sg_stRTD.fl3MAXAccG.flAccX,sg_stRTD.fl3MAXAccG.flAccY,sg_stRTD.fl3MAXAccG.flAccZ,//三轴最大加速度			
//	id,getVoltage(1),getVoltage(3),getVoltage(2),getVoltage(4),DevRunParam.csqth.device_temp,DevRunParam.csqth.device_humi,DevRunParam.csqth.csq_value,115.97494,40.45672,
//	type);		
//	
//	DevRunParam.TakePeriodFlag=0;

//	xSemaphoreTake(Semaph_AccFlag, portMAX_DELAY);

//	DevRunParam.ClearAccFlag = 1;
//	memset(&sg_stRTD.flMaxAccG, 0, sizeof(float));
//	memset(&sg_stRTD.fl3MAXAccG, 0, sizeof(FL_ACC));		
//	DevRunParam.ClearAccFlag = 0;		
//	xSemaphoreGive(Semaph_AccFlag); 
//	
//	tempBub[0] = 0x01;
//	tempBub[1] = strlen((char*)&tempBub[3]) >> 8 & 0xff;
//	tempBub[2] = strlen((char*)&tempBub[3]) & 0xff;	
//	
//  switch (type)
//	{
//		case 1:
//		MQTTMsgPublish((uint8_t*)tempBub,strlen((char*)&tempBub[3])+3,"$dp",PERIOD_DATA_TYPE);	
//		break;
//		case 3:
//	  MQTTMsgPublish((uint8_t*)tempBub,strlen((char*)&tempBub[3])+3,"$dp",IMD_DATA_TYPE);			
//		break;
//	}
//	
//	return 0; 
//}

//int8_t vAlarmDataPub(void)
//{
//  uint8_t tempBub[800];
//	char *id = (char*)MQTT_Param.MQTT[0].id;	
//		
//#if 0			
//	if ((int)(Oldsg_stRTD.stflAngle.flAngleX*1000) == (int)(sg_stRTD.stflAngle.flAngleX*1000)||0==(int)(sg_stRTD.stflAngle.flAngleX*1000))
//	sg_stRTD.stflAngle.flAngleX+=0.001f;
//	if ((int)(Oldsg_stRTD.stflAngle.flAngleY*1000) == (int)(sg_stRTD.stflAngle.flAngleY*1000)||0==(int)(sg_stRTD.stflAngle.flAngleY*1000))
//	sg_stRTD.stflAngle.flAngleY+=0.001f;
//	if ((int)(Oldsg_stRTD.stflAngle.flAngleZ*1000) == (int)(sg_stRTD.stflAngle.flAngleZ*1000)||0==(int)(sg_stRTD.stflAngle.flAngleZ*1000))
//	sg_stRTD.stflAngle.flAngleZ+=0.001f;
//	if ((int)(Oldsg_stRTD.flAngle*1000) == (int)(sg_stRTD.flAngle*1000))
//	sg_stRTD.flAngle+=0.001f;
//  
//	if (0 != (int)(sg_stRTD.fl3MAXAccG.flAccX*1000)||0 != (int)(sg_stRTD.fl3MAXAccG.flAccY*1000)||0 != (int)(sg_stRTD.fl3MAXAccG.flAccZ*1000))
//	{
//	if ((int)(Oldsg_stRTD.fl3MAXAccG.flAccX*1000) == (int)(sg_stRTD.fl3MAXAccG.flAccX*1000))
//	  sg_stRTD.fl3MAXAccG.flAccX = 0.0;
//	if ((int)(Oldsg_stRTD.fl3MAXAccG.flAccY*1000) == (int)(sg_stRTD.fl3MAXAccG.flAccY*1000))
//	  sg_stRTD.fl3MAXAccG.flAccY = 0.0;
//	if ((int)(Oldsg_stRTD.fl3MAXAccG.flAccZ*1000) == (int)(sg_stRTD.fl3MAXAccG.flAccZ*1000))
//	  sg_stRTD.fl3MAXAccG.flAccZ = 0.0;
//	if ((int)(Oldsg_stRTD.flMaxAccG*1000) == (int)(sg_stRTD.flMaxAccG*1000))
//	  sg_stRTD.flMaxAccG = 0.0;
//	}
//		
//	Oldsg_stRTD=sg_stRTD;	
//#endif
//	sprintf((char*)&tempBub[3],"{\"%s\":{\"L1_QJ_%s\":{\"X\":%0.3f,\"Y\":%0.3f,\"Z\":%0.3f,\"angle\":%0.3f,\"AZI\":%0.3f},\"L1_JS_%s\":{\"gX\":%0.3f,\"gY\":%0.3f,\"gZ\":%0.3f},\"L1_ZD_%s\":{\"zdvalue\":%0.3f,\"zdX\":%0.3f,\"zdY\":%0.3f,\"zdZ\":%0.3f},\"type\":%d}}",		
//	id,	
//	id,sg_stRTD.stflAngle.flAngleX,sg_stRTD.stflAngle.flAngleY,sg_stRTD.stflAngle.flAngleZ,//当前三轴角度
//	sg_stRTD.flAngle,//计算角度
//	sg_stRTD.flDirection_O,//当前倾角(未加电子罗盘的计算数值)
//	id,sg_stRTD.flAcc.flAccX,sg_stRTD.flAcc.flAccY,sg_stRTD.flAcc.flAccZ,//当前三轴加速度
//	id,sg_stRTD.flMaxAccG,
//	sg_stRTD.fl3MAXAccG.flAccX,sg_stRTD.fl3MAXAccG.flAccY,sg_stRTD.fl3MAXAccG.flAccZ,//三轴最大加速度
//	2);			

//	xSemaphoreTake(Semaph_AccFlag, portMAX_DELAY);
//	DevRunParam.ClearAccFlag = 1;
//	memset(&sg_stRTD.flMaxAccG, 0, sizeof(float));
//	memset(&sg_stRTD.fl3MAXAccG, 0, sizeof(FL_ACC));		
//	DevRunParam.ClearAccFlag = 0;	
//	xSemaphoreGive(Semaph_AccFlag); 
//	
//	tempBub[0] = 0x01;
//	tempBub[1] = strlen((char*)&tempBub[3]) >> 8 & 0xff;
//	tempBub[2] = strlen((char*)&tempBub[3]) & 0xff;	
//	MQTTMsgPublish((uint8_t*)tempBub,strlen((char*)&tempBub[3])+3,"$dp",ALARM_DATA_TYPE);
//	return 0;
//}



