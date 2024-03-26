/*
 * can_charger_cv_control_loop_update.h
 *
 *  Created on: Dec 14, 2022
 *      Author: Admin
 */

#ifndef INC_APPLICATION_HEADERS_UPDATES_CAN_CHARGER_CV_CONTROL_LOOP_UPDATE_H_
#define INC_APPLICATION_HEADERS_UPDATES_CAN_CHARGER_CV_CONTROL_LOOP_UPDATE_H_

#define KI_CONSTANT             		4.0F //0.230F
#define KP_CONSTANT             		20.0F//0.500F

typedef struct
{
    int32_t CV_SetVoltage;
    int32_t chargerMaxCurrent;
    float constant_KI;
    float constant_KP;
} Struct_CV_Config;

typedef struct
{
    int32_t error;
    int32_t integralEroor;
    int32_t outputCurrent;
} Struct_CV_RuntimeParameter;

int32_t CAN_Charger_CV_ControlLoopAnalyze(int32_t presentVoltage, Struct_CV_Config CV_ControlLoopConfig,Struct_CV_RuntimeParameter *CV_ControlLoopRuntimeParameter, int32_t loopSpeed);

#endif /* INC_APPLICATION_HEADERS_UPDATES_CAN_CHARGER_CV_CONTROL_LOOP_UPDATE_H_ */
