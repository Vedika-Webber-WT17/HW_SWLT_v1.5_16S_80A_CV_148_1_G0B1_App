/*
 * BodyDiodeThreshold.c
 *
 *  Created on: 12-Apr-2021
 *      Author: Admin
 */

#include "bodydiode_protection_update.h"
#include "bms_config.h"

static const Struct_FET_Body_Diode_Protection_Config bodyDiodeProtectionConfig = {
						.charge_FET_BodyDiodeThreshold 				= CHG_FET_BODY_DIODE_THRESHOLD,
						.charge_FET_BodyDiodeTriggerDelay 			= CHG_FET_BODY_DIODE_TRIGGER_DELAY,
						.discharge_FET_BodyDiodeThreshold			= DSG_FET_BODY_DIODE_THRESHOLD,
						.discharge_FET_BodyDiodeTriggerDelay		= DSG_FET_BODY_DIODE_TRIGGER_DELAY
};

/*Initial value of the accumulator is set to -1 to increment its value till the trigger delay. It gives an accurate time gap*/
static Struct_FET_Body_Diode_Protection_Accumulator bodyDiodeProtectionAccumulator 	= {
						.charge_FET_BodyDiodeAccumulator 		= -1,
						.discharge_FET_BodyDiodeAccumulator 	= -1,
};

/*It is written by @PendSV_Handler, read by @PendSV_Handler, @start_BMS, @PORT_IRQHandler and @segger_PrintFunction*/
volatile Struct_FET_Body_Diode_Protection_Status bodyDiodeProtectionStatus = {
		.charge_FET_BodyDiodeProtectionStatus 		= 0,
		.discharge_FET_BodyDiodeProtectionStatus	= 0
};

void analyseBodyDiodeProtection(int32_t signalValue, Struct_FET_Body_Diode_Protection_Status *bodyDiodeStatus, int32_t loopSpeed)
{
	/*************charge body diode section start***********/

	if(bodyDiodeStatus->charge_FET_BodyDiodeProtectionStatus == 0)
	{
		/*If the current value is below the threshold then the condition was met to enable the body diode protection*/
		if(signalValue <= bodyDiodeProtectionConfig.charge_FET_BodyDiodeThreshold)
		{
			/*For the first time, the current value reaches the threshold, set the accumulator to zero otherwise increment it with loop count.*/
			(bodyDiodeProtectionAccumulator.charge_FET_BodyDiodeAccumulator == -1) ? (bodyDiodeProtectionAccumulator.charge_FET_BodyDiodeAccumulator = 0 ) :
																		(bodyDiodeProtectionAccumulator.charge_FET_BodyDiodeAccumulator += loopSpeed);

			if(bodyDiodeProtectionAccumulator.charge_FET_BodyDiodeAccumulator >= bodyDiodeProtectionConfig.charge_FET_BodyDiodeTriggerDelay)
			{
				bodyDiodeStatus->charge_FET_BodyDiodeProtectionStatus = 1;	/*Turn ON charge body diode protection*/
			}

			else if(bodyDiodeProtectionAccumulator.charge_FET_BodyDiodeAccumulator < bodyDiodeProtectionConfig.charge_FET_BodyDiodeTriggerDelay)
			{
				bodyDiodeStatus->charge_FET_BodyDiodeProtectionStatus = 0;
			}
		}

		else if(signalValue > bodyDiodeProtectionConfig.charge_FET_BodyDiodeThreshold)
		{
			/*Now the current value is above the threshold if the accumulator has already incremented then decrement it*/
			if(bodyDiodeProtectionAccumulator.charge_FET_BodyDiodeAccumulator > -1)
			{
				bodyDiodeProtectionAccumulator.charge_FET_BodyDiodeAccumulator < loopSpeed ? bodyDiodeProtectionAccumulator.charge_FET_BodyDiodeAccumulator = -1 :
																			(bodyDiodeProtectionAccumulator.charge_FET_BodyDiodeAccumulator -= loopSpeed ) ;
			}
		}
	}

	else if(bodyDiodeStatus->charge_FET_BodyDiodeProtectionStatus == 1)
	{
		/*If the current value is above the threshold then the condition didn't meet to enable the body diode protection*/
		if( signalValue > bodyDiodeProtectionConfig.charge_FET_BodyDiodeThreshold )
		{
			/*If the accumulator has already incremented then decrement it*/
			if(bodyDiodeProtectionAccumulator.charge_FET_BodyDiodeAccumulator > -1)
			{
				bodyDiodeProtectionAccumulator.charge_FET_BodyDiodeAccumulator < loopSpeed ? bodyDiodeProtectionAccumulator.charge_FET_BodyDiodeAccumulator = -1 :
																			( bodyDiodeProtectionAccumulator.charge_FET_BodyDiodeAccumulator -= loopSpeed ) ;
			}
			else
			{
				bodyDiodeStatus->charge_FET_BodyDiodeProtectionStatus = 0;
			}
		}
	}
	/*************charge body diode section end***********/


	/*************discharge body diode section start***********/
	if(bodyDiodeStatus->discharge_FET_BodyDiodeProtectionStatus == 0)
	{
		/*If the current value is above the threshold then the condition was met to enable the body diode protection*/
		if(signalValue >= bodyDiodeProtectionConfig.discharge_FET_BodyDiodeThreshold)
		{
			/*For the first time, the current value reaches the threshold, set the accumulator to zero otherwise increment it with loop count.*/
			(bodyDiodeProtectionAccumulator.discharge_FET_BodyDiodeAccumulator == -1) ? (bodyDiodeProtectionAccumulator.discharge_FET_BodyDiodeAccumulator = 0 ) :
																		(bodyDiodeProtectionAccumulator.discharge_FET_BodyDiodeAccumulator += loopSpeed);

			if(bodyDiodeProtectionAccumulator.discharge_FET_BodyDiodeAccumulator >= bodyDiodeProtectionConfig.discharge_FET_BodyDiodeTriggerDelay)
			{

				bodyDiodeStatus->discharge_FET_BodyDiodeProtectionStatus = 1;	/*Turn ON discharge body diode protection*/
			}

			else if(bodyDiodeProtectionAccumulator.discharge_FET_BodyDiodeAccumulator < bodyDiodeProtectionConfig.discharge_FET_BodyDiodeTriggerDelay)
			{
				bodyDiodeStatus->discharge_FET_BodyDiodeProtectionStatus = 0;
			}
		}

		else if(signalValue < bodyDiodeProtectionConfig.discharge_FET_BodyDiodeThreshold)
		{
			/*Now the current value is below the threshold if the accumulator has already incremented then decrement it*/
			if(bodyDiodeProtectionAccumulator.discharge_FET_BodyDiodeAccumulator > -1)
			{
				/*just decrement accumulated value */
				bodyDiodeProtectionAccumulator.discharge_FET_BodyDiodeAccumulator < loopSpeed ? bodyDiodeProtectionAccumulator.discharge_FET_BodyDiodeAccumulator = -1 :
																			(bodyDiodeProtectionAccumulator.discharge_FET_BodyDiodeAccumulator -= loopSpeed ) ;
			}
		}
	}

	else if(bodyDiodeStatus->discharge_FET_BodyDiodeProtectionStatus == 1)
	{
		/*If the current value is below the threshold then the condition didn't meet to enable the body diode protection*/
		if( signalValue < bodyDiodeProtectionConfig.discharge_FET_BodyDiodeThreshold )
		{
			/*If the accumulator has already incremented then decrement it*/
			if(bodyDiodeProtectionAccumulator.discharge_FET_BodyDiodeAccumulator > -1)
			{
				bodyDiodeProtectionAccumulator.discharge_FET_BodyDiodeAccumulator < loopSpeed ? bodyDiodeProtectionAccumulator.discharge_FET_BodyDiodeAccumulator = -1 :
																			( bodyDiodeProtectionAccumulator.discharge_FET_BodyDiodeAccumulator -= loopSpeed ) ;
			}
			else
			{
				bodyDiodeStatus->discharge_FET_BodyDiodeProtectionStatus = 0;
			}
		}
	}
	/*************discharge body diode section end***********/
	return;
}
