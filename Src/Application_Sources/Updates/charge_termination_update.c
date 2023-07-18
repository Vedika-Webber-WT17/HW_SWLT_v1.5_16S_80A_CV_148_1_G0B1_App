/*
 * charge_termination_update.c
 *
 *  Created on: 17-May-2021
 *      Author: Admin
 */

#include "bq769xx.h"
#include "charge_termination_update.h"
#include "state_update.h"

/*It is read by @PendSV_Handler*/
volatile Struct_Charge_Termination_Config chargeTerminationConfig = {
		.ChargeCurrentTaperingThershold 					= CHG_TERMINATION_CURRENT_TAPERING_THRSHLD,
		.minCellThreshold									= CHG_TERMINATION_MIN_CELL_VOLT
};

/*It is written by @PendSV_Handler, read by @PendSV_Handler*/
volatile Struct_Charge_Termination_Accumulator chargeTerminationAccumulator = {
		.maxMinCellVoltDifferenceAccumulatedTime		= -1,
		.triggerDelayAccumulator						= -1
};

volatile uint8_t chargeTerminationStatus;				/*It is written by @PendSV_Handler, read by @PendSV_Handler and @BMS_PresentStateCheckAndUpdate*/

volatile uint8_t Ah_BasedchargeTerminationStatus;				/*It is written by @checkAndUpdatefilteredChargeTerminationCondition, read by @BMS_SOC_Update*/

extern volatile Struct_BMS_CellVolt_And_Current cellVoltageAndCurrent;

extern volatile int32_t controllerAccumulatedCharge;

void checkAndUpdateChargeTerminationCondition(uint8_t *chargeTerminationStatus, uint8_t presentStateStatus, int32_t currentValue, int16_t minCellVolt,
		Struct_Charge_Termination_Config chargeTerminationConfig, Struct_Charge_Termination_Accumulator * chargeTerminationAccumulator, int32_t loopSpeed)
{
	if(*chargeTerminationStatus == 0)
	{
		/*voltage and current based termination*/
		if( (currentValue >= CHARGE_CURRENT_THRESHOLD) && (currentValue <= chargeTerminationConfig.ChargeCurrentTaperingThershold)
			&& (minCellVolt >= chargeTerminationConfig.minCellThreshold) )
		{
			chargeTerminationAccumulator->triggerDelayAccumulator += (chargeTerminationAccumulator->triggerDelayAccumulator == -1) ? 1 : loopSpeed;

			if(chargeTerminationAccumulator->triggerDelayAccumulator >= CHG_TERMINATION_TRIGGER_DELAY)
			{
				chargeTerminationAccumulator->triggerDelayAccumulator = -1;
				*chargeTerminationStatus = 1;
			}
		}
		/*Capacity based and voltage based termination*/
		else if((cellVoltageAndCurrent.CC2_Current >= CHARGE_CURRENT_THRESHOLD) &&
				(controllerAccumulatedCharge >= CHG_TERMINATION_AH_BASED_CAPACITY_THR) && (minCellVolt >= (chargeTerminationConfig.minCellThreshold - 50)))
		{
			chargeTerminationAccumulator->triggerDelayAccumulator += (chargeTerminationAccumulator->triggerDelayAccumulator == -1) ? 1 : loopSpeed;

			if(chargeTerminationAccumulator->triggerDelayAccumulator >= CHG_TERMINATION_TRIGGER_DELAY)
			{
				chargeTerminationAccumulator->triggerDelayAccumulator = -1;
				*chargeTerminationStatus = 1;
				Ah_BasedchargeTerminationStatus = 1;
			}
		}
		else if(chargeTerminationAccumulator->triggerDelayAccumulator != -1)
		{
			(chargeTerminationAccumulator->triggerDelayAccumulator > -1) ? (chargeTerminationAccumulator->triggerDelayAccumulator -= loopSpeed) : (chargeTerminationAccumulator->triggerDelayAccumulator = -1);
		}
	}

	else if(*chargeTerminationStatus == 1)
	{
		if(( presentStateStatus == DISCHARGE_STATE ) || ( presentStateStatus == IDLE_STATE ))
		{
			*chargeTerminationStatus = 0;				/*After clear this flag, BMS again can start charge to battery pack*/
			Ah_BasedchargeTerminationStatus = 0;
		}
	}

	return;
}
