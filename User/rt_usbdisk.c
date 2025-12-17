#include "main.h"

//#include "usbd_storage_if.h"

extern volatile uint8_t g_usb_state_reg;
extern volatile uint8_t g_device_state;
extern HAL_SD_CardInfoTypeDef g_sd_card_info;

typedef struct
{
    USBD_HandleTypeDef *pdev;
    struct rt_thread    thread;
    rt_uint8_t          stack[1024];
} rt_usbdisk_ctx_t;

static rt_usbdisk_ctx_t s_usbdisk_ctx;

static void rt_usbdisk_thread_entry(void *parameter)
{
    rt_uint8_t offline_cnt = 0;
    rt_uint8_t tick_cnt    = 0;
    rt_uint8_t usb_sta     = 0;
    rt_uint8_t device_sta  = 0;

    (void)parameter;

    rt_thread_mdelay(1000);

    while (1)
    {
        rt_thread_mdelay(10);

        if (usb_sta != g_usb_state_reg)
        {
            lcd_fill(30, 170, 240, 186, WHITE);

            if (g_usb_state_reg & 0x01U)
            {
                LED1(0);
                lcd_show_string(30, 170, 200, 16, 16, "USB Writing...", RED);
            }

            if (g_usb_state_reg & 0x02U)
            {
                LED1(0);
                lcd_show_string(30, 170, 200, 16, 16, "USB Reading...", RED);
            }

            if (g_usb_state_reg & 0x04U)
            {
                lcd_show_string(30, 190, 200, 16, 16, "USB Write Err ", RED);
            }
            else
            {
                lcd_fill(30, 190, 240, 206, WHITE);
            }

            if (g_usb_state_reg & 0x08U)
            {
                lcd_show_string(30, 210, 200, 16, 16, "USB Read  Err ", RED);
            }
            else
            {
                lcd_fill(30, 210, 240, 226, WHITE);
            }

            usb_sta = g_usb_state_reg;
        }

        if (device_sta != g_device_state)
        {
            if (g_device_state == 1U)
            {
                lcd_show_string(30, 150, 200, 16, 16, "USB Connected    ", RED);
            }
            else
            {
                lcd_show_string(30, 150, 200, 16, 16, "USB DisConnected ", RED);
            }

            device_sta = g_device_state;
        }

        if (++tick_cnt >= 200U)
        {
            tick_cnt = 0;
            LED1(1);
            LED0_TOGGLE();

            if (g_usb_state_reg & 0x10U)
            {
                offline_cnt = 0;
                g_device_state = 1;
            }
            else
            {
                if (++offline_cnt > 10U)
                {
                    g_device_state = 0;
                }
            }

            g_usb_state_reg = 0;
        }
    }
}

rt_err_t rt_usbdisk_start(USBD_HandleTypeDef *pdev)
{
    if (pdev == RT_NULL)
    {
        return -RT_EINVAL;
    }

    if (s_usbdisk_ctx.thread.stat != RT_THREAD_INIT &&
        s_usbdisk_ctx.thread.stat != RT_THREAD_CLOSE)
    {
        return -RT_EBUSY;
    }

    if (USBD_Init(pdev, &MSC_Desc, 0) != USBD_OK)
    {
        return -RT_ERROR;
    }
    if (USBD_RegisterClass(pdev, USBD_MSC_CLASS) != USBD_OK)
    {
        return -RT_ERROR;
    }
    if (USBD_MSC_RegisterStorage(pdev, &USBD_DISK_fops) != USBD_OK)
    {
        return -RT_ERROR;
    }
    if (USBD_Start(pdev) != USBD_OK)
    {
        return -RT_ERROR;
    }

    s_usbdisk_ctx.pdev = pdev;
    rt_memset(&s_usbdisk_ctx.thread, 0, sizeof(s_usbdisk_ctx.thread));

    rt_err_t ret = rt_thread_init(&s_usbdisk_ctx.thread,
                                  "usb_msc",
                                  rt_usbdisk_thread_entry,
                                  RT_NULL,
                                  s_usbdisk_ctx.stack,
                                  sizeof(s_usbdisk_ctx.stack),
                                  RT_THREAD_PRIORITY_MAX / 2,
                                  10);
    if (ret != RT_EOK)
    {
        return ret;
    }

    return rt_thread_startup(&s_usbdisk_ctx.thread);
}
