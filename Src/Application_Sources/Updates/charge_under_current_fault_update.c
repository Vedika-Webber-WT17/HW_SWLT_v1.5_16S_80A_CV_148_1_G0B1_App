/*
 * charge_under_current_fault_update.c
 *
 *  Created on: 05-Aug-2021
 *      Author: Admin
 */

#include "charge_under_current_fault_update.h"

volatile Struct_Charge_Under_Current_Faults_Config chargeUnderCurrentFaultConfig = {
		.chargeUnderCurrentFaultTriggerMaxThreshold = CHG_UNDER_CURRENT_MAX_THRSHLD,
		.chargeUnderCurrentFaultTriggerMinThreshold = CHG_UNDER_CURRENT_MIN_THRSHLD,
		.chargeUnderCurrentFaultTriggerDelay		= CHG_UNDER_CURRENT_FAULT_TRIGGER_DELAY,
		.chargeUnderCurrentFaultRecoveryDelay		= CHG_UNDER_CURRENT_FAULT_RECOVER_DELAY
};

static Struct_Charge_Under_Current_Faults_Delay_Accumulator chargeUnderCurrentFaultDelayAaccumulator = {
		.faultTriggerDelayAccumulator	= -1,
		.faultRecoveryDelayAccumulator	= -1
};

volatile uint8_t chargeUnderCurrentFaultStatus;

 uint8_t analyseChargeUnderCurrentFault(uint8_t chargeUnderCurrentFaultStatus, int32_t currentValue, int32_t loopSpeed)
 {
 	if(chargeUnderCurrentFaultStatus == 0)
 	{
 		/*If the current is in the range between max threshold and min threshold then increment the accumulator*/
 		if( (currentValue >= chargeUnderCurrentFaultConfig.chargeUnderCurrentFaultTriggerMinThreshold) && (currentValue <= chargeUnderCurrentFaultConfig.chargeUnderCurrentFaultTriggerMaxThreshold))
 		{
 			/*if fault triggered, then check if first time fault triggered then set accumulator to zero otherwise increment it.*/
 			(chargeUnderCurrentFaultDelayAaccumulator.faultTriggerDelayAccumulator == -1) ?
 				(chargeUnderCurrentFaultDelayAaccumulator.faultTriggerDelayAccumulator = 0 ) : (chargeUnderCurrentFaultDelayAaccumulator.faultTriggerDelayAccumulator += loopSpeed);

 			if(chargeUnderCurrentFaultDelayAaccumulator.faultTriggerDelayAccumulator >= chargeUnderCurrentFaultConfig.chargeUnderCurrentFaultTriggerDelay)
 			{
 				chargeUnderCurrentFaultDelayAaccumulator.faultTriggerDelayAccumulator	= -1;
 				chargeUnderCurrentFaultDelayAaccumulator.faultRecoveryDelayAccumulator 	= -1;

 				chargeUnderCurrentFaultStatus = 1;		/*charge under current fault triggered*/
 			}
 			else
 			{
 				chargeUnderCurrentFaultStatus = 0;
 			}
 		}
 		else
 		{
 			/*check if already accumulator is incremented or not*/
 			if(chargeUnderCurrentFaultDelayAaccumulator.faultTriggerDelayAccumulator > -1)
 			{
 				(chargeUnderCurrentFaultDelayAaccumulator.faultTriggerDelayAccumulator < loopSpeed)  ?
 					chargeUnderCurrentFaultDelayAaccumulator.faultTriggerDelayAccumulator = -1 : (chargeUnderCurrentFaultDelayAaccumulator.faultTriggerDelayAccumulator -= loopSpeed ) ;
 			}

 			chargeUnderCurrentFaultStatus = 0;
 		}
 	}

 	else if(chargeUnderCurrentFaultStatus == 1)
 	{
		/*if fault recovery occurred then check if first time fault triggered then set accumulator to zero otherwise increment it.*/
		(chargeUnderCurrentFaultDelayAaccumulator.faultRecoveryDelayAccumulator == -1) ?
			(chargeUnderCurrentFaultDelayAaccumulator.faultRecoveryDelayAccumulator = 0 ) : (chargeUnderCurrentFaultDelayAaccumulator.faultRecoveryDelayAccumulator += loopSpeed);

		if(chargeUnderCurrentFaultDelayAaccumulator.faultRecoveryDelayAccumulator >= chargeUnderCurrentFaultConfig.chargeUnderCurrentFaultRecoveryDelay)
		{
			chargeUnderCurrentFaultDelayAaccumulator.faultTriggerDelayAccumulator	= -1;
			chargeUnderCurrentFaultDelayAaccumulator.faultRecoveryDelayAccumulator 	= -1;

			chargeUnderCurrentFaultStatus = 0;		/*over temperature fault recovered*/
		}
 	}
 	return chargeUnderCurrentFaultStatus;
 }
