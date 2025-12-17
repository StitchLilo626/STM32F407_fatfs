/**
 ****************************************************************************************************
 * @file        main.c
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2023-04-23
 * @brief       USB读卡器（Slave）实验
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 * 
 * 实验平台:正点原子 M144Z-M4最小系统板STM32F407版
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 * 
 ****************************************************************************************************
 */

#include "main.h"
#include "rt_adxl355.h"
#include "rt_usbdisk.h"

USBD_HandleTypeDef USBD_Device;             /* USB Device处理结构体 */
extern volatile uint8_t g_usb_state_reg;    /* USB状态 */
extern volatile uint8_t g_device_state;     /* USB连接情况 */

int main(void)
{
    uint16_t norflash_id;

    led_init();                         /* 初始化LED */
    lcd_init();                         /* 初始化LCD */
    spi2_init();                        /* 初始化SPI2供ADXL355使用 */
    spi2_set_speed(SPI_BAUDRATEPRESCALER_4);
    norflash_init();                    /* 初始化NOR Flash */
    wInitADXL355();                     /* 初始化ADXL355底层 */
    my_mem_init(SRAMIN);                /* 初始化内部SRAM内存池 */
    my_mem_init(SRAMCCM);               /* 初始化CCM内存池 */

    rt_kprintf("HELLO RT-Thread!\r\n");
    lcd_show_string(30, 50, 200, 16, 16, "STM32", RED);
    lcd_show_string(30, 70, 200, 16, 16, "USB MSC TEST", RED);
    lcd_show_string(30, 90, 200, 16, 16, "ATOM@ALIENTEK", RED);

    if (adxl355_threads_start() != RT_EOK)
    {
        rt_kprintf("ADXL355 threads start failed\r\n");
    }

    /* 检测SD卡 */
    if (sd_init() != 0)
    {
        lcd_show_string(30, 110, 200, 16, 16, "SD Card Error!", RED);
    }
    else
    {
        lcd_show_string(30, 110, 200, 16, 16, "SD Card Size:     MB", RED);
        lcd_show_num(134, 110,
                     (uint32_t)(((uint64_t)g_sd_card_info.LogBlockNbr *
                                 g_sd_card_info.LogBlockSize) >> 20),
                     5, 16, RED);
    }

    /* 检测NOR Flash */
    norflash_id = norflash_read_id();
    if ((norflash_id == 0x0000) || (norflash_id == 0xFFFF))
    {
        lcd_show_string(30, 130, 200, 16, 16, "NOR Flash Error!", RED);
    }
    else
    {
        lcd_show_string(30, 130, 200, 16, 16, "NOR Flash Size:12MB", RED);
    }

    lcd_show_string(30, 150, 200, 16, 16, "USB Connecting...", RED);

    if (rt_usbdisk_start(&USBD_Device) != RT_EOK)
    {
        lcd_show_string(30, 170, 200, 16, 16, "USB Start Error!", RED);
    }

    while (1)
    {
        rt_thread_mdelay(1000);
    }
}
