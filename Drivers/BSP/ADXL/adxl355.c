/**
  ******************************************************************************
  * @file   sca3300.c 
  * @author   sgc
  * @version 
  * @date    2019.11.19
  * @brief   SCA3300初始化配置
  *
  ******************************************************************************
	**/
/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
  
//#include "bsp_gpio.h"
#include "adxl355.h"
#include "string.h"
#include "main.h"
//#include "calculation.h"
//#include "cmsis_os.h"
//#include "spi.h"

/* Private macro -------------------------------------------------------------*/


#define TEMP_TNTERCEPT_ADXL355     1852 	//温度截距	
#define TEMP_SLOPE_ADXL355         -9.05 	//温度斜率

#define ADXL355_MG_GIGIT_FS_2G      0.0039	//±2g
#define ADXL355_MG_GIGIT_FS_4G    0.0078	//±4g
#define ADXL355_MG_GIGIT_FS_8G    0.0156	//±8g


#define GPIO_PIN_ADXLCS     GPIO_PIN_1	  //ADXL355片选使能端口
#define GPIO_ADXLCS         GPIOC         //ADXL355片选使能端口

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
* Author: sgc
* Creating Date: 2019.11.19
* 
* History: 
*		
******************************************************************************/
#include "rtthread.h"

static struct rt_mutex adxl355_lock;

static void adxl355_lock_take(void)
{
    if (rt_mutex_take(&adxl355_lock, RT_TICK_PER_SECOND / 10) != RT_EOK)
    {
        rt_kprintf("[adxl355] lock timeout\n");
    }
}

static void adxl355_lock_release(void)
{
    rt_mutex_release(&adxl355_lock);
}

int16_t wInitADXL355(void)
{
    static rt_bool_t init_once = RT_FALSE;
    if (!init_once)
    {
        rt_mutex_init(&adxl355_lock, "adxl355", RT_IPC_FLAG_PRIO);
        init_once = RT_TRUE;
    }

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
	rt_thread_mdelay(10);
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
//extern osMutexId myMutex_read355Handle;

/******************************************************************************
* Function: flTakeTMPADXL355
* Description: 采集 ADXL355 片内温度
*		    
* Input: null
* Output: flTmp - 温度值
*
* Author: sgc 
* Create Date: 2019.11.20
* 
* History: 
*		
******************************************************************************/
float flTakeTMPADXL355(void)
{
    uint8_t raw[2] = {0};
    adxl355_lock_take();
    wReadADXL355(ADXL_TEMP2, raw, sizeof(raw));
    adxl355_lock_release();
    uint16_t code = ((uint16_t)(raw[0] & 0x0FU) << 8) | raw[1];
    return ((int32_t)code - TEMP_TNTERCEPT_ADXL355) / TEMP_SLOPE_ADXL355 + 25.0f;
}

/******************************************************************************
* Function: vTakeAccADXL355
* Description: 采集ST ADXL355加速度原始数据，计算加速度
*		    
*
* Input: pflAcc-指针,指向存储加速度的数据缓存
* Output: NULL
*
* Author: sgc
* Create Date: 2020.1.20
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
		adxl355_lock_take();
        wReadADXL355(ADXL_FIFO_DATA, ucAcc, 9);
        adxl355_lock_release();
		{
			pstdwAcc[i].dwAccX = (int32_t)((int32_t)(ucAcc[0]<<24)+(int32_t)(ucAcc[1]<<16)+(int32_t)(ucAcc[2]<<8))&0xFFFFF0FF;				
			pstdwAcc[i].dwAccX =pstdwAcc[i].dwAccX/256/16;
			pstdwAcc[i].dwAccY =  (int32_t)((int32_t)(ucAcc[3]<<24)+(int32_t)(ucAcc[4]<<16)+(int32_t)(ucAcc[5]<<8))&0xFFFFF0FF;		
			pstdwAcc[i].dwAccY =pstdwAcc[i].dwAccY/256/16;
			pstdwAcc[i].dwAccZ =  (int32_t)((int32_t)(ucAcc[6]<<24)+(int32_t)(ucAcc[7]<<16)+(int32_t)(ucAcc[8]<<8))&0xFFFFF0FF;					
			pstdwAcc[i].dwAccZ =pstdwAcc[i].dwAccZ/256/16;	
			rt_thread_mdelay(1);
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
* Author:河海安地
* Create Date: 2018.8.8
* 
* History: 
*		
******************************************************************************/
int16_t wReadADXL355(uint8_t addr, uint8_t *rx, uint16_t len)
{
    uint8_t cmd = (addr << 1) | ADXL_READ_MASK;
    int16_t ret = BSP_ACCELEROMETER_ERR_NONE;

    HAL_GPIO_WritePin(GPIO_ADXLCS, GPIO_PIN_ADXLCS, GPIO_PIN_RESET);
    if (HAL_SPI_Transmit(&g_spi2_handle, &cmd, 1, 1000U) != HAL_OK ||
        HAL_SPI_Receive(&g_spi2_handle, rx, len, 1000U) != HAL_OK)
    {
        ret = BSP_ACCELEROMETER_ERR_WRITE_FAILD;
    }
    HAL_GPIO_WritePin(GPIO_ADXLCS, GPIO_PIN_ADXLCS, GPIO_PIN_SET);
    return ret;
}

int16_t wWriteADXL355(uint8_t addr, uint8_t val)
{
    uint8_t tx[2] = { (uint8_t)((addr << 1) | ADXL_Write_MASK), val };
    int16_t ret = BSP_ACCELEROMETER_ERR_NONE;

    HAL_GPIO_WritePin(GPIO_ADXLCS, GPIO_PIN_ADXLCS, GPIO_PIN_RESET);
    if (HAL_SPI_Transmit(&g_spi2_handle, tx, sizeof(tx), 1000U) != HAL_OK)
    {
        ret = BSP_ACCELEROMETER_ERR_WRITE_FAILD;
    }
    HAL_GPIO_WritePin(GPIO_ADXLCS, GPIO_PIN_ADXLCS, GPIO_PIN_SET);

    if (ret == BSP_ACCELEROMETER_ERR_NONE)
    {
        uint8_t verify = 0;
        if (wReadADXL355(addr, &verify, 1) != BSP_ACCELEROMETER_ERR_NONE || verify != val)
        {
            ret = BSP_ACCELEROMETER_ERR_WRITE_FAILD;
        }
    }
    return ret;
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
* Author: 河海安地
* Create Date: 2016.12.13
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
