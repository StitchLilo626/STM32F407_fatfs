#include "rt_adxl355.h"



static int32_t adxl355_unpack_axis(uint8_t h, uint8_t m, uint8_t l)
{
    int32_t raw = ((int32_t)h << 12) | ((int32_t)m << 4) | ((int32_t)l >> 4);
    if (raw & 0x80000)
    {
        raw |= 0xFFF00000;
    }
    return raw;
}

static rt_err_t adxl355_read_axes_once(adxl355_axes_t *axes)
{
    uint8_t buf[9] = {0};
    if (axes == RT_NULL)
    {
        return -RT_EINVAL;
    }
    if (wReadADXL355(ADXL_XDATA3, buf, sizeof(buf)) <= 0)
    {
        return -RT_ERROR;
    }
    axes->x = adxl355_unpack_axis(buf[0], buf[1], buf[2]);
    axes->y = adxl355_unpack_axis(buf[3], buf[4], buf[5]);
    axes->z = adxl355_unpack_axis(buf[6], buf[7], buf[8]);
    return RT_EOK;
}

static struct rt_mutex    adxl355_data_lock;
static struct rt_semaphore adxl355_data_sem;
static adxl355_axes_t     adxl355_latest_axes;

static struct rt_thread adxl355_sample_thread;
static struct rt_thread adxl355_print_thread;

ALIGN(RT_ALIGN_SIZE)
static rt_uint8_t adxl355_sample_stack[512];
ALIGN(RT_ALIGN_SIZE)
static rt_uint8_t adxl355_print_stack[512];

static void adxl355_sample_entry(void *parameter)
{
    (void)parameter;
    adxl355_axes_t axes;

    while (1)
    {
        if (adxl355_read_axes_once(&axes) == RT_EOK)
        {
            rt_mutex_take(&adxl355_data_lock, RT_WAITING_FOREVER);
            adxl355_latest_axes = axes;
            rt_mutex_release(&adxl355_data_lock);
            rt_sem_release(&adxl355_data_sem);
        }
        rt_thread_mdelay(20);
    }
}

static void adxl355_print_entry(void *parameter)
{
    (void)parameter;
    adxl355_axes_t axes;

    while (1)
    {
        if (rt_sem_take(&adxl355_data_sem, RT_WAITING_FOREVER) != RT_EOK)
        {
            continue;
        }
        rt_mutex_take(&adxl355_data_lock, RT_WAITING_FOREVER);
        axes = adxl355_latest_axes;
        rt_mutex_release(&adxl355_data_lock);
        rt_kprintf("[ADXL355] X:%ld Y:%ld Z:%ld\r\n",
                   (long)axes.x, (long)axes.y, (long)axes.z);
    }
}

rt_err_t adxl355_threads_start(void)
{
    rt_err_t ret;

    if (wInitADXL355() < 0)
    {
        return -RT_ERROR;
    }

    ret = rt_mutex_init(&adxl355_data_lock, "adxldata", RT_IPC_FLAG_PRIO);
    if (ret != RT_EOK)
    {
        return ret;
    }
    ret = rt_sem_init(&adxl355_data_sem, "adxlsem", 0, RT_IPC_FLAG_PRIO);
    if (ret != RT_EOK)
    {
        return ret;
    }

    ret = rt_thread_init(&adxl355_sample_thread,
                         "adxl_s",
                         adxl355_sample_entry,
                         RT_NULL,
                         adxl355_sample_stack,
                         sizeof(adxl355_sample_stack),
                         RT_THREAD_PRIORITY_MAX / 3,
                         10);
    if (ret != RT_EOK)
    {
        return ret;
    }

    ret = rt_thread_init(&adxl355_print_thread,
                         "adxl_p",
                         adxl355_print_entry,
                         RT_NULL,
                         adxl355_print_stack,
                         sizeof(adxl355_print_stack),
                         RT_THREAD_PRIORITY_MAX / 3 + 1,
                         10);
    if (ret != RT_EOK)
    {
        return ret;
    }

    rt_thread_startup(&adxl355_sample_thread);
    rt_thread_startup(&adxl355_print_thread);
    return RT_EOK;
}
