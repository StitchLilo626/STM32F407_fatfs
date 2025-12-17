#ifndef __RT_USBDISK_H
#define __RT_USBDISK_H

#include <rtthread.h>
#include "usbd_def.h"

rt_err_t rt_usbdisk_start(USBD_HandleTypeDef *pdev);

#endif /* __RT_USBDISK_H */
