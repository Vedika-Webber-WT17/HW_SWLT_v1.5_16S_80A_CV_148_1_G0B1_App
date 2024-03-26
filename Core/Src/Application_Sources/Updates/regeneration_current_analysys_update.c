/*
 * regeneration_current_analysys_update.c
 *
 *  Created on: Nov 14, 2022
 *      Author: Admin
 */

#include "bms_config.h"
#include "board_defines.h"
#include "main.h"

#define REGEN_CURRENT_DURING_CHG_FAULT_ALLLOW_TRGR_DELAY		0x00		/*In mSec*/
#define REGEN_CURRENT_DURING_CHG_FAULT_STOP_TRGR_DELAY			5000		/*In mSec*/

extern volatile Struct_BQ769xx_Faults BQ_Faults;
extern volatile uint8_t chargeRelatedFaultStatus;
extern volatile uint8_t dischargeRelatedFaultStatus;

/*Written by @analyzeRegenerationCurrent and read by @analyzeRegenerationCurrent*/
volatile uint8_t regenerationCurrentAllowStatus = 0;

static int32_t regenerationCurrentAllowAccumulator = -1;
static int32_t regenerationCurrentStopAccumulator = -1;

void analyzeRegenerationCurrent(int32_t current, int32_t loopSpeed)
{
	if(regenerationCurrentAllowStatus == 0)
	{
		if(/*(chargeRelatedFaultStatus == 1) && */(dischargeRelatedFaultStatus == 0) && (current <= DISCHARGE_CURRENT_THRESHOLD))
		{
			(regenerationCurrentAllowAccumulator == -1) ?
					(regenerationCurrentAllowAccumulator = 0) : (regenerationCurrentAllowAccumulator += loopSpeed);

			if(regenerationCurrentAllowAccumulator >= REGEN_CURRENT_DURING_CHG_FAULT_ALLLOW_TRGR_DELAY)
			{
				regenerationCurrentAllowStatus = 1;
				regenerationCurrentAllowAccumulator = -1;
				regenerationCurrentStopAccumulator = -1;
			}
		}
		else
		{
			regenerationCurrentAllowAccumulator = -1;
			regenerationCurrentStopAccumulator = -1;
		}
	}
	else
	{
		if(current > DISCHARGE_CURRENT_THRESHOLD)
		{
			(regenerationCurrentStopAccumulator == -1) ?
					(regenerationCurrentStopAccumulator = 0) : (regenerationCurrentStopAccumulator += loopSpeed);

			if(regenerationCurrentStopAccumulator >= REGEN_CURRENT_DURING_CHG_FAULT_STOP_TRGR_DELAY)
			{
				regenerationCurrentAllowStatus = 0;
				regenerationCurrentAllowAccumulator = -1;
				regenerationCurrentStopAccumulator = -1;
			}
		}
		else
		{
			regenerationCurrentStopAccumulator = -1;
		}
	}
}

