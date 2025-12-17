/******************************************************************************
* Copyright (C)
* FiveSheep All rights reserved
*
* File name: AngleXYZ.cpp
* Description:
*	1、输入三轴加速度，输出三轴角度，X/Y/Z轴角度分别代表X轴/Y轴/Z轴正方向与水平面夹角（设备水平正放时，X轴角度为0°，Y轴角度为0°，Z轴角度为90°）；
*	2、角度X轴与加速度计X轴重合，垂直向上为角度Z轴正方向，再根据左手坐标系判定角度Y轴方向；
*	3、加速度计三轴非水平时，进行非水平校正，校正后以X轴正方向在水平面投影为矫正后的X轴正方向，垂直向上为Z轴正方向，再根据左手坐标系判定Y轴方向；
*
* Version:1.0
* Author: 吴志祥
* Creating Date:2020/06/03
*
* History:
*
******************************************************************************/

//#include "db.c"
//#include <iostream>
#include <math.h> 
#include <stdlib.h>    
#include "angleXYZ.h" 
//using namespace std;
#define PI 3.14159265358979323846

/******************************************************************************
* Function: ucGetAngleXYZ
* Description: 三轴角度计算
*       
* Input: null		
* Output: null
*
* Author: wzx
* update：sgc
* Create Date: 2020.06.16
* 
* History: 
*		
******************************************************************************/
uint8_t ucGetAngleXYZ(FL_ACC stflAccIni, FL_ACC stflAccReal,FL_ANGLE * pstflAngle)
{
	float l1 = sqrt(stflAccIni.flAccX * stflAccIni.flAccX + stflAccIni.flAccY * stflAccIni.flAccY + stflAccIni.flAccZ * stflAccIni.flAccZ);
	float l2 = sqrt(stflAccReal.flAccX * stflAccReal.flAccX + stflAccReal.flAccY * stflAccReal.flAccY + stflAccReal.flAccZ * stflAccReal.flAccZ);
	if (l1 < 1300 && l1 > 750 && l2 < 1300 && l2 > 750) 
	{

		//归一化
		stflAccIni.flAccX = stflAccIni.flAccX / l1, stflAccIni.flAccY = -stflAccIni.flAccY / l1, stflAccIni.flAccZ = stflAccIni.flAccZ / l1;
		stflAccReal.flAccX = stflAccReal.flAccX / l2, stflAccReal.flAccY = -stflAccReal.flAccY / l2, stflAccReal.flAccZ = stflAccReal.flAccZ / l2;
		

		//旋转轴u
		float u[3] = { stflAccIni.flAccY , -stflAccIni.flAccX ,0 };
		float l3 = sqrt(stflAccIni.flAccX * stflAccIni.flAccX + stflAccIni.flAccY * stflAccIni.flAccY);
		if (l3 == 0) {
			u[0] = 1;
		}
		else {
			u[0] = u[0] / l3;
			u[1] = u[1] / l3;
		}

		//旋转角xita
		float xita = stflAccIni.flAccZ;
		if (xita< 1 && xita> -1) {
			xita = acos(xita);
		}
		else {
			xita = 0;
		}

		//四元数
		float q[4] = { cos(xita / 2),u[0] * sin(xita / 2) ,u[1] * sin(xita / 2) ,u[2] * sin(xita / 2) };
		float l_q = sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
		float q_1[4] = { q[0] / l_q ,-q[1] / l_q,-q[2] / l_q,-q[3] / l_q };

		//旋转（初始化）后的坐标值
		float w = -q[1] * stflAccReal.flAccX - q[2] * stflAccReal.flAccY - q[3] * stflAccReal.flAccZ;
		float AccX = q[0] * stflAccReal.flAccX  + q[2] * stflAccReal.flAccZ - q[3] * stflAccReal.flAccY;
		float AccY = q[0] * stflAccReal.flAccY  + q[3] * stflAccReal.flAccX - q[1] * stflAccReal.flAccZ;
		float AccZ = q[0] * stflAccReal.flAccZ  + q[1] * stflAccReal.flAccY - q[2] * stflAccReal.flAccX;

		q[0] = w, q[1] = AccX, q[2] = AccY, q[3] = AccZ;

		w = q[0] * q_1[0] - q[1] * q_1[1] - q[2] * q_1[2] - q[3] * q_1[3];
		AccX = q[0] * q_1[1] + q[1] * q_1[0] + q[2] * q_1[3] - q[3] * q_1[2];
		AccY = q[0] * q_1[2] + q[2] * q_1[0] + q[3] * q_1[1] - q[1] * q_1[3];
		AccZ = q[0] * q_1[3] + q[3] * q_1[0] + q[1] * q_1[2] - q[2] * q_1[1];

		//三轴角度计算
		pstflAngle->flAngleX = atan2(-AccX, sqrt(AccY * AccY + AccZ * AccZ))*180/PI;
		pstflAngle->flAngleY = atan2(-AccY, sqrt(AccX * AccX + AccZ * AccZ))*180/PI;
		pstflAngle->flAngleZ = atan2(AccZ, sqrt(AccX * AccX + AccY * AccY))*180/PI;

		return 1;
	}
	else {
		return 0;
	}
}
