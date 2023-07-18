/*
 * current_exponential_smoothning_update.c
 *
 *  Created on: 24-Sep-2022
 *      Author: Dell
 */
#include "main.h"
#include "bms_config.h"

#define EXP_SMOOTHNING_MULTIPLICATION_FACTOR	(0.01)

static float previousOutPutSignalValue = 0;

static float presentOutputSignalValue = 0;

float exponentialSignalFilter(float presentInputSignalValue, int32_t loopSpeed)
{
	static int8_t exponentialSmoothStartStatus = 0;

	/*In first time take the forecast data(output signal) directly from demand data(input signal)*/
	if(exponentialSmoothStartStatus == 0)
	{
		presentOutputSignalValue = presentInputSignalValue;
		exponentialSmoothStartStatus = 1;
	}
	else
	{
		presentOutputSignalValue = previousOutPutSignalValue +
			(EXP_SMOOTHNING_MULTIPLICATION_FACTOR * (presentInputSignalValue - previousOutPutSignalValue));
	}


	previousOutPutSignalValue = presentOutputSignalValue;
	return presentOutputSignalValue;
}
