/******************************************************************************
* Copyright (C), 2016-2020
* All rights reserved 
*
* File name: alarm.c
* Description: 告警模块
*      
* Version: V1.00
* Author: 王新亮
* Creating Date: 2016.08.24 
*
* History: 	        
*			              
******************************************************************************/

//#include "param.h"
#include "alarm.h"
//#include "led.h"
#include "db.h"
#include "acc.h"
//#include "Air724ug.h"
//#include "cmsis_os.h"

//uint32_t udwGetTimetamp(void);


static ALARM_DB sg_stAlarmDB[ALARM_EVENT_NUM];	//实时预警信息
uint8_t ucSendType = 0;

//static void vSendAlarmInfo(ALARM_DB* pstAlarmDB);
//static uint8_t ucGetAlarmNum(uint16_t uwDataIndex);

/******************************************************************************
* Function: InitWarnParam
* Description: 报警参数初始化
*       
* Input: null		
* Output: null
*
* Author: wxy
* Create Date: 2022.10.25
* 
* History: 
*		
******************************************************************************/
void InitWarnParam(void)
{
	int i;
	for (i = 0; i < 3; ++i)
	{
    sg_stSysParam.stAlarmParam[i].ucAlarmLastLimit=2;
    sg_stAlarmDB[i].ucAlarmStartLimit=1;
    sg_stAlarmDB[i].ucAlarmStopLimit=0;
    sg_stAlarmDB[i].xyz_limit=10;
	}
}


/******************************************************************************
* Function: vAlarmMgr
* Description: 预警通道管理
*       
* Input: 无
* Output: 无
*
* Author: 王志强
* Create Date: 2016.12.12
* 
* History: 
*		
******************************************************************************/
void vAlarmMgr(void)
{
    /*判断突发预警*/
    uint8_t i;
    
	/*读取实时数据*/
    wReadRTD(DB_INDEX_RTD_ANGLE,&sg_stAlarmDB[ALARM_INDEX_ANGLE_1].flAlarmData);//倾角数据
    wReadRTD(DB_INDEX_RTD_MAX_ACC_INSTANT_G,&sg_stAlarmDB[ALARM_INDEX_ACC_3].flAlarmData);//瞬时加速度数据
	
	/*读取告警阈值*/
    for(i=0;i<ALARM_EVENT_NUM;i++)
    {
        memcpy(&sg_stAlarmDB[i].stAlarmParam,&sg_stSysParam.stAlarmParam[i],sizeof(ALARM_PARAM));
    }
    
	/*更新告警标识*/  
    for(i=0;i<ALARM_EVENT_NUM;i++)
    {
        vAlarmCheck(&sg_stAlarmDB[i], i);
    }
    
    /*根据瞬时加速度获取历史最大加速度,在同一个循环里处理是防止丢失加速度值*/
    vMaxAccMgr();
}

void vAlarmCheck(ALARM_DB* pstAlarmDB, uint8_t type)
{
	static uint8_t JM_Alarm[3]={0};/*启动加密报警标志*/
//	static uint32_t JM_AlarmTime[3]={0};/*启动加密报警时间间隔*/
//	static uint8_t JM_AlarmCount[3]={0};/*启动加密报警次数*/
	
	/*	 wxy 20221102 start*/
	static float flAlarmUpflag[3]={0};
	static float flAlarmlowflag[3]={0};
	float flAlarmUpLimitTmp,flAlarmLowLimitTmp,flAlarmsGradValue;/*使用临时变量,根据当前梯度值选择*/
	if (type == 0)
	{
		flAlarmsGradValue = sg_stSysParam.stWaveSample.flAccWaveThreshold;
	}
	else if (type == 1)
	{
		flAlarmsGradValue = sg_stSysParam.stWaveSample.flAccWaveThresholdS;
	}
	
	/*ADXL355 设备角度范围 这样处理不是很合理*/
	flAlarmUpLimitTmp = pstAlarmDB->stAlarmParam.flAlarmUpLimit 
											+ (flAlarmUpflag[type]);
	if (flAlarmUpLimitTmp > 180)
	{
		flAlarmUpLimitTmp = 180;
	}
	flAlarmLowLimitTmp = pstAlarmDB->stAlarmParam.flAlarmLowLimit
											- (flAlarmlowflag[type]);
	if (flAlarmUpLimitTmp < 0)
	{
		flAlarmUpLimitTmp = 0;
	}
	
	if((pstAlarmDB->flAlarmData<pstAlarmDB->stAlarmParam.flAlarmUpLimit)
		&&(pstAlarmDB->flAlarmData>pstAlarmDB->stAlarmParam.flAlarmLowLimit))
	{
		flAlarmUpflag[type] = 0;
		flAlarmlowflag[type] = 0;
	}		
	/*	 wxy 20221102 end*/

    if(pstAlarmDB->stAlarmParam.ucAlarmCheck && ucSendType == 0)
    {
        if(pstAlarmDB->flAlarmData>flAlarmUpLimitTmp
					||pstAlarmDB->flAlarmData<flAlarmLowLimitTmp)
        {//预警情况
            pstAlarmDB->ucAlarmStartCount++;
            pstAlarmDB->ucAlarmStopCount=0;//正常情况计数清零
            if (pstAlarmDB->ucAlarmStartCount<pstAlarmDB->ucAlarmStartLimit)
            {//在允许的次数内，还不可以报警
                pstAlarmDB->ucAlarmSymbol=false;
            }else{//可以报警
                pstAlarmDB->ucAlarmStartCount--;//保持预警情况计数
                pstAlarmDB->ucAlarmLastCount++;//预警发送情况计数
                if(pstAlarmDB->stAlarmParam.ucAlarmLastLimit==0||pstAlarmDB->ucAlarmLastCount<= pstAlarmDB->stAlarmParam.ucAlarmLastLimit)
                {//持续次数为零或者在允许的次数内进行预警
                    pstAlarmDB->ucAlarmSymbol=true;
                    if(pstAlarmDB->flAlarmData>pstAlarmDB->stAlarmParam.flAlarmSuperUpLimit)
                    {
                        //vAlmLedSet(pstAlarmDB->stAlarmParam.ucAlarmLedSuperColor,2);//显示红色预警灯		
//						osEventFlagsSet(EventForAlarmHandle,BIT_1_RED_LED);     								
                    }
					else
					{
					//vAlmLedSet(pstAlarmDB->stAlarmParam.ucAlarmLedColor,2);//显示黄色预警灯
//						osEventFlagsSet(EventForAlarmHandle,BIT_2_YELL_LED);     									
					}                    									
					ucSendType = 1;//标记数据发送类型为报警数据发送
					JM_Alarm[type] = 1;						
//					JM_AlarmCount[type] = 0;
//					JM_AlarmTime[type] = udwGetTimetamp();
					/*报警数据直接发布*/
                }
                else{
                    pstAlarmDB->ucAlarmSymbol=false;
										
					if (flAlarmsGradValue)
					{
						if(pstAlarmDB->flAlarmData>=flAlarmUpLimitTmp)
						{
							flAlarmUpflag[type] = pstAlarmDB->flAlarmData - pstAlarmDB->stAlarmParam.flAlarmUpLimit + flAlarmsGradValue;
							if (flAlarmlowflag[type])
							{
							flAlarmlowflag[type] = 0;
							}
						}
						else if(pstAlarmDB->flAlarmData<=flAlarmLowLimitTmp)
						{
							flAlarmlowflag[type] = pstAlarmDB->stAlarmParam.flAlarmLowLimit - pstAlarmDB->flAlarmData + flAlarmsGradValue;
							if (flAlarmUpflag[type])
							{
							flAlarmUpflag[type] = 0;
							}
						}
						pstAlarmDB->ucAlarmLastCount = 0;//预警情况计数维持
					}
					else
					{
						pstAlarmDB->ucAlarmLastCount --;
					}
                }
            }
        }
        else{//正常情况
            pstAlarmDB->ucAlarmStopCount++;
            pstAlarmDB->ucAlarmStartCount=0;//预警情况计数清零
            pstAlarmDB->ucAlarmLastCount=0;//预警发送情况计数清零
            if(pstAlarmDB->ucAlarmStopCount<pstAlarmDB->ucAlarmStopLimit)
            {//在允许的次数内，还继续预警
                pstAlarmDB->ucAlarmSymbol=true;
            }else{//预警解除
                pstAlarmDB->ucAlarmSymbol=false;
                pstAlarmDB->ucAlarmStopCount--;//预警情况计数维持
            }
        }
    }

	if (JM_Alarm[type] == 1)
	{
		if (pstAlarmDB->stAlarmParam.ucAlarmsGradNum == 0||pstAlarmDB->stAlarmParam.ucAlarmsGradInterval == 0)
		{
			JM_Alarm[type] = 0;
		}
		else
		{
//			if ((udwGetTimetamp()-JM_AlarmTime[type])>=(pstAlarmDB->stAlarmParam.ucAlarmsGradInterval*60))
//			{
//				JM_AlarmTime[type] = udwGetTimetamp();
//				ucSendType=1;
//				JM_AlarmCount[type] ++;
//				if (JM_AlarmCount[type] >= pstAlarmDB->stAlarmParam.ucAlarmsGradNum)
//				{
//					JM_AlarmCount[type] = 0;
//					JM_Alarm[type] = 0;
//				}
//			}
		}
	}
}

/*获取报警信息*/
void vGetAlarmInfo(uint8_t ucAlarmIndex, ALARM_DB* pstAlarmDB)
{
    memcpy(pstAlarmDB,&sg_stAlarmDB[ucAlarmIndex],sizeof(ALARM_DB));
}

/*告警发送次数统计*/
void vAlarmCount(uint8_t ucAlarmIndex)
{
	sg_stAlarmDB[ucAlarmIndex].ucAlarmLastCount++;
}

/*读取是否存在报警信息*/
uint8_t ucReadAlarmDB(void)
{
  return !(sg_stAlarmDB[0].ucAlarmSymbol|sg_stAlarmDB[1].ucAlarmSymbol|sg_stAlarmDB[2].ucAlarmSymbol);
}

