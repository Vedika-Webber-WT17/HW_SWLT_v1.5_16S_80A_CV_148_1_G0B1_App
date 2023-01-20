/*
 * cuv_fault_charge_allow_update.c
 *
 *  Created on: May 27, 2022
 *      Author: Admin
 */

#include "charge_allow_update.h"
#include "bms_config.h"
#include "board_defines.h"
#include "bq769xx.h"

#if (CHARGE_ALLOW_ON_DURATION != 0)

extern volatile Struct_BQ769xx_Faults BQ_Faults;
extern volatile uint8_t chargerConnectionStatus;
extern volatile uint8_t chargeRelatedFaultStatus;

uint8_t chargeAllowAnalyze(uint8_t chargeAllowStatus, int32_t current, int32_t loopSpeed)
{
	static uint8_t chargeAllowPeriod = OFF_PERIOD;
	static int32_t chargeAllowTimeAccumulator = -1;

	if((current >= (int32_t)DISCHARGE_CURRENT_THRESHOLD) && (chargerConnectionStatus == 1) && (chargeRelatedFaultStatus == 0) &&
			((BQ_Faults.SCD_Fault | BQ_Faults.reverseCurrentFault | BQ_Faults.PermanentFail) == 0))
	{
		chargeAllowTimeAccumulator += (chargeAllowTimeAccumulator == -1) ? 1 : loopSpeed;

		if(current >= (int32_t)CHARGE_CURRENT_THRESHOLD)	/*Avoid @OFF_PERIOD in charging mode.*/
		{
			chargeAllowTimeAccumulator = -1;
			chargeAllowPeriod = ON_PERIOD;
		}
		else if(chargeAllowTimeAccumulator <= (int32_t)CHARGE_ALLOW_OFF_DURATION)
		{
			chargeAllowPeriod = OFF_PERIOD;
		}
		else if(chargeAllowTimeAccumulator <= (int32_t)(CHARGE_ALLOW_OFF_DURATION + CHARGE_ALLOW_ON_DURATION))
		{
			chargeAllowPeriod = ON_PERIOD;
		}
		else
		{
			chargeAllowTimeAccumulator = 0;
			chargeAllowPeriod = OFF_PERIOD;
		}

		chargeAllowStatus = (chargeAllowPeriod == OFF_PERIOD) ? 0 : 1;
	}
	else
	{
		chargeAllowStatus = 0;
		chargeAllowTimeAccumulator = -1;
		chargeAllowPeriod = OFF_PERIOD;
	}

	return chargeAllowStatus;
}
#endif
