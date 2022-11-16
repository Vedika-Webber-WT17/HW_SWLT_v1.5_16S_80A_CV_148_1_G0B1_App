/*
 * permanent_fail_and_safety_status_led_update.h
 *
 *  Created on: 07-Jul-2021
 *      Author: Admin
 */

#ifndef APPLICATION_HEADERS_UPDATES_PERMANENT_FAIL_AND_SAFETY_STATUS_LED_UPDATE_H_
#define APPLICATION_HEADERS_UPDATES_PERMANENT_FAIL_AND_SAFETY_STATUS_LED_UPDATE_H_

#include "board_defines.h"
#include "wec_std_library.h"

#if 0
typedef enum
{
    HEART_BEAT_LED      = 0,
    COV_FAULT_LED       = 1,
	CUV_FAULT_LED       = 2,
    OCD_FAULT_LED       = 3,
    OCDL_FAULT_LED      = 4,
    OCC_FAULT_LED       = 5,
    SCD_FAULT_LED       = 6,
    SCDL_FAULT_LED      = 7,

    OTF_FAULT_LED       = 8,
    OTINT_FAULT_LED     = 9,
    OTD_OTC_FAULT_LED   = 10,
    UTINT_FAULT_LED     = 11,
    UTD_UTC_FAULT_LED   = 12,
	CHG_UC_FAULT_LED	= 13,
								/*POV and PUV are not added because of LED bit limit is reached*/
    SUV_PF_LED          = 17,
    SOV_PF_LED          = 18,
    CFETF_PF_LED        = 19,
    DFETF_PF_LED        = 20,
	SCDL_PF_LED         = 21,
    OCDL_PF_LED         = 22,

	PermanentFail       = 23,
    SafetyStatus        = 24

}Enum_BMS_Fault_LED_Status;
#endif

void permanentFailAndSafetyStatus_LED_And_Buzzer_Indication(Struct_BQ769xx_Faults *BQ_Faults);

#endif /* APPLICATION_HEADERS_UPDATES_PERMANENT_FAIL_AND_SAFETY_STATUS_LED_UPDATE_H_ */
