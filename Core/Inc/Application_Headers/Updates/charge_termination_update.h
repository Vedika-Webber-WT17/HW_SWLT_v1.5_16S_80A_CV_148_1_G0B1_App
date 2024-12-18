/*
 * charge_termination_update.h
 *
 *  Created on: 17-May-2021
 *      Author: Admin
 */

#ifndef APPLICATION_HEADERS_UPDATES_CHARGE_TERMINATION_UPDATE_H_
#define APPLICATION_HEADERS_UPDATES_CHARGE_TERMINATION_UPDATE_H_

#include "bms_config.h"
#include <stdint.h>

typedef struct
{
	//int32_t ChargeCurrentTaperingThershold;

	int16_t minCellThreshold;

} Struct_Charge_Termination_Config;

typedef struct
{
	int32_t maxMinCellVoltDifferenceAccumulatedTime;
	int32_t triggerDelayAccumulator;

} Struct_Charge_Termination_Accumulator;

extern volatile uint8_t chargeTerminationStatus;

extern volatile Struct_Charge_Termination_Config chargeTerminationConfig;

extern volatile Struct_Charge_Termination_Accumulator chargeTerminationAccumulator;

/*FUNCTION**********************************************************************
 * Function Name : checkAndUpdateChargeTerminationCondition
 * Description   : It check charge termination condition for BMS to stop charging after full charge.
 * @param chargeTerminationStatus 	  		: this flag indicates termination condition is triggered or not, if set that means termination condition met.
 * @param presentStateStatus	  			: BMS present state status
 * @param currentValue	  					: current(mAmp) value.
 * @param minCellVolt						: minimum cell voltage.
 * @param chargeTerminationConfig			: Configuration structure holds charge termination config. value.
 * @param chargeTerminationAccumulator		:
 * @param  loopSpeed		  				: it holds the time is taken to call the function in each cycle
 *END**************************************************************************/
void checkAndUpdateChargeTerminationCondition(uint8_t *chargeTerminationStatus, uint8_t presentStateStatus, int32_t currentValue, int16_t minCellVolt,
		Struct_Charge_Termination_Config chargeTerminationConfig, Struct_Charge_Termination_Accumulator * chargeTerminationAccumulator, int32_t loopSpeed);

#endif /* APPLICATION_HEADERS_UPDATES_CHARGE_TERMINATION_UPDATE_H_ */
