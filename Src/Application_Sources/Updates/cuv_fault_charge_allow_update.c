/*
 * cuv_fault_charge_allow_update.c
 *
 *  Created on: May 27, 2022
 *      Author: Admin
 */

#include "bms_config.h"
#include "board_defines.h"
#include "bq769xx.h"
#include "cuv_fault_charge_allow_update.h"

extern volatile Struct_BQ769xx_Faults BQ_Faults;
extern volatile uint16_t charger_ACK_Status;

uint8_t CUV_FaultChargeAllowCycle(uint8_t chargeAllowStatus, int32_t current, int32_t loopSpeed)
{
	static uint8_t CUV_ChargeAllowPeriod = OFF_PERIOD;
	static int32_t CUV_ChargeAllowTimeAccumulator = -1;

	if((current >= (int32_t)DISCHARGE_CURRENT_THRESHOLD) && ((BQ_Faults.CUV_Fault == 1) || (BQ_Faults.PUV_Fault == 1) || (charger_ACK_Status == 0)) &&
			((BQ_Faults.POV_Fault | BQ_Faults.COV_Fault | BQ_Faults.OCC_Fault | BQ_Faults.SCD_Fault | BQ_Faults.OTF_Fault | BQ_Faults.UTF_Fault |
			BQ_Faults.OTINT_Fault | BQ_Faults.OTD_Fault | BQ_Faults.OTC_Fault | BQ_Faults.UTINT_Fault | BQ_Faults.UTD_Fault |
			BQ_Faults.UTC_Fault | BQ_Faults.OCDL_Fault | BQ_Faults.SCDL_Fault | BQ_Faults.OCD_Fault | BQ_Faults.CHG_UC_Fault |
			BQ_Faults.UTF_Fault | BQ_Faults.reverseCurrentFault | BQ_Faults.PermanentFail) == 0))
	{
		CUV_ChargeAllowTimeAccumulator += (CUV_ChargeAllowTimeAccumulator == -1) ? 1 : loopSpeed;

		if(current >= (int32_t)CHARGE_CURRENT_THRESHOLD)	/*Avoid @OFF_PERIOD in charging mode.*/
		{
			CUV_ChargeAllowTimeAccumulator = -1;
			CUV_ChargeAllowPeriod = ON_PERIOD;
		}
		else if(CUV_ChargeAllowTimeAccumulator <= (int32_t)CHARGE_ALLOW_DURING_CUV_FAULT_OFF_DURATION)
		{
			CUV_ChargeAllowPeriod = OFF_PERIOD;
		}
		else if(CUV_ChargeAllowTimeAccumulator <= (int32_t)(CHARGE_ALLOW_DURING_CUV_FAULT_OFF_DURATION + CHARGE_ALLOW_DURING_CUV_FAULT_ON_DURATION))
		{
			CUV_ChargeAllowPeriod = ON_PERIOD;
		}
		else
		{
			CUV_ChargeAllowTimeAccumulator = 0;
			CUV_ChargeAllowPeriod = OFF_PERIOD;
		}

		chargeAllowStatus = (CUV_ChargeAllowPeriod == OFF_PERIOD) ? 0 : 1;
	}
	else
	{
		chargeAllowStatus = 0;
		CUV_ChargeAllowTimeAccumulator = -1;
		CUV_ChargeAllowPeriod = OFF_PERIOD;
	}

	return chargeAllowStatus;
}
