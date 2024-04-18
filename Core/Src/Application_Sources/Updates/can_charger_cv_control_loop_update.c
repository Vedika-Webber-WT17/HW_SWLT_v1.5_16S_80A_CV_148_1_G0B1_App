#include <stdio.h>
#include <stdint.h>

#include "bms_config.h"
#include "can_charger_cv_control_loop_update.h"

#if (CC_CV_LOOP_FEATURE == FEATURE_ENABLE)
/*Written by @task_Handler and read b @task_Handler*/
volatile Struct_CV_Config CV_MaxCellControlLoopConfig =
{
    .CV_SetVoltage      = CV_SET_VOLTAGE_AT_MAX_CELL,
    .chargerMaxCurrent  = (CAN_CHGR_DEFAULT_SET_CURRENT * 100),
    .constant_KI        = KI_CONSTANT,
    .constant_KP        = KP_CONSTANT
};

/*Written by @task_Handler and read b @task_Handler*/
volatile Struct_CV_RuntimeParameter CV_MaxCellControlLoopRuntimeParameter = {0};

/*Written by @task_Handler and read b @task_Handler*/
volatile Struct_CV_Config CV_MinCellControlLoopConfig =
{
    .CV_SetVoltage      = CV_SET_VOLTAGE_AT_MIN_CELL,
    .chargerMaxCurrent  = (CAN_CHGR_DEFAULT_SET_CURRENT * 100),
    .constant_KI        = KI_CONSTANT,
    .constant_KP        = KP_CONSTANT
};

/*Written by @task_Handler and read b @task_Handler*/
volatile Struct_CV_RuntimeParameter CV_MinCellControlLoopRuntimeParameter = {0};

extern volatile int16_t maxChargerCurrent;

int32_t CAN_Charger_CV_ControlLoopAnalyze(int32_t presentVoltage, Struct_CV_Config CV_ControlLoopConfig,Struct_CV_RuntimeParameter *CV_ControlLoopRuntimeParameter, int32_t loopSpeed)
{
	int32_t charger_CV_OutputCurrent = 0;

	float loopFrequency = (float)1000 / loopSpeed; /*Conversion of time to frequency*/

	CV_ControlLoopConfig.chargerMaxCurrent = (maxChargerCurrent == 0) ? (CAN_CHGR_DEFAULT_SET_CURRENT * 100) : (maxChargerCurrent * 100);

    CV_ControlLoopRuntimeParameter->error = CV_ControlLoopConfig.CV_SetVoltage - presentVoltage;

	CV_ControlLoopRuntimeParameter->integralEroor += CV_ControlLoopRuntimeParameter->error;

	if(CV_ControlLoopRuntimeParameter->integralEroor >= ((CV_ControlLoopConfig.chargerMaxCurrent  * loopFrequency) / CV_ControlLoopConfig.constant_KI))
	{
		CV_ControlLoopRuntimeParameter->integralEroor = (CV_ControlLoopConfig.chargerMaxCurrent * loopFrequency) / (CV_ControlLoopConfig.constant_KI);
	}
	else if(CV_ControlLoopRuntimeParameter->integralEroor < 0)
	{
		CV_ControlLoopRuntimeParameter->integralEroor = 0;
	}

	CV_ControlLoopRuntimeParameter->outputCurrent = ((CV_ControlLoopConfig.constant_KP * CV_ControlLoopRuntimeParameter->error)) +
													((CV_ControlLoopConfig.constant_KI * CV_ControlLoopRuntimeParameter->integralEroor) / loopFrequency);

	if(CV_ControlLoopRuntimeParameter->outputCurrent >= CV_ControlLoopConfig.chargerMaxCurrent)
	{
		charger_CV_OutputCurrent = CV_ControlLoopConfig.chargerMaxCurrent;
	}
	else if(CV_ControlLoopRuntimeParameter->outputCurrent < (int32_t)0)
	{
		charger_CV_OutputCurrent = 0; /*In mAmp*/
	}
	else
	{
		charger_CV_OutputCurrent = CV_ControlLoopRuntimeParameter->outputCurrent;
	}

	charger_CV_OutputCurrent /= 100; /*conversion of mA to 100mA factor (as per charger CAN protocol)*/

	return charger_CV_OutputCurrent;
}

#endif /*CC_CV_LOOP_FEATURE*/
