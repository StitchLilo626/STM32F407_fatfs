/******************************************************************************
* Copyright (C), 2018-2022 
* All rights reserved 
*
* File name: acc.c
* Description: 加速度模块
*		(1)采集加速度计原始数据
*		(2)计算加速度
*		(3)更新加速度实时数据
*
* Version: 
* Author: 
* Creating Date: 2018.08.27 
*
* History: 	        
*			              
******************************************************************************/
#include "acc.h" 
#include "db.h"
#include "math.h"
#include "angleXYZ.h" 
#include "adxl355.h"
#include "accelerometer.h"
//#include "ResolForGNSS.h"

/*数据计算记录*/
typedef struct	
{
	float flAngleHisData[ANGLE_HIS_DATA_NUM];
    uint8_t ucAngleHisDataCount;
}HIS_DATA;
//typedef struct	
//{
//	float flDirectionData[Direction_HIS_DATA_NUM];
//    uint8_t ucDirectionDataCount;
//}DIR_DATA;
//static DIR_DATA sg_stDirectionData;	//倾向实时数据

static HIS_DATA sg_stAngleHisData;	//倾角实时数据
//static uint8_t ucSoftwareFilterTimerS=0;//软件滤波温度获取调度计数器更新
static float flSoftwareFilterTemp=0;//软件滤波温度值暂存
static FL_ACC stAngleAcc={0.0,0.0,0.0}; //实时加速度值
static float flComputeAngle(FL_ACC *pstACC,FL_ACC *pstStandardACC);
//static float flComputeflDirection(FL_ACC *pstACC,FL_ACC *pstStandardACC);
static void vGetInstantMaxAcc(DW_ACC* pstwAcc,SYS_PARAM* pstSysParam,float *pflMaxAccG);
static void vGetInstantMax3Acc(DW_ACC* pstwAcc,SYS_PARAM* pstSysParam,FL_ACC* flAccResult);
static float flComputeAngle(FL_ACC *pstACC,FL_ACC *pstStandardACC);
static void vTempRange(FL_ACC* stflAccAverLSB,SYS_PARAM* stSysParam);
#define PI 3.14159265358979323846
//static float flComputeflDirection(FL_COMPASS *pstCompass,FL_ACC *pstACC,FL_ACC *pstStandardACC);
static float flComputeflDirection_O(FL_ACC *pstACC,FL_ACC *pstStandardACC);
/******************************************************************************
* Function: vAccMgr
* Description: 加速度管理
*       
* Input: null		
* Output: null
*
* Author: 王新亮
* Create Date: 2016.08.25
* 
* History: 
*		
******************************************************************************/
void vInitAccMgr(void)
{
	memset(&sg_stAngleHisData,0,sizeof(HIS_DATA));
}

/******************************************************************************
* Function: vInitstAngleAcc
* Description: 3?ê??ˉêμê±?ó?ù?è￡???êy?Y′?è?êy?Y?a
*       
* Input: null		
* Output: null
*
* Author: sgc
* Create Date: 2020.11.1
* 
* History: 
*		
******************************************************************************/
void vInitstAngleAcc(void)
{
	DW_ACC stdwAcc0[ADXL355_SAMPLE_NUM],stdwAcc;
	FL_ACC stflAcc,stflmgAcc;
	uint8_t i;
	
	vTakeAccADXL355(stdwAcc0);
	
	for(i=0;i<ADXL355_SAMPLE_NUM;i++)
	{
		stdwAcc.dwAccX += stdwAcc0[i].dwAccX;
		stdwAcc.dwAccY += stdwAcc0[i].dwAccY;	
		stdwAcc.dwAccZ += stdwAcc0[i].dwAccZ;		
	}

	stflAcc.flAccX = stdwAcc.dwAccX/ADXL355_SAMPLE_NUM;
	stflAcc.flAccY = stdwAcc.dwAccY/ADXL355_SAMPLE_NUM;	
	stflAcc.flAccZ = stdwAcc.dwAccZ/ADXL355_SAMPLE_NUM;	
	vAccLSBToMg(&stflAcc,&stflmgAcc);
	/*将实际的加速度数据更新到实时数据库*/
	wWriteRTD(DB_INDEX_RTD_FLACC, &stflmgAcc);
	
}



/******************************************************************************
* Function: vAccMgr
* Description: 加速度管理
*       
* Input: null		
* Output: null
*
* Author: 王新亮
* Create Date: 2016.08.25
* 
* History: 
*		
******************************************************************************/
void vAccMgr(uint8_t ucSign)
{
	uint8_t i;
	DW_ACC stdwAcc[ADXL355_SAMPLE_NUM];
	if(ucSign)// 如果是振动录波，则采集IIS328DQ
	{
		// /*采集加速度*/
		// vTakeAcc(stdwAcc);
		// /*判断加速度计数据是否异常*/
		// for(i=0;i<IIS328DQ_SAMPLE_NUM;i++)
		// {
		// 	/*只要能读出数据就可以*/
		// 	if((stdwAcc[i].dwAccX|stdwAcc[i].dwAccY|stdwAcc[i].dwAccZ)!=0) 
		// 		break;
		// }
		// if(i<IIS328DQ_SAMPLE_NUM)
		// {
		// 	/*更新数据库*/
		// 	wWriteRTD(DB_INDEX_RTD_WACC, stdwAcc);
		// }
		// else
		// {
		// 	wInitAccelerometer();
		// }	
	}   
	else       // 如果不存在振动录波，则采集ADXL355
	{		
		vTakeAccADXL355(stdwAcc);
		for(i=0;i<ADXL355_SAMPLE_NUM;i++)
		{
			/*只要能读出数据就可以*/
			if((stdwAcc[i].dwAccX|stdwAcc[i].dwAccY|stdwAcc[i].dwAccZ)!=0) 
				break;
		}
		if(i<ADXL355_SAMPLE_NUM)
		{
			/*更新数据库*/
			wWriteRTD(DB_INDEX_RTD_WACC, stdwAcc);
		}
		else
		{
			wInitAccelerometer();
		}		
	}
}
/******************************************************************************
* Function: vMaxAccMgr
* Description: 根据瞬时加速度更新历史最大加速度
*       
* Input: null	
* Output: null
*
* Author: 王志强
* Create Date: 2016.12.13
*     update ：2019.7.8   sgc   增加3轴冲击加速度
* 
* History: 
*		
******************************************************************************/
void vMaxAccMgr(void)
{
    float flMaxAccG,flMaxAccInstantG;
    FL_ACC fl3MaxAccG,fl3MaxAccInstantG;
    /*获取数据库数据*/
    wReadRTD(DB_INDEX_RTD_MAX_ACC_G,&flMaxAccG);
    wReadRTD(DB_INDEX_RTD_MAX_ACC_INSTANT_G,&flMaxAccInstantG);
    
    /*加速度数据对比*/
    flMaxAccG=flMaxAccInstantG>flMaxAccG?flMaxAccInstantG:flMaxAccG;
    
    /*清掉瞬时加速度*/
    flMaxAccInstantG=0;
    
    /*更新最大加速度*/
    wWriteRTD(DB_INDEX_RTD_MAX_ACC_G,&flMaxAccG);
    wWriteRTD(DB_INDEX_RTD_MAX_ACC_INSTANT_G,&flMaxAccInstantG);
	
	
    /*3轴获取数据库数据*/
    wReadRTD(DB_INDEX_RTD_MAX_3ACC_G,&fl3MaxAccG);
    wReadRTD(DB_INDEX_RTD_MAX_3ACC_INSTANT_G,&fl3MaxAccInstantG);
    
    /*3轴加速度数据对比*/
    fl3MaxAccG.flAccX=fl3MaxAccInstantG.flAccX>fl3MaxAccG.flAccX?fl3MaxAccInstantG.flAccX:fl3MaxAccG.flAccX;
    fl3MaxAccG.flAccY=fl3MaxAccInstantG.flAccY>fl3MaxAccG.flAccY?fl3MaxAccInstantG.flAccY:fl3MaxAccG.flAccY;
    fl3MaxAccG.flAccZ=fl3MaxAccInstantG.flAccZ>fl3MaxAccG.flAccZ?fl3MaxAccInstantG.flAccZ:fl3MaxAccG.flAccZ;    
    
		/*3轴清掉瞬时加速度*/
    memset(&fl3MaxAccInstantG,0,sizeof(FL_ACC));
		
    /*3轴更新最大加速度*/
    wWriteRTD(DB_INDEX_RTD_MAX_3ACC_G,&fl3MaxAccG);
    wWriteRTD(DB_INDEX_RTD_MAX_3ACC_INSTANT_G,&fl3MaxAccInstantG);	

}

/******************************************************************************
* Function: vInstantMaxAccMgr
* Description: 获取最大瞬时加速度
*       
* Input: pstSysParam 参数指针	
* Output: null
*
* Author: 王志强
* Create Date: 2016.12.13
* 
* History: 
*		
******************************************************************************/
void vInstantMaxAccMgr(void)
{
	DW_ACC stwAcc[IIS328DQ_SAMPLE_NUM];
	float flMaxAccInstantG,flOldMaxAccInstantG;
	FL_ACC  fl3MaxAccInstantG;

	/*获取数据库里的原始数据*/
	wReadRTD(DB_INDEX_RTD_WACC,stwAcc);
	/*计算出最大瞬时加速度*/
	vGetInstantMaxAcc(stwAcc,&sg_stSysParam,&flMaxAccInstantG);
	/*与对比更新旧数据*/
	wReadRTD(DB_INDEX_RTD_MAX_ACC_INSTANT_G,&flOldMaxAccInstantG);
	if(flMaxAccInstantG>flOldMaxAccInstantG)
	{
		wWriteRTD(DB_INDEX_RTD_MAX_ACC_INSTANT_G,&flMaxAccInstantG);
	}
	/*3轴计算出最大瞬时加速度*/		
	vGetInstantMax3Acc(stwAcc,&sg_stSysParam,&fl3MaxAccInstantG);
	///*3轴与对比更新旧数据*/
	//wReadRTD(DB_INDEX_RTD_MAX_3ACC_INSTANT_G,&fl3OldMaxAccInstantG);
	if(flMaxAccInstantG>flOldMaxAccInstantG)//合方向冲击加速度大于原先值，则3轴向的冲击加速度一同更新
	{
		wWriteRTD(DB_INDEX_RTD_MAX_3ACC_INSTANT_G,&fl3MaxAccInstantG);
	}	
}

/******************************************************************************
* Function: vGetInstantMaxAcc
* Description: 根据加速度原始数据获取最大瞬时加速度
*       
* Input: pstSysParam 参数指针	
* Output: null
*
* Author: 王志强
* Create Date: 2016.12.13
* upDate:2020.03.23   sgc
* History: 
*		
******************************************************************************/
static void vGetInstantMaxAcc(DW_ACC* pstwAcc,SYS_PARAM* pstSysParam,float *pflMaxAccG)
{
	uint8_t i;
	float flAccResult,flAccTmp;
	FL_ACC fl_acc,flAccR;

	flAccResult=0;
	for (i=0; i<IIS328DQ_SAMPLE_NUM; i++)
	{
		fl_acc.flAccX = pstwAcc[i].dwAccX;
		fl_acc.flAccY = pstwAcc[i].dwAccY;			
		fl_acc.flAccZ = pstwAcc[i].dwAccZ;	
		/*将加速度原始实时数据转化成实际数据*/
		vAccLSBToMg(&fl_acc,&flAccR);

		flAccR.flAccX -= pstSysParam->stAngleStandardAccMg.flAccX;
		flAccR.flAccY -= pstSysParam->stAngleStandardAccMg.flAccY;
		flAccR.flAccZ -= pstSysParam->stAngleStandardAccMg.flAccZ;			

		flAccTmp =flAccR.flAccX*flAccR.flAccX
		+flAccR.flAccY*flAccR.flAccY
		+flAccR.flAccZ*flAccR.flAccZ;
		flAccResult=flAccResult<flAccTmp?flAccTmp:flAccResult;
	}    
	flAccResult=sqrt(flAccResult)/1000;
	*pflMaxAccG = flAccResult;   
}



/******************************************************************************
* Function: vGetInstantMax3Acc
* Description: 根据加速度原始数据获取三轴加速度冲击增量
*       
* Input: pstSysParam 参数指针	
* Output: null
*
* Author: SGC
* Create Date: 2019.7.8
* 
* History: 
*		
******************************************************************************/
static void vGetInstantMax3Acc(DW_ACC* pstwAcc,SYS_PARAM* pstSysParam,FL_ACC* flAccResult)
{
	uint8_t i;
    DW_ACC wAccResult;
   	FL_ACC stflAccAverLSB;
	
    wAccResult.dwAccX=0;
    wAccResult.dwAccY=0;
    wAccResult.dwAccZ=0;	
	
    for (i=0; i<IIS328DQ_SAMPLE_NUM; i++)
    {
			wAccResult.dwAccX=wAccResult.dwAccX<pstwAcc[i].dwAccX?pstwAcc[i].dwAccX:wAccResult.dwAccX;
			wAccResult.dwAccY=wAccResult.dwAccY<pstwAcc[i].dwAccY?pstwAcc[i].dwAccY:wAccResult.dwAccY;
			wAccResult.dwAccZ=wAccResult.dwAccZ<pstwAcc[i].dwAccZ?pstwAcc[i].dwAccZ:wAccResult.dwAccZ;
    }
		stflAccAverLSB.flAccX = wAccResult.dwAccX;
		stflAccAverLSB.flAccY = wAccResult.dwAccY;		
		stflAccAverLSB.flAccZ = wAccResult.dwAccZ;		
		   /*将加速度原始实时数据转化成实际数据*/
    vAccLSBToMg(&stflAccAverLSB,flAccResult); 
		flAccResult[0].flAccX = (flAccResult[0].flAccX- pstSysParam->stAngleStandardAccMg.flAccX)/1000;
		flAccResult[0].flAccY = (flAccResult[0].flAccY- pstSysParam->stAngleStandardAccMg.flAccY)/1000;
		flAccResult[0].flAccZ = (flAccResult[0].flAccZ - pstSysParam->stAngleStandardAccMg.flAccZ)/1000;	
		
	}


/******************************************************************************
* Function: vAngleMgr
* Description: 角度计算管理
*       
* Input: null		
* Output: null
*
* Author: sgc
* Create Date: 2017.01.25
* 
* History: 
*		
******************************************************************************/
uint8_t vAccAngleAddMgr(void)
{
    uint8_t i,ucMaxAccIndex,ucMinAccIndex;
    DW_ACC stwAcc[ADXL355_SAMPLE_NUM];
    int32_t dwMaxAccLSB,dwMinAccLSB,dwAccTmpLSB,dwAccX,dwAccY,dwAccZ;
    FL_ACC  stMaxAccIndex,stflAccAverLSB,stMinAccIndex;
    float flMaxAccIndex,flMinAccIndex;
		static uint8_t ucAngleAccCount=0;
  /*获取加速度原始数据值*/
    wReadRTD(DB_INDEX_RTD_WACC,stwAcc);
  
    /*寻找加速度最大值和最小值序号*/
    dwMaxAccLSB=0;
    dwMinAccLSB=0x7FFFFFFF;
    ucMaxAccIndex=ucMinAccIndex=0;
    for(i=0;i<ADXL355_SAMPLE_NUM;i++)
    {
        dwAccX=stwAcc[i].dwAccX>>8;
        dwAccY=stwAcc[i].dwAccY>>8;
        dwAccZ=stwAcc[i].dwAccZ>>8;
        dwAccTmpLSB=dwAccX*dwAccX+dwAccY*dwAccY+dwAccZ*dwAccZ;
        if(dwMaxAccLSB<dwAccTmpLSB)
        {
            dwMaxAccLSB=dwAccTmpLSB;
            ucMaxAccIndex=i;
        }
        if(dwMinAccLSB>dwAccTmpLSB)
        {
            dwMinAccLSB=dwAccTmpLSB;
            ucMinAccIndex=i;
        }
    }
    
     /*滤除振动影响，大于110mg不参与计算*/
     stMaxAccIndex.flAccX = (float)stwAcc[ucMaxAccIndex].dwAccX *(float)ADXL355_MG_GIGIT_FS_2G;
     stMaxAccIndex.flAccY =  (float)stwAcc[ucMaxAccIndex].dwAccY *(float)ADXL355_MG_GIGIT_FS_2G;
     stMaxAccIndex.flAccZ =  (float)stwAcc[ucMaxAccIndex].dwAccZ *(float)ADXL355_MG_GIGIT_FS_2G;
     
     stMinAccIndex.flAccX = (float)stwAcc[ucMinAccIndex].dwAccX *(float)ADXL355_MG_GIGIT_FS_2G;
     stMinAccIndex.flAccY =  (float)stwAcc[ucMinAccIndex].dwAccY *(float)ADXL355_MG_GIGIT_FS_2G;
     stMinAccIndex.flAccZ =  (float)stwAcc[ucMinAccIndex].dwAccZ *(float)ADXL355_MG_GIGIT_FS_2G;    
     
     flMaxAccIndex = sqrt(stMaxAccIndex.flAccX*stMaxAccIndex.flAccX+stMaxAccIndex.flAccY*stMaxAccIndex.flAccY+stMaxAccIndex.flAccZ*stMaxAccIndex.flAccZ);
     flMinAccIndex = sqrt(stMinAccIndex.flAccX*stMinAccIndex.flAccX+stMinAccIndex.flAccY*stMinAccIndex.flAccY+stMinAccIndex.flAccZ*stMinAccIndex.flAccZ); 
   
     if((flMaxAccIndex-flMinAccIndex) < (float)110.0 )//当采样数据最大差值小于110mg时，计算倾角
		 {     
			 ucAngleAccCount++;
        /*去掉一个最大值，一个最小值*/
      memset(&stwAcc[ucMaxAccIndex],0,sizeof(DW_ACC));
      memset(&stwAcc[ucMinAccIndex],0,sizeof(DW_ACC));
      
      /*求加速度分量平均值*/
      stflAccAverLSB.flAccX=stwAcc[0].dwAccX;
      stflAccAverLSB.flAccY=stwAcc[0].dwAccY;
      stflAccAverLSB.flAccZ=stwAcc[0].dwAccZ;
      for(i=1;i<ADXL355_SAMPLE_NUM;i++)
      {
        
          stflAccAverLSB.flAccX+=stwAcc[i].dwAccX;
          stflAccAverLSB.flAccY+=stwAcc[i].dwAccY;
          stflAccAverLSB.flAccZ+=stwAcc[i].dwAccZ;
      }
      
      if(ucMaxAccIndex == ucMinAccIndex)
      {
        stflAccAverLSB.flAccX/=ADXL355_SAMPLE_NUM-1;
        stflAccAverLSB.flAccY/=ADXL355_SAMPLE_NUM-1;
        stflAccAverLSB.flAccZ/=ADXL355_SAMPLE_NUM-1;		  
      }
      else 
      {
        stflAccAverLSB.flAccX/=ADXL355_SAMPLE_NUM-2;
        stflAccAverLSB.flAccY/=ADXL355_SAMPLE_NUM-2;
        stflAccAverLSB.flAccZ/=ADXL355_SAMPLE_NUM-2;		 		  
      }
      
       stAngleAcc.flAccX += stflAccAverLSB.flAccX;
       stAngleAcc.flAccY += stflAccAverLSB.flAccY;      
       stAngleAcc.flAccZ += stflAccAverLSB.flAccZ;

     }
     if(ucAngleAccCount >= ANGLE_SAMPLE_MAX)
     {
			 ucAngleAccCount = 0;
			 return ANGLE_SAMPLE_MAX;
     }
     return ucAngleAccCount;
}

/******************************************************************************
 * Function: vAngleMgr
 * Description: 角度计算管理
 *
 * Input: null
 * Output: null
 *
 * Author: sgc
 * Create Date: 2017.01.25
 *
 * History:
 *
 ******************************************************************************/
#if 1
void vAngleMgr(void)
{
  float flAngle, flDirection;
//  DW_ACC stwAcc[ADXL355_SAMPLE_NUM];
//  uint8_t i, ucMaxAccIndex, ucMinAccIndex, ucAverTimesNum;
  uint8_t i , ucAverTimesNum;
	uint8_t ucAngleAccCount=0;
  FL_ACC stAngleStandardAccMg,  stflAccAverMg;
//  int32_t dwMaxAccLSB, dwMinAccLSB, dwAccTmpLSB, dwAccX, dwAccY, dwAccZ;
  FL_ANGLE stfl3SixAngle;

  /*获取参数*/
  ucAverTimesNum = sg_stSysParam.ucAngleAverTimesNum > ANGLE_HIS_DATA_NUM ? ANGLE_HIS_DATA_NUM : sg_stSysParam.ucAngleAverTimesNum;
  memcpy(&stAngleStandardAccMg, &sg_stSysParam.stAngleStandardAccMg, sizeof(FL_ACC));
	ucAngleAccCount = vAccAngleAddMgr();

	if(ucAngleAccCount >= ANGLE_SAMPLE_MAX)
	{
		/*加速度数据取平均*/
		 stAngleAcc.flAccX /= ucAngleAccCount;
		 stAngleAcc.flAccY /= ucAngleAccCount;    
		 stAngleAcc.flAccZ /= ucAngleAccCount;  

	  /*************************/
//	  /*获取温度实时数据时间调度更新*/
//	  ucSoftwareFilterTimerS++;
//	  if (ucSoftwareFilterTimerS >= sg_stSysParam.stSoftwareFilter.ucSFStandardNum)
//	  {
//	    ucSoftwareFilterTimerS = 0;
//	  }

	  /*获取温度实时数据值*/
//	  if (ucSoftwareFilterTimerS == 1)
	  {
	    flSoftwareFilterTemp = flTakeTMPADXL355();
	    wWriteRTD(DB_INDEX_RTD_TEMP, &flSoftwareFilterTemp); // 更新实时数据库
	  }

	  /*增加受温度变化软件滤波*/
	  /*受温度变化软件滤波*/
	  vTempRange(&stAngleAcc, &sg_stSysParam);
	  /*************************/

	  /*将加速度原始实时数据转化成实际数据*/
	  vAccLSBToMg(&stAngleAcc, &stflAccAverMg);

	  /*将实际的加速度数据更新到实时数据库*/
	  wWriteRTD(DB_INDEX_RTD_FLACC, &stflAccAverMg);

	  /*计算最新倾角值*/
	  flAngle = flComputeAngle(&stflAccAverMg, &stAngleStandardAccMg);

	  /*取平均值*/
	  if (ucAverTimesNum > 0)
	  {
	    if (flAngle - sg_stAngleHisData.flAngleHisData[ucAverTimesNum - 1] < 10 &&
	        sg_stAngleHisData.flAngleHisData[ucAverTimesNum - 1] - flAngle < 10)
	    {
	      for (i = 0; i < ucAverTimesNum; i++)
	      {
	        flAngle += sg_stAngleHisData.flAngleHisData[i];
	      }
	      memcpy(&sg_stAngleHisData.flAngleHisData[0], &sg_stAngleHisData.flAngleHisData[1], (ucAverTimesNum - 1) * sizeof(float));
	      flAngle /= ((sg_stAngleHisData.ucAngleHisDataCount > ucAverTimesNum ? ucAverTimesNum : sg_stAngleHisData.ucAngleHisDataCount++) + 1);
	      if (isnan(flAngle))
	      {
	        memset(&sg_stAngleHisData, 0, sizeof(HIS_DATA));
	        flAngle = 0;
	      }
	      else
	      {
	        sg_stAngleHisData.flAngleHisData[ucAverTimesNum - 1] = flAngle;
	      }
	    }
	    else
	    {
	      for (i = ucAverTimesNum - sg_stAngleHisData.ucAngleHisDataCount; i < ucAverTimesNum; i++)
	      {
	        sg_stAngleHisData.flAngleHisData[i] = flAngle;
	      }
	    }
	  }

	  wWriteRTD(DB_INDEX_RTD_ANGLE, &flAngle);
	  
  /*计算三轴倾角值并存库*/
  ucGetAngleXYZ(stAngleStandardAccMg, stflAccAverMg, &stfl3SixAngle);
  wWriteRTD(DB_INDEX_RTD_3ANGLE, &stfl3SixAngle);

  /*计算未加电子罗盘的倾向值*/
  flDirection = flComputeflDirection_O(&stflAccAverMg, &stAngleStandardAccMg); //
  wWriteRTD(DB_INDEX_RTD_DIRECTION_O, &flDirection);
	/*参数数据复位*/
	 memset(&stAngleAcc,0,sizeof(FL_ACC));
	}
}
#else
void vAngleMgr(void)
{
	float flAngle,flDirection;
	DW_ACC stwAcc[ADXL355_SAMPLE_NUM];
	uint8_t i,ucMaxAccIndex,ucMinAccIndex,ucAverTimesNum;
	FL_ACC stAngleStandardAccMg,stflAccAverLSB,stflAccAverMg;
	int32_t dwMaxAccLSB,dwMinAccLSB,dwAccTmpLSB,dwAccX,dwAccY,dwAccZ;
	FL_ANGLE stfl3SixAngle;	  
    
    /*获取加速度原始数据值*/
    wReadRTD(DB_INDEX_RTD_WACC,stwAcc);
    
    /*获取参数*/
    ucAverTimesNum=sg_stSysParam.ucAngleAverTimesNum>ANGLE_HIS_DATA_NUM?ANGLE_HIS_DATA_NUM:sg_stSysParam.ucAngleAverTimesNum;
    memcpy(&stAngleStandardAccMg, &sg_stSysParam.stAngleStandardAccMg,sizeof(FL_ACC));
    
    /*寻找加速度最大值和最小值序号*/
    dwMaxAccLSB=0;
    dwMinAccLSB=0x7FFFFFFF;
    ucMaxAccIndex=ucMinAccIndex=0;
    for(i=0;i<ADXL355_SAMPLE_NUM;i++)
    {
		dwAccX=stwAcc[i].dwAccX;
		dwAccY=stwAcc[i].dwAccY;
		dwAccZ=stwAcc[i].dwAccZ;			
		dwAccTmpLSB=dwAccX*dwAccX+dwAccY*dwAccY+dwAccZ*dwAccZ;
		if(dwMaxAccLSB<dwAccTmpLSB)
		{
			dwMaxAccLSB=dwAccTmpLSB;
			ucMaxAccIndex=i;
		}
		if(dwMinAccLSB>dwAccTmpLSB)
		{
			dwMinAccLSB=dwAccTmpLSB;
			ucMinAccIndex=i;
		}
    }
    
    /*去掉一个最大值一个最小值*/
    memset(&stwAcc[ucMaxAccIndex],0,sizeof(DW_ACC));
    memset(&stwAcc[ucMinAccIndex],0,sizeof(DW_ACC));
    
    /*求加速度分向量的平均值*/
    stflAccAverLSB.flAccX=stwAcc[0].dwAccX;
    stflAccAverLSB.flAccY=stwAcc[0].dwAccY;
    stflAccAverLSB.flAccZ=stwAcc[0].dwAccZ;
	for(i=1;i<ADXL355_SAMPLE_NUM;i++)
	{
		stflAccAverLSB.flAccX+=stwAcc[i].dwAccX;
		stflAccAverLSB.flAccY+=stwAcc[i].dwAccY;
		stflAccAverLSB.flAccZ+=stwAcc[i].dwAccZ;
	}
	if(ucMinAccIndex==ucMaxAccIndex)
	{
		stflAccAverLSB.flAccX/=ADXL355_SAMPLE_NUM-1;
		stflAccAverLSB.flAccY/=ADXL355_SAMPLE_NUM-1;
		stflAccAverLSB.flAccZ/=ADXL355_SAMPLE_NUM-1;
	}
	else 
	{
		stflAccAverLSB.flAccX/=ADXL355_SAMPLE_NUM-2;
		stflAccAverLSB.flAccY/=ADXL355_SAMPLE_NUM-2;
		stflAccAverLSB.flAccZ/=ADXL355_SAMPLE_NUM-2;  
	}
    
      /*************************/ 
    /*获取温度实时数据时间调度更新*/
    ucSoftwareFilterTimerS++;
    if(ucSoftwareFilterTimerS>=sg_stSysParam.stSoftwareFilter.ucSFStandardNum){ucSoftwareFilterTimerS=0;}
  
    /*获取温度实时数据值*/
    if(ucSoftwareFilterTimerS==1)
    {
      flSoftwareFilterTemp=flTakeTMPADXL355();
      wWriteRTD(DB_INDEX_RTD_TEMP, &flSoftwareFilterTemp);//更新实时数据库
    }
   
    /*增加受温度变化软件滤波*/
    /*受温度变化软件滤波*/
    vTempRange(&stflAccAverLSB,&sg_stSysParam);
      /*************************/
    
    /*将加速度原始实时数据转化成实际数据*/
    vAccLSBToMg(&stflAccAverLSB,&stflAccAverMg); 
    
    /*将实际的加速度数据更新到实时数据库*/
    wWriteRTD(DB_INDEX_RTD_FLACC, &stflAccAverMg);
    
    /*计算最新倾角值*/
    flAngle=flComputeAngle(&stflAccAverMg,&stAngleStandardAccMg);
    
    /*取平均值*/
    if(ucAverTimesNum>0)
    {
	  	if(flAngle-sg_stAngleHisData.flAngleHisData[ucAverTimesNum-1]<10&&
		   sg_stAngleHisData.flAngleHisData[ucAverTimesNum-1]-flAngle<10)
		{
			for(i=0;i<ucAverTimesNum;i++)
			{
				flAngle+=sg_stAngleHisData.flAngleHisData[i];
			}
			memcpy(&sg_stAngleHisData.flAngleHisData[0],&sg_stAngleHisData.flAngleHisData[1],(ucAverTimesNum-1)*sizeof(float));
			flAngle/=((sg_stAngleHisData.ucAngleHisDataCount>ucAverTimesNum?ucAverTimesNum:sg_stAngleHisData.ucAngleHisDataCount++)+1);    
			if(isnan(flAngle))
			{
				memset(&sg_stAngleHisData,0,sizeof(HIS_DATA));
				flAngle=0;
			}else{
				sg_stAngleHisData.flAngleHisData[ucAverTimesNum-1]=flAngle;  
			}
		}
		else
		{			
			for(i=ucAverTimesNum-sg_stAngleHisData.ucAngleHisDataCount;i<ucAverTimesNum;i++)
			{
				sg_stAngleHisData.flAngleHisData[i]=flAngle;
			}
		}
    }
    
    wWriteRTD(DB_INDEX_RTD_ANGLE,&flAngle);

	/*计算三轴倾角值并存库*/
	ucGetAngleXYZ(stAngleStandardAccMg,stflAccAverMg,&stfl3SixAngle);
	wWriteRTD(DB_INDEX_RTD_3ANGLE,&stfl3SixAngle); 	

	/*计算未加电子罗盘的倾向值*/
	flDirection = flComputeflDirection_O(&stflAccAverMg,&stAngleStandardAccMg);//
	wWriteRTD(DB_INDEX_RTD_DIRECTION_O,&flDirection); 

}
#endif
/******************************************************************************
* Function: flComputeAngle
* Description: 计算倾角
*       
* Input: null		
* Output: null
*
* Author: sgc
* Create Date: 2017.01.25
* 
* History: 
*		
******************************************************************************/
static float flComputeAngle(FL_ACC *pstACC,FL_ACC *pstStandardACC)
{
    float a,b,c,d,e;
    
    a=pstACC->flAccX*pstACC->flAccX+pstACC->flAccY*pstACC->flAccY+pstACC->flAccZ*pstACC->flAccZ;
    b=pstStandardACC->flAccX*pstStandardACC->flAccX+pstStandardACC->flAccY*pstStandardACC->flAccY+pstStandardACC->flAccZ*pstStandardACC->flAccZ;
    c=a*b;
	c=sqrt(c);
	if(isnan(c))
	{
	  	c=0;
	}
    d=pstACC->flAccX*pstStandardACC->flAccX+pstACC->flAccY*pstStandardACC->flAccY+pstACC->flAccZ*pstStandardACC->flAccZ;
    if(c!=0) e=d/c;
    else e=1;
    e=acos(e)*180/3.14;
    
	if(isnan(e)) 
	  return 0;
    else 
	  return e;
}

static float flComputeflDirection_O(FL_ACC *pstACC,FL_ACC *pstStandardACC)
{
    float x,y,r;
    
    x=pstACC->flAccX-pstStandardACC->flAccX;
    y=pstACC->flAccY-pstStandardACC->flAccY;
    r=sqrt(x*x+y*y);
    if(x==0&&y==0)
    {
        return 0;
    }else if(x>0&&y==0){
        return 0;
    }else if(x>0&&y>0){
        return acos(x/r)*180/3.14;
    }else if(x==0&&y>0){
        return 90;
    }else if(x<0&&y>0){
        return 180-acos(-x/r)*180/3.14;
    }else if(x<0&&y==0){
        return 180;
    }else if(x<0&&y<0){
        return 180+acos(-x/r)*180/3.14;
    }else if(x==0&&y<0){
        return 270;
    }else if(x>0&&y<0){
        return 360-acos(x/r)*180/3.14;
    }    
    return 0;
}
/******************************************************************************
* Function: flComputeAngle
* Description: 计算倾向
*       
* Input: null		
* Output: null
*
* Author: sgc
* Create Date: 2017.01.25
* 
* History: 
*		
******************************************************************************/
//static float flComputeflDirection(FL_COMPASS *pstCompass,FL_ACC *pstACC,FL_ACC *pstStandardACC)
//{
//  float flDirection;
//	float l1 = sqrt(pstStandardACC->flAccX * pstStandardACC->flAccX + 
//		                 pstStandardACC->flAccY * pstStandardACC->flAccY + 
//	                       pstStandardACC->flAccZ * pstStandardACC->flAccZ);
//	float l2 = sqrt(pstACC->flAccX * pstACC->flAccX + pstACC->flAccY * pstACC->flAccY + pstACC->flAccZ * pstACC->flAccZ);
//	float c = sqrt(pstCompass->flCompassX * pstCompass->flCompassX + 
//		                 pstCompass->flCompassY  * pstCompass->flCompassY +
//	                        pstCompass->flCompassZ * pstCompass->flCompassZ);
//	if (l1 < 1300 && l1 > 750 && l2 < 1300 && l2 > 750 && c < 1000 && c > 200) {
//	}
//	else {
//		return 999;
//	}

//	//电子罗盘坐标系与加速度坐标系统一，右手坐标系，x轴与加速度x轴一致，z轴竖直向下
//	float compx = pstCompass->flCompassX, compy = pstCompass->flCompassY, compz = pstCompass->flCompassZ;
//	float accx1 = pstStandardACC->flAccY, accy1 = pstStandardACC->flAccX, accz1 = pstStandardACC->flAccZ;
//	float accx = pstACC->flAccY, accy = pstACC->flAccX, accz = pstACC->flAccZ;

//	float temp;
//	if (fabs(accz1) < fabs(accy1)) {
//		temp = accz1;
//		accz1 = accy1;
//		accy1 = -temp;

//		temp = accz;
//		accz = accy;
//		accy = -temp;

//		temp = compz;
//		compz = compy;
//		compy = -temp;
//	}

//	compy = compy * accz / fabs(accz), compz = compz * accz / fabs(accz);
//	accy1 = accy1 * accz1 / fabs(accz1), accz1 = accz1 * accz1 / fabs(accz1);
//	accy = accy * accz / fabs(accz), accz = accz * accz / fabs(accz);
//	//加速度计计算俯仰角pitch和翻滚角roll
//	float pitch = atan2(-accx, sqrt(accy * accy + accz * accz));
//	float roll = atan2(accy, sqrt(accz * accz + accx * accx));
//	//电子罗盘非水平状态校正
//	float hx = compx * cos(pitch) + compz * sin(pitch);
//	float hy = compy * cos(roll) + compx * sin(roll) * sin(pitch) - compz * cos(pitch) * sin(roll);

//	//x轴绝对方位角
//	float xita = -atan2(hy, hx) + PI;

//	flDirection = (xita + atan2(accy - accy1, accx - accx1))*180/PI;
//	if(flDirection>360)
//  {
//	  flDirection-=360;
//	}
//	else if(flDirection>-360&&flDirection<0)
//		{
//	   flDirection+=360;	  
//	  }
//		else if(flDirection<-360)
//       {
//         flDirection+=720;	 		  
//		   }
//			 
//	return flDirection;
//}



/******************************************************************************
* Function: flComputeAngle
* Description: 初始化原始加速度数据（倾角初始化）
*       
* Input: null		
* Output: null
*
* Author: sgc
* Create Date: 2017.01.25
* 
* History: 
*		
******************************************************************************/
uint8_t ucResetXYZStandard(void)
{
    
    FL_ACC stflAccAverMg;
    /*获取数据库里的原始数据*/
    wReadRTD(DB_INDEX_RTD_FLACC, &stflAccAverMg);


    sg_stSysParam.stAngleStandardAccMg.flAccX=stflAccAverMg.flAccX;
    sg_stSysParam.stAngleStandardAccMg.flAccY=stflAccAverMg.flAccY;
    sg_stSysParam.stAngleStandardAccMg.flAccZ=stflAccAverMg.flAccZ;

  /*倾角平均数清零初始化*/
  memset((void*)&sg_stAngleHisData,0,sizeof(HIS_DATA));
	FLASH->SR|=0xC3FB;
	stm32_flash_erase(PARAM_ADDRESS,PARAM_SIZE);
	FLASH->SR|=0xC3FB;
	stm32_flash_write(PARAM_ADDRESS,(uint8_t *)&sg_stSysParam,sizeof(sg_stSysParam)); 
	return 0;
}
/******************************************************************************
* Function: vTempRange
* Description: 加速度随温度变化软件滤波
*       
* Input: stflAccAverLSB 参数指针	
         stSysParam 参数指针
* Output: null
*
* Author: 孙广存
* Create Date: 2018.04.10
* 
* History: 
*		
******************************************************************************/
static void vTempRange(FL_ACC* stflAccAverLSB,SYS_PARAM* stSysParam)
{
    uint8_t i,ucRealTemp=0,ucReferTemp=0,a=0,b=0;


    for(i=0;i<10;i++) //判断初始温度与当前温度所处温度区间
    {
      if((flSoftwareFilterTemp>=stSysParam->stSoftwareFilter.stKvalue[i].cLowTmp)&&(flSoftwareFilterTemp<stSysParam->stSoftwareFilter.stKvalue[i].cHighTmp))
      {
         ucRealTemp=i;
      }
      
      if((stSysParam->stSoftwareFilter.ucStandardTmp>=stSysParam->stSoftwareFilter.stKvalue[i].cLowTmp)&&(stSysParam->stSoftwareFilter.ucStandardTmp<stSysParam->stSoftwareFilter.stKvalue[i].cHighTmp))
      {
         ucReferTemp=i;
      }
      if((ucRealTemp!=0)&&(ucReferTemp!=0)){break;}
    }
     /*温度滤波计算*/
    if(ucRealTemp>ucReferTemp)
    {
      a = ucReferTemp;
      b = ucRealTemp+1;
      for(i=a;i<b;i++)
      {
        if(i==a)
        { 
          stflAccAverLSB->flAccX-=stSysParam->stSoftwareFilter.stKvalue[i].flAccX_K*(stSysParam->stSoftwareFilter.stKvalue[i].cHighTmp-stSysParam->stSoftwareFilter.ucStandardTmp);
          stflAccAverLSB->flAccY-=stSysParam->stSoftwareFilter.stKvalue[i].flAccY_K*(stSysParam->stSoftwareFilter.stKvalue[i].cHighTmp-stSysParam->stSoftwareFilter.ucStandardTmp);
          stflAccAverLSB->flAccZ-=stSysParam->stSoftwareFilter.stKvalue[i].flAccZ_K*(stSysParam->stSoftwareFilter.stKvalue[i].cHighTmp-stSysParam->stSoftwareFilter.ucStandardTmp);
        }
        else
        {
          if(i==(b-1))
          {
            stflAccAverLSB->flAccX-=stSysParam->stSoftwareFilter.stKvalue[i].flAccX_K*(flSoftwareFilterTemp-stSysParam->stSoftwareFilter.stKvalue[i].cLowTmp);
            stflAccAverLSB->flAccY-=stSysParam->stSoftwareFilter.stKvalue[i].flAccY_K*(flSoftwareFilterTemp-stSysParam->stSoftwareFilter.stKvalue[i].cLowTmp);
            stflAccAverLSB->flAccZ-=stSysParam->stSoftwareFilter.stKvalue[i].flAccZ_K*(flSoftwareFilterTemp-stSysParam->stSoftwareFilter.stKvalue[i].cLowTmp);
          }
          else 
          {
            stflAccAverLSB->flAccX-=stSysParam->stSoftwareFilter.stKvalue[i].flAccX_K*(stSysParam->stSoftwareFilter.stKvalue[i].cHighTmp-stSysParam->stSoftwareFilter.stKvalue[i].cLowTmp);
            stflAccAverLSB->flAccY-=stSysParam->stSoftwareFilter.stKvalue[i].flAccY_K*(stSysParam->stSoftwareFilter.stKvalue[i].cHighTmp-stSysParam->stSoftwareFilter.stKvalue[i].cLowTmp);
            stflAccAverLSB->flAccZ-=stSysParam->stSoftwareFilter.stKvalue[i].flAccZ_K*(stSysParam->stSoftwareFilter.stKvalue[i].cHighTmp-stSysParam->stSoftwareFilter.stKvalue[i].cLowTmp);
          }
        }
      }
    }
    else 
    {
      if(ucRealTemp<ucReferTemp)
      {
        a = ucRealTemp;
        b = ucReferTemp+1;
        for(i=a;i<b;i++)
        {
          if(i==a)
          { 
            stflAccAverLSB->flAccX-=stSysParam->stSoftwareFilter.stKvalue[i].flAccX_K*(flSoftwareFilterTemp-stSysParam->stSoftwareFilter.stKvalue[i].cHighTmp);
            stflAccAverLSB->flAccY-=stSysParam->stSoftwareFilter.stKvalue[i].flAccY_K*(flSoftwareFilterTemp-stSysParam->stSoftwareFilter.stKvalue[i].cHighTmp);
            stflAccAverLSB->flAccZ-=stSysParam->stSoftwareFilter.stKvalue[i].flAccZ_K*(flSoftwareFilterTemp-stSysParam->stSoftwareFilter.stKvalue[i].cHighTmp);
          }
          else
          { 
            if(i==(b-1))
            {
              stflAccAverLSB->flAccX-=stSysParam->stSoftwareFilter.stKvalue[i].flAccX_K*(stSysParam->stSoftwareFilter.stKvalue[i].cLowTmp-stSysParam->stSoftwareFilter.ucStandardTmp);
              stflAccAverLSB->flAccY-=stSysParam->stSoftwareFilter.stKvalue[i].flAccY_K*(stSysParam->stSoftwareFilter.stKvalue[i].cLowTmp-stSysParam->stSoftwareFilter.ucStandardTmp);
              stflAccAverLSB->flAccZ-=stSysParam->stSoftwareFilter.stKvalue[i].flAccZ_K*(stSysParam->stSoftwareFilter.stKvalue[i].cLowTmp-stSysParam->stSoftwareFilter.ucStandardTmp);
            }
            else 
           {
              stflAccAverLSB->flAccX-=stSysParam->stSoftwareFilter.stKvalue[i].flAccX_K*(stSysParam->stSoftwareFilter.stKvalue[i].cLowTmp-stSysParam->stSoftwareFilter.stKvalue[i].cHighTmp);
              stflAccAverLSB->flAccY-=stSysParam->stSoftwareFilter.stKvalue[i].flAccY_K*(stSysParam->stSoftwareFilter.stKvalue[i].cLowTmp-stSysParam->stSoftwareFilter.stKvalue[i].cHighTmp);
              stflAccAverLSB->flAccZ-=stSysParam->stSoftwareFilter.stKvalue[i].flAccZ_K*(stSysParam->stSoftwareFilter.stKvalue[i].cLowTmp-stSysParam->stSoftwareFilter.stKvalue[i].cHighTmp);
           }
          }
        }
      }
      else 
      {
        stflAccAverLSB->flAccX-=stSysParam->stSoftwareFilter.stKvalue[i].flAccX_K*(flSoftwareFilterTemp-stSysParam->stSoftwareFilter.ucStandardTmp);
        stflAccAverLSB->flAccY-=stSysParam->stSoftwareFilter.stKvalue[i].flAccY_K*(flSoftwareFilterTemp-stSysParam->stSoftwareFilter.ucStandardTmp);
        stflAccAverLSB->flAccZ-=stSysParam->stSoftwareFilter.stKvalue[i].flAccZ_K*(flSoftwareFilterTemp-stSysParam->stSoftwareFilter.ucStandardTmp); 
      }
    }
   
}


/******************************************************************************
* Function: vTakeStandardAccMg
* Description: 获取初始加速度数据
*       
* Input: pstflStandardAccMg 参数指针	
* Output: null
*
* Author: 孙广存
* Create Date: 2019.03.10
* 
* History: 
*		
******************************************************************************/
void vTakeStandardAccMg(FL_ACC *pstflStandardAccMg)
{
	memcpy(pstflStandardAccMg, &sg_stSysParam.stAngleStandardAccMg,sizeof(FL_ACC));
}


