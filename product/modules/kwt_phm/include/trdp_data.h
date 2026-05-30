/*
 * @Author: ljx
 * @Date: 2024-11-13 15:30:12
 * @LastEditors: ljx
 * @LastEditTime: 2025-07-01 14:13:37
 * @FilePath: \shenzhen_l16d2_phm_app\product\modules\kwt_phm\include\trdp_data.h
 * @Description: 
 * 
 * Copyright (c) 2025 by 10033607 , All Rights Reserved. 
 */
#ifndef __TRDP_DATA_H__
#define __TRDP_DATA_H__

#include"ec1_lib_types_vrs00715.h"


typedef struct{
    U16 LifeSign;                 //0-1
    U16 DCDC1CapTemperature;       //2-3    DCDC单元1支撑电容器温度
    U16 DCDC2CapTemperature;       //4-5    DCDC单元2支撑电容器温度
    U16 L103WDTemperature;         //6-7     电抗器L103出风口温度
    U16 L203WDTemperature;         //8-9     电抗器L203出风口温度
    U16 Cap105Temperature;         //10-11   三相滤波电容C105温度
    U16 Cap205Temperature;         //12-13   三相滤波电容C205温度
    U16 Trans101Temperature;       //14-15   高频变压器T101温度
    U16 Trans102Temperature;       //16-17   高频变压器T102温度
    U16 Trans201Temperature;       //18-19   高频变压器T201温度
    U16 Trans202Temperature;       //20-21   高频变压器T202温度
    U16 EnvTemperature;            //22-23   外部环境温度
    U16 Fan1CurrImBlncFctr;        //24-25   风机M101电流不平衡系数
    U16 Fan1PowreFactor;         //26-27
    U16 Fan2CurrImBlncFctr;         //28-29
    U16 Fan2PowreFactor;           //30-31


    U8 Fan1CurrImBlncFctr_Valid     :1; //        //32
    U8 Fan1PowreFactor_Valid        :1;
    U8 Fan2CurrImBlncFctr_Valid     :1; 
    U8 Fan2PowreFactor_Valid        :1;
    U8 Fan1PhaseLossFault           :1;
    U8 Fan2PhaseLossFault           :1;
    U8                              :1;
    U8                              :1;

    U16 Extened[14];
}TRDP_HMU_DATA_T;









#endif