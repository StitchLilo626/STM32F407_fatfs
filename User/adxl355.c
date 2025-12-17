
/**
  ******************************************************************************
  * @file    
  * @author   
  * @version 
  * @date    
  * @brief   初始化配置
  *
  ******************************************************************************
	**/
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
  
//#include "bsp_gpio.h"
#include "adxl355.h"
#include "string.h"
#include "calculation.h"
#include "cmsis_os.h"
#include "spi.h"

/* Private macro -------------------------------------------------------------*/


#define TEMP_TNTERCEPT_ADXL355     1852 	//温度截距	
#define TEMP_SLOPE_ADXL355         -9.05 	//温度斜率

#define ADXL355_MG_GIGIT_FS_2G      0.0039	//±2g
#define ADXL355_MG_GIGIT_FS_4G    0.0078	//±4g
#define ADXL355_MG_GIGIT_FS_8G    0.0156	//±8g


#define GPIO_PIN_ADXLCS     GPIO_PIN_15	  //ADXL355片选使能端口
#define GPIO_ADXLCS         GPIOA          //ADXL355片选使能端口

/*加速度计错误代码*/
#define BSP_ACCELEROMETER_ERR_NONE 1
#define BSP_ACCELEROMETER_ERR_WRITE_FAILD -2
#define BSP_ACCELEROMETER_ERR_STO_FAILD -3
float flTempData=0;
/******************************************************************************
* Function: wInitSCA3300
* Description: SCA3300初始化
* 
* Input: 
* Output: 
*
* Author: 
* Creating Date: 
* 
* History: 
*		
******************************************************************************/
int16_t wInitADXL355(void)
{

	GPIO_InitTypeDef  GPIO_InitStruct;
	int16_t wErrCode = 0;
	uint8_t ucRegVal = 0;
	__HAL_RCC_GPIOA_CLK_ENABLE();

	GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull  = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;

	/*SCA3300 cs*/
	GPIO_InitStruct.Pin = GPIO_PIN_ADXLCS;
	HAL_GPIO_Init(GPIO_ADXLCS, &GPIO_InitStruct);
	HAL_GPIO_WritePin(GPIO_ADXLCS, GPIO_PIN_ADXLCS,GPIO_PIN_SET);
	osDelay(10);
    wReadADXL355(ADXL_DEVID_MST,&ucRegVal,1);	
	if (ucRegVal == MFT_ID_ADXL355)
	{	 
		#if 0
		/*打开XYZ三轴冲击检测*/			
		wReadADXL355(ADXL_ACT_EN ,&ucRegVal,1);
		if(ucRegVal!=0x07)
		{
			wWriteADXL355(ADXL_ACT_EN, 0x07);//打开XYZ轴活动检测
		}
		/*设置冲击振动触发阈值8mg*/		
		wWriteADXL355(ADXL_ACT_THRESH_H, 0x0F); //设置运动检测阈值高位

		wWriteADXL355(ADXL_ACT_THRESH_L, 0x03);//设置运动检测阈值低位

		wWriteADXL355(ADXL_INT_MAP, 0x08);//将活动检测映射到到INT1端口

		wReadADXL355(ADXL_I2C_INT_Range ,&ucRegVal,1);					
		if((ucRegVal&0x40)==0)
		{
			wWriteADXL355(ADXL_I2C_INT_Range, 0xC1);//设置中断为上升沿		  
		}
		#endif
		/*启动加速度计*/
		wWriteADXL355(ADXL_POWER_CTL, 0x00);//设置电源模式为测量模式	
		/*采集一组加速度数据作为基准加速度*/
	}
	return wErrCode;

}
extern osMutexId myMutex_read355Handle;

/******************************************************************************
* Function: flTakeTMPADXL355
* Description: 采集 ADXL355 片内温度
*		    
* Input: null
* Output: flTmp - 温度值
*
* Author: 
* Create Date: 2019.11.20
* 
* History: 
*		
******************************************************************************/
float flTakeTMPADXL355(void)
{    
	uint8_t ucRXDBuf[4];
	uint16_t uwTmp;
	float flTmp;
	//获取互斥量 myMutex_AccFlagHandle,没获取到则一直等待
	osMutexWait(myMutex_read355Handle,     /* 互斥量句柄 */ 
											osWaitForever);   /* 等待时间 */
	wReadADXL355(ADXL_TEMP2,ucRXDBuf,2);				
	osMutexRelease(myMutex_read355Handle);//给出互斥量
	uwTmp = (int16_t)((ucRXDBuf[0]&0x0F)<<8)+ucRXDBuf[1];
	flTmp =   (uwTmp - TEMP_TNTERCEPT_ADXL355)/TEMP_SLOPE_ADXL355 + 25;

	return flTmp;	
}

/******************************************************************************
* Function: vTakeAccADXL355
* Description: 采集ST ADXL355加速度原始数据，计算加速度
*		    
*
* Input: pflAcc-指针,指向存储加速度的数据缓存
* Output: NULL
*
* Author: 
* Create Date: 
* 
* History: 
*		
******************************************************************************/

void vTakeAccADXL355(DW_ACC *pstdwAcc)
{    
	uint8_t ucAcc[30];	
	uint16_t i=0;

	for (i=0; i<ADXL355_SAMPLE_NUM; i++)
	{		
		//获取互斥量 myMutex_AccFlagHandle,没获取到则一直等待
		osMutexWait(myMutex_read355Handle,     /* 互斥量句柄 */ 
												osWaitForever);   /* 等待时间 */
		wReadADXL355(ADXL_FIFO_DATA, ucAcc, 9);		
		osMutexRelease(myMutex_read355Handle);//给出互斥量
		{
			pstdwAcc[i].dwAccX = (int32_t)((int32_t)(ucAcc[0]<<24)+(int32_t)(ucAcc[1]<<16)+(int32_t)(ucAcc[2]<<8))&0xFFFFF0FF;				
			pstdwAcc[i].dwAccX =pstdwAcc[i].dwAccX/256/16;
			pstdwAcc[i].dwAccY =  (int32_t)((int32_t)(ucAcc[3]<<24)+(int32_t)(ucAcc[4]<<16)+(int32_t)(ucAcc[5]<<8))&0xFFFFF0FF;		
			pstdwAcc[i].dwAccY =pstdwAcc[i].dwAccY/256/16;
			pstdwAcc[i].dwAccZ =  (int32_t)((int32_t)(ucAcc[6]<<24)+(int32_t)(ucAcc[7]<<16)+(int32_t)(ucAcc[8]<<8))&0xFFFFF0FF;					
			pstdwAcc[i].dwAccZ =pstdwAcc[i].dwAccZ/256/16;	
			osDelay(1);		
		}
	}
}

/******************************************************************************
* Function: wReadAT25DF321
* Description: 读指定长度的数据
*		
*
* Input: addr-起始地址
*		datalen-读取数据长度，小于65536
*		pucRXDBuf-
* Output: wErrCode-错误码
*		
*
* Author:
* Create Date: 
* 
* History: 
*		
******************************************************************************/
int16_t wReadADXL355(uint8_t aaddr,uint8_t *pucRXDBuf,uint16_t datalen)
{
	uint8_t uctxdata;
	int16_t wErrCode =1;
	uctxdata=(aaddr<<1)|ADXL_READ_MASK;

	/*读数据*/
	HAL_GPIO_WritePin(GPIO_ADXLCS, GPIO_PIN_ADXLCS,GPIO_PIN_RESET);
	/*延时*/	
	HAL_SPI_Transmit(&hspi3, &uctxdata, 1, 1000U);
	HAL_SPI_Receive(&hspi3,  pucRXDBuf, datalen, 1000U);

	HAL_GPIO_WritePin(GPIO_ADXLCS, GPIO_PIN_ADXLCS,GPIO_PIN_SET);

	wErrCode = 1;

	/*引出数据*/
	HAL_GPIO_WritePin(GPIO_ADXLCS, GPIO_PIN_ADXLCS,GPIO_PIN_SET);	
	return wErrCode;
}


/******************************************************************************
* Function: wWriteADXL355
* Description: 设置 ST ADXL355
*		
*       
* Input: ucAddr-寄存器地址
*		ucVal-寄存器设定值
* Output: wErrCode-错误代码
*
* Author:
* Create Date: 
* 
* History: 
*		
******************************************************************************/
int16_t wWriteADXL355(uint8_t ucAddr, uint8_t ucVal)
{
	int16_t wErrCode = BSP_ACCELEROMETER_ERR_WRITE_FAILD;
	uint8_t ucCurVal = 0 ;	     //寄存器当前值
	uint8_t uctxdata[2];
	uctxdata[0]=(ucAddr<<1)|ADXL_Write_MASK;
	uctxdata[1]=ucVal;
	/*读数据*/
	HAL_GPIO_WritePin(GPIO_ADXLCS, GPIO_PIN_ADXLCS,GPIO_PIN_RESET);
	HAL_SPI_Transmit(&hspi3, &uctxdata[0],  1 , 1000U);
	HAL_SPI_Transmit(&hspi3,  &ucVal, 1, 1000U);
	HAL_GPIO_WritePin(GPIO_ADXLCS, GPIO_PIN_ADXLCS,GPIO_PIN_SET);

	/*检测寄存器的值*/
	wReadADXL355(ucAddr, &ucCurVal, 1);
	if (ucCurVal == ucVal)
	{
		wErrCode = BSP_ACCELEROMETER_ERR_NONE;
	}
	return wErrCode;
}

/******************************************************************************
* Function: void vADXL355LSBToMg(FL_ACC* pstflAccLSB,FL_ACC* pstflAccMg)
* Description: 将加速度原始实时数据转化为实际数据
*		
*       
* Input: pstflAccLSB-指针，指向存储加速度的原始数据缓存
*        pstflAccMg-指针，指向存储加速度的实际数据缓存
* Output: ?
*
* Author: 
* Create Date: 
* 
* History: 
*		
******************************************************************************/
void vADXL355LSBToMg(FL_ACC* pstflAccLSB,FL_ACC* pstflAccMg)
{
    pstflAccMg->flAccX=pstflAccLSB->flAccX*(float)ADXL355_MG_GIGIT_FS_2G;
    pstflAccMg->flAccY=pstflAccLSB->flAccY*(float)ADXL355_MG_GIGIT_FS_2G;
    pstflAccMg->flAccZ=pstflAccLSB->flAccZ*(float)ADXL355_MG_GIGIT_FS_2G;
}
/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
