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
volatile uint32_t thermalRunawayRecoveryDelay = BQ_PROT_RECOVERY_TIME;

static int16_t previousMaxCellTemp = -50; /*Default initialization*/

static uint8_t thermalRunawayChangeInTempThreshold = THERMAL_RUNAWAY_CHANGE_IN_TEMP_PER_SEC;

static uint8_t changeInTemperatureDetectionStatus = 0;
static uint8_t changeInTemperatureCounter;

static int32_t thermalRunawayFaultTriggerAccumulator = -1;
static int32_t thermalRunawayFaultRecoveryAccumulator = -1;

extern volatile int16_t maxCellTemperature;

void analyzeThermalRunaway(int16_t maxCellTemp, int32_t loopSpeed)
{
	/*Initialization*/
	if(previousMaxCellTemp == -50)
	{
		previousMaxCellTemp = maxCellTemp;
	}

	/*For higher temperature, thermal runaway fault is enabled irrespective of any conditions*/
	if(maxCellTemperature > THERMAL_RUNAWAY_LEVEL_2_TEMP_THRSHLD)
	{
		thermalRunawayStatus = 1;
	}

	if(thermalRunawayStatus == 0)
	{
		if((changeInTemperatureDetectionStatus == 0) && (previousMaxCellTemp < maxCellTemp) && (maxCellTemp >= thermalRunawayThreshold))
		{
			changeInTemperatureDetectionStatus = 1;
		}
		else if((changeInTemperatureDetectionStatus == 1) && (previousMaxCellTemp < maxCellTemp) && (maxCellTemp >= thermalRunawayThreshold))
		{
			changeInTemperatureCounter++;
		}

		if(changeInTemperatureDetectionStatus == 1)
		{
			thermalRunawayFaultTriggerAccumulator += (thermalRunawayFaultTriggerAccumulator == -1) ? 1 : loopSpeed;

			if(thermalRunawayFaultTriggerAccumulator >= 1000/*mSec*/)
			{
				if(changeInTemperatureCounter >= thermalRunawayChangeInTempThreshold)
				{
					thermalRunawayStatus = 1;
				}

				thermalRunawayFaultTriggerAccumulator = -1;
				changeInTemperatureCounter = 0;
				changeInTemperatureDetectionStatus = 0;
			}
		}
	}
	else
	{
		if(maxCellTemp < thermalRunawayThreshold)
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

	previousMaxCellTemp = maxCellTemp;

	return;
}

