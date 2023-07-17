

#include "bms_config.h"
#include "permanent_fail_and_safety_status_led_update.h"

/*Variable Below is written by @permanentFailAndSafetyStatus_LED_And_Buzzer_Indication and read by @LPIT_ISR*/
volatile uint8_t PF_BuzzerAlertFlag = 0;

volatile int32_t buzzerTurn_ON_TimePeriod = PF_BUZZER_ON_TIME;
volatile int32_t buzzerTurn_OFF_TimePeriod = PF_BUZZER_OFF_TIME;

extern volatile int16_t maxCellTemperature, minCellTemperature;
extern volatile uint8_t thermalRunawayStatus;
extern volatile uint8_t temp_60_Alarm_FaultStatus;
extern volatile uint8_t changeInTemperatureDetectionStatus;

void permanentFailAndSafetyStatus_LED_And_Buzzer_Indication(Struct_BQ769xx_Faults *BQ_Faults)
{
	(BQ_Faults->SafetyStatus == 1) ?  (SF_LED_Toggle()) : (SF_LED_Clear());
	(BQ_Faults->PermanentFail == 1) ? (PF_LED_Toggle()) : (PF_LED_Clear());

	/*PF_BuzzerAlertFlag = (BQ_Faults->PermanentFail == 1) ? 1 : 0;*/	/*Buzzer status update*/

	if(BQ_Faults->PermanentFail == 1)
	{
		PF_BuzzerAlertFlag = 1;
		buzzerTurn_ON_TimePeriod  = PF_BUZZER_ON_TIME;
		buzzerTurn_OFF_TimePeriod = PF_BUZZER_OFF_TIME;
	}
	else if((maxCellTemperature >= THERMAL_RUNAWAY_LEVEL_2_TEMP_THRSHLD) || thermalRunawayStatus || changeInTemperatureDetectionStatus || ((maxCellTemperature - minCellTemperature) >= (int16_t)THERMAL_RUNAWAY_FAULT_DELTA_TEMP_THR))
	{
		PF_BuzzerAlertFlag = 1;
		buzzerTurn_ON_TimePeriod  = 500;
		buzzerTurn_OFF_TimePeriod = 2000;
	}
	/*else if(maxCellTemperature >= (int16_t)AUDIO_VISUAL_ALARM_60_DEGREE_TEMP_THRSHLD)*/
	else if(temp_60_Alarm_FaultStatus == 1)
	{
		PF_BuzzerAlertFlag = 1;
		buzzerTurn_ON_TimePeriod  = 500;
		buzzerTurn_OFF_TimePeriod = 5000;
	}
	else
	{
		PF_BuzzerAlertFlag = 0;
		buzzerTurn_ON_TimePeriod = 0;
		buzzerTurn_OFF_TimePeriod = 3600000;/*Very high time OFF period to avoid false alarm in case any bug is there*/
	}
}
