#ifndef __RTADXL355_H
#define __RTADXL355_H
#include "rtthread.h"
#include "main.h"
#include "./BSP/ADXL/adxl355.h"
typedef struct
{
    int32_t x;
    int32_t y;
    int32_t z;
} adxl355_axes_t;



rt_err_t adxl355_threads_start(void);



#endif /* __RTADXL355_H */

