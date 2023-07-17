/*
 * thermal_runaway_analysys.c
 *
 *  Created on: Dec 1, 2022
 *      Author: Admin
 */

#include <stdint.h>

#include "bms_config.h"
#include "board_defines.h"

/*written by @analyzeThermalRunaway and read by @analyzeThermalRunaway, @task_Handler,
 * @permanentFailAndSafetyStatus_LED_And_Buzzer_Indication, @SD_Card_DataUpdate*/
volatile uint8_t thermalRunawayStatus;

/*Written by @ and read by @analyzeThermalRunaway*/
volatile uint8_t thermalRunawayThreshold = THERMAL_RUNAWAY_CHANGE_IN_TEMP_THRSHLD;
volatile uint32_t thermalRunawayRecoveryDelay = THERMAL_RUNAWAY_RECOVERY_DELAY;

static int16_t previousMaxCellTemp;

static int32_t thermalRunawayChangeInTimeThreshold = THERMAL_RUNAWAY_CHANGE_IN_TIME_THRSHLD;

/*Written by @analyzeThermalRunaway and read by @analyzeThermalRunaway, @send_BMS_DataToClientThrough_CAN,
 * @permanentFailAndSafetyStatus_LED_And_Buzzer_Indication, @sendRuntimeDataToSerialMonitor*/
volatile uint8_t changeInTemperatureDetectionStatus;
static int32_t changeInTemperatureAccumulator = -1;

static int32_t thermalRunawayFaultTriggerAccumulator = -1;
static int32_t thermalRunawayFaultRecoveryAccumulator = -1;

extern volatile int16_t maxCellTemperature, minCellTemperature;

uint8_t previousThermalRunawayStatus = 0;

/*written by @  and @send_BMS_DataToClientThrough_CAN*/
volatile uint32_t thermalRunawayEventCounter = 0;

void analyzeThermalRunaway(int16_t maxCellTemp, int32_t loopSpeed)
{
	static int32_t loopSpeedAccumulator = 0;

	if(thermalRunawayStatus == 0)
	{
		/******dT/dt section for thermal runaway detection start******/
		loopSpeedAccumulator += loopSpeed;

		if(loopSpeedAccumulator >= thermalRunawayChangeInTimeThreshold)
		{
			if((previousMaxCellTemp < maxCellTemp) && (maxCellTemp >= thermalRunawayThreshold))
			{
				changeInTemperatureAccumulator += (changeInTemperatureAccumulator == -1) ? 1 : loopSpeedAccumulator;
			}
			else if(changeInTemperatureAccumulator != -1)
			{
				(changeInTemperatureAccumulator >= loopSpeed) ? (changeInTemperatureAccumulator -= loopSpeed) : (changeInTemperatureAccumulator = -1);
			}

			if(changeInTemperatureAccumulator >= THERMAL_RUNAWAY_EVENT_ACCUMULATOR_THR)
			{
				changeInTemperatureAccumulator = -1;
				changeInTemperatureDetectionStatus = 1;
			}

			loopSpeedAccumulator = 0;
			previousMaxCellTemp = maxCellTemp;
		}
		/******dT/dt section for thermal runaway detection end******/

		if((maxCellTemperature > THERMAL_RUNAWAY_LEVEL_2_TEMP_THRSHLD) || (changeInTemperatureDetectionStatus == 1) || ((maxCellTemperature - minCellTemperature) >= (int16_t)THERMAL_RUNAWAY_FAULT_DELTA_TEMP_THR))
		{
			thermalRunawayFaultTriggerAccumulator += (thermalRunawayFaultTriggerAccumulator == -1) ? 1 : loopSpeed;

			if(thermalRunawayFaultTriggerAccumulator >= THERMAL_RUNAWAY_FAULT_TRIGGER_DELAY)
			{
				thermalRunawayStatus = 1;

				thermalRunawayFaultTriggerAccumulator = -1;
				changeInTemperatureDetectionStatus = 0;
			}
		}
		else if(thermalRunawayFaultTriggerAccumulator != -1)
		{
			(thermalRunawayFaultTriggerAccumulator >= loopSpeed) ? (thermalRunawayFaultTriggerAccumulator -= loopSpeed) : (thermalRunawayFaultTriggerAccumulator = -1);
		}
	}
	else
	{
		if(maxCellTemp < THERMAL_RUNAWAY_RECOVERY_THRESHOLD)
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

	/*Number of thermal runaway event is detected.*/
	if((previousThermalRunawayStatus != thermalRunawayStatus) && (thermalRunawayStatus == 1))
	{
		thermalRunawayEventCounter++;
	}
	previousThermalRunawayStatus = thermalRunawayStatus;

	return;
}

