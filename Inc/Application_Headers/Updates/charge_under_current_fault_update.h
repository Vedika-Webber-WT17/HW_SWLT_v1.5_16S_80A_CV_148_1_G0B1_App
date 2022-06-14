/*
 * charge_under_current_fault_update.h
 *
 *  Created on: 05-Aug-2021
 *      Author: Admin
 */

#ifndef APPLICATION_HEADERS_UPDATES_CHARGE_UNDER_CURRENT_FAULT_UPDATE_H_
#define APPLICATION_HEADERS_UPDATES_CHARGE_UNDER_CURRENT_FAULT_UPDATE_H_

#include <stdint.h>

#include "bms_config.h"

typedef struct
{
	int32_t chargeUnderCurrentFaultTriggerMaxThreshold;		/*In mA*/
	int32_t chargeUnderCurrentFaultTriggerMinThreshold;		/*In mA*/
	int32_t chargeUnderCurrentFaultTriggerDelay;			/*In mSec*/
	int32_t chargeUnderCurrentFaultRecoveryDelay;			/*In mSec*/

} Struct_Charge_Under_Current_Faults_Config;

typedef struct
{
	int32_t faultTriggerDelayAccumulator;					/*In mSec*/
	int32_t faultRecoveryDelayAccumulator;					/*In mSec*/

} Struct_Charge_Under_Current_Faults_Delay_Accumulator;

extern volatile uint8_t chargeUnderCurrentFaultStatus;

uint8_t analyseChargeUnderCurrentFault(uint8_t, int32_t, int32_t);

#endif /* APPLICATION_HEADERS_UPDATES_CHARGE_UNDER_CURRENT_FAULT_UPDATE_H_ */
