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

/*Written by @analyzeRegenerationCurrent and read by @analyzeRegenerationCurrent*/
volatile uint8_t regenerationCurrentAllowStatus = 0;

static int32_t regenerationCurrentAllowAccumulator = -1;
static int32_t regenerationCurrentStopAccumulator = -1;

void analyzeRegenerationCurrent(int32_t current, int32_t loopSpeed)
{
	if(regenerationCurrentAllowStatus == 0)
	{
		if(((BQ_Faults.POV_Fault == 1) || (BQ_Faults.COV_Fault == 1) || (BQ_Faults.CHG_UC_Fault == 1) || (BQ_Faults.OTC_Fault == 1) || (BQ_Faults.UTC_Fault == 1) || (BQ_Faults.OCC_Fault == 1)) &&
				((BQ_Faults.PUV_Fault == 0) && (BQ_Faults.CUV_Fault == 0) && (BQ_Faults.OTD_Fault == 0) && (BQ_Faults.OTF_Fault == 0) && (BQ_Faults.UTF_Fault == 0) && (BQ_Faults.UTD_Fault == 0) && (BQ_Faults.OCD_Fault == 0)) &&
				(current <= DISCHARGE_CURRENT_THRESHOLD))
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
	}
}

