
/*
 * BodyDiodeThreshold.h
 *
 *  Created on: 12-Apr-2021
 *      Author: Admin
 */

#ifndef BODYDIODE_PROTECTION_UPDATE_H_

#define BODYDIODE_PROTECTION_UPDATE_H_

#include <stdint.h>

#if (BODY_DIODE_FEATURE_STATUS == FEATURE_ENABLE)

typedef struct												/*structure for body diode protection configuration*/
{
	int32_t charge_FET_BodyDiodeThreshold;
	int32_t charge_FET_BodyDiodeTriggerDelay;				/*If the current value persists above the @charge_FET_BodyDiodeThreshold for the time assigned to it, CHGFET will turn ON*/

	int32_t discharge_FET_BodyDiodeThreshold;
	int32_t discharge_FET_BodyDiodeTriggerDelay;			/*If the current value persists below the @discharge_FET_BodyDiodeThreshold for the time assigned to it, DSGFETs will turn OFF*/
} Struct_FET_Body_Diode_Protection_Config;

typedef struct												/*structure for body diode protection Accumulator*/
{
	int32_t  charge_FET_BodyDiodeAccumulator;				/*Accumulates the time for current value above @charge_FET_BodyDiodeThreshold*/
	int32_t  discharge_FET_BodyDiodeAccumulator;			/*Accumulates the time for current value below @discharge_FET_BodyDiodeThreshold*/
} Struct_FET_Body_Diode_Protection_Accumulator;

typedef struct												/*structure for body diode protection present status*/
{
	uint8_t charge_FET_BodyDiodeProtectionStatus;
	uint8_t discharge_FET_BodyDiodeProtectionStatus;
} Struct_FET_Body_Diode_Protection_Status;

extern volatile Struct_FET_Body_Diode_Protection_Status bodyDiodeProtectionStatus;

/*FUNCTION**********************************************************************
 * Function Name 				: analyseBodyDiodeProtection
 * Description   				: This function is used to enable or disable body diode protection for FET(CHGFET and DSGFET)
 * @param signalValue		  	: current is used to compare with body diode protection threshold
 * @param bodyDiodeStatus  		: structure holds status for body diode protection enabled or not
 * @param  loopSpeed		  	: it holds the time taken to call the function in each cycle
 *END**************************************************************************/
void analyseBodyDiodeProtection(int32_t signalValue, Struct_FET_Body_Diode_Protection_Status *bodyDiodeStatus , int32_t loopSpeed);

#endif /*BODY_DIODE_FEATURE_STATUS*/

#endif /* BODYDIODE_PROTECTION_UPDATE_H_ */
