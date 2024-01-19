/************************************************
*	Developer	:Jyoti Ranjan Swain				*
*	Project		:Cell Balance			 		*
*	Start		:12-12-2020						*
*	complete	:								*
*	Controller	:S32K144UAVLL/S32K144_100		*
*	File		:cellBalancingDriver.h			*
*		##WEBBER ELECTRO CORP##					*
*												*
*												*
************************************************/

#ifndef CELLBALANCING_UPDATE_H_
#define CELLBALANCING_UPDATE_H_

#include <stdint.h>
#include "wec_std_library.h"

#include "bms_config.h"

typedef struct
{
	int16_t maxVoltThreshold;								/*The threshold for the maximum cell voltage, above which cell balance starts*/
	int16_t minVoltThreshold;								/*The threshold for the minimum cell voltage, below which cell balance stops*/
	int16_t startDelta;									/*The difference between max cell and min cell voltage, if the difference exceeds the @minDelta then balance all the cells above @stopDelta from minimum cell voltage*/
	int16_t stopDelta;										/*The difference between max cell and min cell voltage, if the difference falls below @stopDelta threshold, stop cell balance*/
	int32_t balancingON_Time;
	int32_t balancingOFF_Time;
	uint8_t  noOfCellUsed;

} Struct_Cell_Balance_Config;

typedef struct
{
	uint8_t 	balanceFlag[BMS_MAX_CELL_CAPACITY];		/*cell balance status buffer, every member of the buffer contains respective call balance status*/
	int32_t 	dutyCycleCurrentValue;					/*It contains the present time stamp of the balance period, either it is of ON-time period or OFF-time period*/
	uint8_t 	balanceOFF_PeriodFlag ;
	uint8_t 	balanceON_PeriodFlag;
	uint8_t 	cellBalanceActiveFlag;					/*This flag is set if all condition satisfied for cell balance. If set cell balance is allowed*/
} Struct_Cell_Balance_Status;

typedef struct
{
	int16_t referenceCellVoltage;						/*consider maximum cell voltage as reference cell and it's flag remain turn ON though out the complete cycle*/
	int8_t referenceCellIndex;							/*Buffer index number maximum cell voltage*/

	int8_t lastAdjacentFlagSetStatus;					/*It indicates if the previous adjacent cell balance flag is set or not.*/

	int8_t switchCellBalanceCompleteFlag;				/*It indicates that cell balance is already switched and rest required cell balance is turn ON, ,no need to switch again and again in single cycle*/

} Struct_balance_Filter_Status;

extern volatile Struct_Cell_Balance_Config cellBalanceConfig;
extern volatile Struct_Cell_Balance_Status  cellBalanceStatus;

/*FUNCTION**********************************************************************
 * Function Name : balanceCellVoltage
 * Description   : Check and set the flags of every individual cell if the respective cell balance condition was met.
 * @param cellVoltage_Structure : contain cell voltages and no of cell used.
 * @param configStruct			: contain cell balance configuration.
 * @param balanceStatus			: contain flag buffer for each cell balance status.
 * @param loopSpeed				: it holds the time taken to call the function in each cycle
 *END**************************************************************************/
int16_t balanceCellVoltage(const int16_t * cellVoltage, const  Struct_Cell_Balance_Config * configStruct, \
													Struct_Cell_Balance_Status * balancingStatus, int32_t loopSpeed);


#endif /* CELLBALANCING_UPDATE_H_ */





