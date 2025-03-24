/*
 * thermal_runaway_analysys.c
 *
 *  Created on: Dec 1, 2022
 *      Author: Admin
 */

#include <stdint.h>

#include "bms_config.h"
#include "board_defines.h"

#include "fault_and_recovery.h"

/*written by @analyzeThermalRunaway and read by @analyzeThermalRunaway, @task_Handler,
 * @permanentFailAndSafetyStatus_LED_And_Buzzer_Indication, @SD_Card_DataUpdate*/
volatile uint8_t thermalRunawayStatus;

/*Written by @readUserConfigAndUpdateTo_BMS_Configuration and read by @analyzeThermalRunaway*/
volatile uint8_t thermalRunawayMaxCellThreshold	= THERMAL_RUNAWAY_MAX_TEMP_THRSHLD;
volatile uint8_t thermalRunaway_dT_Threshold	= THERMAL_RUNAWAY_DELTA_TEMP_THR;
volatile uint8_t thermalRunawayRecoveryThreshold = THERMAL_RUNAWAY_RECOVERY_THRESHOLD;
volatile int32_t thermalRunawayRecoveryDelay = THERMAL_RUNAWAY_RECOVERY_DELAY;
volatile int32_t thermalRunawayTriggerDelay = THERMAL_RUNAWAY_TRIGGER_DELAY;

static int32_t thermalRunawayFaultTriggerAccumulator = -1;
static int32_t thermalRunawayFaultRecoveryAccumulator = -1;

/**/
volatile Struct_Fault_Parameters highTemperatureAlarm_Config =
{
	.faultThreshold			= HIGH_TEMP_INDICATION_TRGR_THRSHLD,
	.faultTriggerDelay		= HIGH_TEMP_INDICATION_TRGR_DELAY,

	.recoveryThreshold_1	= HIGH_TEMP_INDICATION_RECOVERY_THRSHLD,
	.recoveryDelay_1		= BQ_PROT_RECOVERY_TIME,

	.recoveryThreshold_2	= HIGH_TEMP_INDICATION_RECOVERY_THRSHLD,
	.recoveryDelay_2		= BQ_PROT_RECOVERY_TIME
};

volatile Struct_Fault_Accumulators highTemperatureAlarm_Accumulator = { -1, -1, -1 };

/*Written by @task_Handler and read by @task_Handler, @send_BMS_DataToClientThrough_CAN, @permanentFailAndSafetyStatus_LED_And_Buzzer_Indication, @sendRuntimeDataToSerialMonitor*/
volatile uint8_t highTemperatureAlarmStatus;
/**/

extern volatile int16_t maxCellTemperature, minCellTemperature;
extern volatile int16_t secondMaxCellTemperature;

void analyzeThermalRunaway(int16_t maxCellTemp, int32_t loopSpeed)
{
	if(thermalRunawayStatus == 0)
	{
		if((maxCellTemperature >= thermalRunawayMaxCellThreshold) || ((maxCellTemperature - secondMaxCellTemperature) >= thermalRunaway_dT_Threshold))
		{
			thermalRunawayFaultTriggerAccumulator += (thermalRunawayFaultTriggerAccumulator == -1) ? 1 : loopSpeed;

			if(thermalRunawayFaultTriggerAccumulator >= thermalRunawayTriggerDelay)
			{
				thermalRunawayStatus = 1;

				thermalRunawayFaultTriggerAccumulator = -1;
			}
		}
		else if(thermalRunawayFaultTriggerAccumulator != -1)
		{
			(thermalRunawayFaultTriggerAccumulator >= loopSpeed) ? (thermalRunawayFaultTriggerAccumulator -= loopSpeed) : (thermalRunawayFaultTriggerAccumulator = -1);
		}
	}
	else
	{
		if((maxCellTemp <= thermalRunawayRecoveryThreshold) && ((maxCellTemperature - secondMaxCellTemperature) <= THERMAL_RUNAWAY_RECOVERY_DELTA_THR))
		{
			thermalRunawayFaultRecoveryAccumulator += (thermalRunawayFaultRecoveryAccumulator == -1) ? 1 : loopSpeed;

			if(thermalRunawayFaultRecoveryAccumulator >= thermalRunawayRecoveryDelay)
			{
				thermalRunawayFaultRecoveryAccumulator = -1;
				thermalRunawayStatus = 0;
			}
		}
		else if(thermalRunawayFaultRecoveryAccumulator != -1)
		{
			(thermalRunawayFaultRecoveryAccumulator >= loopSpeed) ? (thermalRunawayFaultRecoveryAccumulator -= loopSpeed) : (thermalRunawayFaultRecoveryAccumulator = -1);
		}
	}

	return;
}

