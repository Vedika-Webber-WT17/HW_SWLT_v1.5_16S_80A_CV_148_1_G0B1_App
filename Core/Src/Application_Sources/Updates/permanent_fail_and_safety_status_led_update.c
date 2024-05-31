

#include "bms_config.h"
#include "permanent_fail_and_safety_status_led_update.h"
#include "fault_and_recovery.h"

/*Variable Below is written by @permanentFailAndSafetyStatus_LED_And_Buzzer_Indication and read by @LPIT_ISR*/
volatile uint8_t PF_BuzzerAlertFlag = 0;

volatile int32_t buzzerTurn_ON_TimePeriod = PF_BUZZER_ON_TIME;
volatile int32_t buzzerTurn_OFF_TimePeriod = PF_BUZZER_OFF_TIME;

extern volatile int16_t maxCellTemperature, minCellTemperature;
extern volatile int16_t secondMaxCellTemperature;
extern volatile uint8_t thermalRunawayStatus;
extern volatile uint8_t highTemperatureAlarmStatus;

extern volatile Struct_Fault_Parameters highTemperatureAlarm_Config;
extern volatile uint8_t thermalRunawayMaxCellThreshold;
extern volatile uint8_t thermalRunaway_dT_Threshold;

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
	else if((maxCellTemperature >= thermalRunawayMaxCellThreshold) || thermalRunawayStatus || ((maxCellTemperature - secondMaxCellTemperature) >= thermalRunaway_dT_Threshold))
	{
		PF_BuzzerAlertFlag = 1;
		buzzerTurn_ON_TimePeriod  = 1250;
		buzzerTurn_OFF_TimePeriod = 3750;
	}
	else if((maxCellTemperature >= highTemperatureAlarm_Config.faultThreshold) || (highTemperatureAlarmStatus == 1))
	{
		PF_BuzzerAlertFlag = 1;
		buzzerTurn_ON_TimePeriod  = 1750;
		buzzerTurn_OFF_TimePeriod = 5250;
	}
	else
	{
		PF_BuzzerAlertFlag = 0;
		buzzerTurn_ON_TimePeriod = 0;
		buzzerTurn_OFF_TimePeriod = PF_BUZZER_OFF_TIME;
	}
}
