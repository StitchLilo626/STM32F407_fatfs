/**
  ******************************************************************************
  * @file    adxl355.h 
  * @author  sgc
  * @version 
  * @date    2019.11.19
  * @brief   
  ******************************************************************************
  */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __ADXL355_H
#define __ADXL355_H

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

#include "db.h"

#define ADXL355_SAMPLE_NUM   32      //加速度采样数组
#define ADXL355_MG_GIGIT_FS_2G      0.0039	//±2g
#define ADXL355_MG_GIGIT_FS_4G    0.0078	//±4g
#define ADXL355_MG_GIGIT_FS_8G    0.0156	//±8g
///* Exported types 结构体--------------------------------------------------*/
/*CMD索引*/
#define ADXL_DEVID_AD     0x00             //ADI公司设备ID
#define ADXL_DEVID_MST   0x01            //加速度ID
#define ADXL_PARTID      0x02            //设备ID
#define ADXL_REVID   0x03                   //修订版本ID
#define ADXL_STATUS  0x04                //状态寄存器
#define ADXL_FIFO_ENTRIES    0x05            //FIFO有效数据数量
#define ADXL_TEMP2     0x06            //温度传感器高字节
#define ADXL_TEMP1     0x07           //温度传感器低字节
#define ADXL_XDATA3    0x08          //X轴数据
#define ADXL_XDATA2    0x09        //Y轴数据
#define ADXL_XDATA1     0x0A         //Z轴数据
#define ADXL_YDATA3    0x0B          //X轴数据
#define ADXL_YDATA2    0x0C        //Y轴数据
#define ADXL_YDATA1     0x0D         //Z轴数据
#define ADXL_ZDATA3    0x0E          //X轴数据
#define ADXL_ZDATA2    0x0F        //Y轴数据
#define ADXL_ZDATA1    0x10         //Z轴数据
#define ADXL_FIFO_DATA 0x11          //FIFO数据
#define ADXL_OFFSET_X_H 0x1E         //X轴偏移量修剪值高位
#define ADXL_OFFSET_X_L 0x1F         //X轴偏移量修剪值低位
#define ADXL_OFFSET_Y_H 0x20         //Y轴偏移量修剪值高位
#define ADXL_OFFSET_Y_L 0x21         //Y轴偏移量修剪值低位
#define ADXL_OFFSET_Z_H 0x22         //Z轴偏移量修剪值高位
#define ADXL_OFFSET_Z_L 0x23         //Z轴偏移量修剪值低位
#define ADXL_ACT_EN     0x24         //运动触发设置寄存器
#define ADXL_ACT_THRESH_H 0x25       //运动运动检测阈值高位
#define ADXL_ACT_THRESH_L 0x26       //运动运动检测阈值低位
#define ADXL_ACT_COUNT    0x27       //触发次数统计
#define ADXL_Filter       0x28       //滤波器设置
#define ADXL_FIFO_SAMPLES 0x29       //FIFO样本量设置
#define ADXL_INT_MAP      0x2A       //中断引脚功能映射寄存器
#define ADXL_Sync         0x2B       //数据同步寄存器
#define ADXL_I2C_INT_Range    0x2C       //I2C\中断触发沿\测量范围配置寄存器
#define ADXL_POWER_CTL    0x2D       //电源模式寄存器
#define ADXL_SELF_TEST    0x2E       //自检寄存器
#define ADXL_Reset        0x2F       //复位寄存器


#define ADXL_READ_MASK    0x01	//读数据命令掩码
#define ADXL_Write_MASK   0x00	//写数据命令掩码
#define MFT_ID_ADXL355 0x1D	//产品ID	
///* Exported constants  常量-----------------------------------------------*/

int16_t wInitADXL355(void);
int16_t wReadADXL355(uint8_t aaddr,uint8_t *pucRXDBuf,uint16_t datalen);
int16_t wWriteADXL355(uint8_t ucAddr, uint8_t ucVal);
void readtest(uint8_t *pstwAcc1,uint8_t *stwAcc1,uint8_t num);
void vTakeAccADXL355(DW_ACC *pstdwAcc);
void vADXL355LSBToMg(FL_ACC* pstflAccLSB,FL_ACC* pstflAccMg);
float flTakeTMPADXL355(void);
#endif /* ADXL355 */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
