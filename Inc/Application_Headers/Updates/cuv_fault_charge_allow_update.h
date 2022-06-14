/*
 * cuv_fault_charge_allow_update.h
 *
 *  Created on: May 27, 2022
 *      Author: Admin
 */

#ifndef INC_APPLICATION_HEADERS_UPDATES_CUV_FAULT_CHARGE_ALLOW_UPDATE_H_
#define INC_APPLICATION_HEADERS_UPDATES_CUV_FAULT_CHARGE_ALLOW_UPDATE_H_

#include <stdint.h>

typedef enum
{
	OFF_PERIOD = 0,
	ON_PERIOD
}Enum_Charge_Allow_During_CUV_State;

uint8_t CUV_FaultChargeAllowCycle(uint8_t chargeAllowStatus, int32_t current, int32_t loopSpeed);

#endif /* INC_APPLICATION_HEADERS_UPDATES_CUV_FAULT_CHARGE_ALLOW_UPDATE_H_ */
