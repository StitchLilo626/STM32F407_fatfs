/******************************************************************************
* Copyright (C), 2016-2020
* All rights reserved 
*
* File name: param.c
* Description: 
*      
* Version: V1.00
* Author: 王新亮
* Creating Date: 2016.08.24 
*
* History: 	        
*			              
******************************************************************************/
#include "param.h"
#include "acc.h"
// #include "flash_if.h"

SYS_PARAM sg_stSysParam;


uint16_t crc16(const uint8_t * data, unsigned size) {
    const uint16_t crc_poly = 0x1021;
    const uint16_t init_val = 0x0000;
    uint16_t x = init_val;
    unsigned i, j;

    if (data == NULL)  {
        return 0;
    }

    for (i=0; i<size; ++i) {
        x ^= (uint16_t)data[i] << 8;
        for (j=0; j<8; ++j) {
            x = (x & 0x8000) ? (x<<1) ^ crc_poly : (x<<1);
        }
    }

    return x;
}

uint8_t ucCS(uint8_t *pucDatSrc, uint16_t uwLen)
{
    uint8_t ucCS = 0;
    uint16_t i = 0;

    i = 0;
    ucCS = 0;
    for (i=0; i<uwLen; ++i)
    {
        ucCS += pucDatSrc[i];
    }

    return ucCS;
}
/******************************************************************************
* Function: vInitParam
* Description: 参数初始化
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
uint8_t tmp_buf[1024];
extern void InitWarnParam(void);

void vInitParam(void)
{	
	memset((uint8_t *)&sg_stSysParam, 0, sizeof(sg_stSysParam));
	stm32_flash_read(PARAM_ADDRESS,(uint8_t *)&sg_stSysParam,sizeof(sg_stSysParam));
  if (sg_stSysParam.crc16 != 0xCCDD)
	{
		vDefaultSysParam();
	}	
  InitWarnParam();
}


/******************************************************************************
* Function: vDefaultRunParam
* Description: 系统参数恢复出厂设置
*		
* Input: null
* Output: null
*
* Author: Wang Xinliang
* Create Date: 2015.08.16
* 
* History: 
*		
******************************************************************************/
void vDefaultSysParam(void)
{	
	memset((void *)&sg_stSysParam, 0, sizeof(sg_stSysParam));

	/*出厂默认为流动站*/

	//*****************************************************//
	sg_stSysParam.stSoftwareFilter.stKvalue[0].cLowTmp=-50;
	sg_stSysParam.stSoftwareFilter.stKvalue[0].cHighTmp=-20;
	sg_stSysParam.stSoftwareFilter.stKvalue[0].flAccX_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[0].flAccY_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[0].flAccZ_K=0;

	sg_stSysParam.stSoftwareFilter.stKvalue[1].cLowTmp=-20;
	sg_stSysParam.stSoftwareFilter.stKvalue[1].cHighTmp=-10;
	sg_stSysParam.stSoftwareFilter.stKvalue[1].flAccX_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[1].flAccY_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[1].flAccZ_K=0;

	sg_stSysParam.stSoftwareFilter.stKvalue[2].cLowTmp=-10;
	sg_stSysParam.stSoftwareFilter.stKvalue[2].cHighTmp=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[2].flAccX_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[2].flAccY_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[2].flAccZ_K=0;

	sg_stSysParam.stSoftwareFilter.stKvalue[3].cLowTmp=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[3].cHighTmp=10;
	sg_stSysParam.stSoftwareFilter.stKvalue[3].flAccX_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[3].flAccY_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[3].flAccZ_K=0;

	sg_stSysParam.stSoftwareFilter.stKvalue[4].cLowTmp=10;
	sg_stSysParam.stSoftwareFilter.stKvalue[4].cHighTmp=20;
	sg_stSysParam.stSoftwareFilter.stKvalue[4].flAccX_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[4].flAccY_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[4].flAccZ_K=0;

	sg_stSysParam.stSoftwareFilter.stKvalue[5].cLowTmp=20;
	sg_stSysParam.stSoftwareFilter.stKvalue[5].cHighTmp=30;
	sg_stSysParam.stSoftwareFilter.stKvalue[5].flAccX_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[5].flAccY_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[5].flAccZ_K=0;

	sg_stSysParam.stSoftwareFilter.stKvalue[6].cLowTmp=30;
	sg_stSysParam.stSoftwareFilter.stKvalue[6].cHighTmp=40;
	sg_stSysParam.stSoftwareFilter.stKvalue[6].flAccX_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[6].flAccY_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[6].flAccZ_K=0;

	sg_stSysParam.stSoftwareFilter.stKvalue[7].cLowTmp=40;
	sg_stSysParam.stSoftwareFilter.stKvalue[7].cHighTmp=50;
	sg_stSysParam.stSoftwareFilter.stKvalue[7].flAccX_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[7].flAccY_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[7].flAccZ_K=0;

	sg_stSysParam.stSoftwareFilter.stKvalue[8].cLowTmp=50;
	sg_stSysParam.stSoftwareFilter.stKvalue[8].cHighTmp=60;
	sg_stSysParam.stSoftwareFilter.stKvalue[8].flAccX_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[8].flAccY_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[8].flAccZ_K=0;

	sg_stSysParam.stSoftwareFilter.stKvalue[9].cLowTmp=60;
	sg_stSysParam.stSoftwareFilter.stKvalue[9].cHighTmp=90;
	sg_stSysParam.stSoftwareFilter.stKvalue[9].flAccX_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[9].flAccY_K=0;
	sg_stSysParam.stSoftwareFilter.stKvalue[9].flAccZ_K=0;

	sg_stSysParam.stSoftwareFilter.ucStandardTmp=20;
	sg_stSysParam.stSoftwareFilter.ucSFStandardNum=20;	
	//*******************************************************// 		
	sg_stSysParam.stAngleStandardAccMg.flAccX=0;
	sg_stSysParam.stAngleStandardAccMg.flAccY=0;
	sg_stSysParam.stAngleStandardAccMg.flAccZ=1000;

	sg_stSysParam.ucAngleAverTimesNum=ANGLE_HIS_DATA_NUM; 
//	sg_stSysParam.ucDeviceModel=DEVICE_MODEL_SENSOR;

	sg_stSysParam.stAlarmParam[ALARM_INDEX_ANGLE_1].ucAlarmCheck=true;
	sg_stSysParam.stAlarmParam[ALARM_INDEX_ANGLE_1].uwAlarmIndex=1;
	sg_stSysParam.stAlarmParam[ALARM_INDEX_ANGLE_1].flAlarmUpLimit=2.0;
	sg_stSysParam.stAlarmParam[ALARM_INDEX_ANGLE_1].flAlarmSuperUpLimit=5.0;
	sg_stSysParam.stAlarmParam[ALARM_INDEX_ANGLE_1].flAlarmLowLimit=0;
	sg_stSysParam.stAlarmParam[ALARM_INDEX_ANGLE_1].ucAlarmLastLimit=10;
	sg_stSysParam.stAlarmParam[ALARM_INDEX_ACC_3].ucAlarmCheck=true;
	sg_stSysParam.stAlarmParam[ALARM_INDEX_ACC_3].uwAlarmIndex=3;
	sg_stSysParam.stAlarmParam[ALARM_INDEX_ACC_3].flAlarmUpLimit=0.5;
	sg_stSysParam.stAlarmParam[ALARM_INDEX_ACC_3].flAlarmSuperUpLimit=0.9;
	sg_stSysParam.stAlarmParam[ALARM_INDEX_ACC_3].flAlarmLowLimit=0;
	sg_stSysParam.stAlarmParam[ALARM_INDEX_ACC_3].ucAlarmLastLimit=0;
	sg_stSysParam.stAlarmParam[ALARM_INDEX_EXTERNAL_20].ucAlarmCheck=false;
	sg_stSysParam.ucFftFlag  = 0;	


	/*备份系统参数*/
	sg_stSysParam.crc16 =  0xCCDD;//crc16((const uint8_t*)&sg_stSysParam,(sizeof(sg_stSysParam)-2));	
FLASH->SR|=0xC3FB;	
	stm32_flash_erase(PARAM_ADDRESS,2048);
	FLASH->SR|=0xC3FB;
	stm32_flash_write(PARAM_ADDRESS,(uint8_t *)&sg_stSysParam,sizeof(sg_stSysParam)); 
}

/*获取原始加速度*/
void vGetStandardAccMg(float* pflStandardAccMg)
{
	memcpy(pflStandardAccMg, &sg_stSysParam.stAngleStandardAccMg,sizeof(FL_ACC));
}

/*获取是否录波参数与是否计算固有频率参数*/
void vTakeWaveFlagParam(uint8_t * WaveFlag)
{
    WaveFlag[0] = 0;		
    WaveFlag[1] = sg_stSysParam.ucFftFlag;	
}


///*获取数据计算周期*/
//uint8_t ucTakeDataCalculationCycle(void)
//{
//	return sg_stSysParam.ucDataCalculationCycle;
//}


