/************************************************
*	Developer	:Jyoti Ranjan Swain				*
*	Project		:Cell Balance			 		*
*	Start		:12-12-2020						*
*	complete	:								*
*	Controller	:S32K144UAVLL/S32K144_100		*
*	File		:cellBalancingDriver.c			*
*		##WEBBER ELECTRO CORP##					*
*												*
*												*
************************************************/

#include "board_defines.h"
#include "cellbalancing_update.h"
#include "state_update.h"

/*It is written by @BMS_PresentStateCheckAndUpdate, @PendSV_Handler and @updateUserConfigTo_EEPROM,
 * 		read by @terminalPrintFunction, @PendSV_Handler and @updateUserConfigTo_EEPROM*/
volatile Struct_Cell_Balance_Config cellBalanceConfig = {
									.maxVoltThreshold	= CB_CHG_MAXTH,			/*In mVolt, Assign a high cell voltage value just to avoid fault cell balance, if the run time threshold update  is missed*/
									.minVoltThreshold	= CB_CHG_MINTH,
									.startDelta			= CB_CHG_START_DELTA,
									.stopDelta			= CB_CHG_STOP_DELTA,
									.balancingON_Time 	= CHG_BALANCE_ON_TIME,
									.balancingOFF_Time 	= CHG_BALANCE_OFF_TIME,
									.noOfCellUsed 		= BMS_MAX_CELL_CAPACITY
								 };

///*read by @BMS_PresentStateCheckAndUpdate  and written by @readFrom_EEPROM_AndUpdate_BMS_Config*/
//volatile Struct_Cell_Balance_Config EEPROM_ChargeCellBalanceConfig = {
//									.maxVoltThreshold	= CB_CHG_MAXTH,			/*In mVolt, Assign a high cell voltage value just to avoid fault cell balance, if the run time threshold update  is missed*/
//									.minVoltThreshold	= CB_CHG_MINTH,
//									.startDelta			= CB_CHG_START_DELTA,
//									.stopDelta			= CB_CHG_STOP_DELTA,
//									.balancingON_Time 	= CHG_BALANCE_ON_TIME,
//									.balancingOFF_Time 	= CHG_BALANCE_OFF_TIME,
//									.noOfCellUsed 		= BMS_MAX_CELL_CAPACITY
//								 };

/*It is written by @PendSV_Handler,	read by @segger_PrintFunction, @PendSV_Handler*/
volatile Struct_Cell_Balance_Status  cellBalanceStatus = {
									.balanceFlag 			= {0},
									.dutyCycleCurrentValue 	= 0,
									.balanceOFF_PeriodFlag 	= 0,
									.balanceON_PeriodFlag 	= 0,
									.cellBalanceActiveFlag	= 0
};

static Struct_balance_Filter_Status cellBalanceFilterStatus =
{
		.referenceCellIndex             = -1,
		.lastAdjacentFlagSetStatus      = -1,
		.switchCellBalanceCompleteFlag  = 0
};

/*This buffer stores the original flag which is set by @balanceCellVoltage function as original flag @cellBalanceActiveFlag is modified,
 * it uses to keep track of which cell to be set after half cycle of @balancingON_Time*/
static uint8_t unfilteredBalanceFlag[BMS_MAX_CELL_CAPACITY];

/*If some cells are not used then this flag indicate that last active cell is a maximum or reference cell voltage if the flag is set */
static uint8_t lastActiveCellReferenceFlag = 0;

static int8_t lastActiveCellIndexNumber = -1;

static int32_t balancingStartAccumulator = -1;

#if (CELL_BALANCE_LIMIT_FEATURE == FEATURE_ENABLE)
extern volatile Struct_User_Config_Features userConfigFeatures;

static void limitMaximumNumberOfCellBalancig(const  Struct_Cell_Balance_Config * balanceConfig, Struct_Cell_Balance_Status * balancingStatus)
{
	uint8_t maxAllowedCellBalance = 0; /*Initialize*/

	if((cellBalanceFilterStatus.referenceCellIndex != -1) && (userConfigFeatures.cellBalancingLimitFeature != USER_CONFIG_FEATURE_DISABLE))
	{
		for(volatile int8_t counter = 0; counter <= balanceConfig->noOfCellUsed; counter ++)
		{
			if((balancingStatus->balanceFlag[counter] == 1) && (counter != cellBalanceFilterStatus.referenceCellIndex) &&
					(maxAllowedCellBalance < (MAX_NO_OF_CELL_BALANCE - 1)))
			{
				maxAllowedCellBalance++;
			}
			else if(counter != cellBalanceFilterStatus.referenceCellIndex)
			{
				balancingStatus->balanceFlag[counter] = 0;
			}
		}
	}
}
#endif	/*CELL_BALANCE_LIMIT_FEATURE*/

static void filterCellBalance(const int16_t * cellVoltage, const  Struct_Cell_Balance_Config * balanceConfig, Struct_Cell_Balance_Status * balancingStatus)
{
	/*************Cell balance ON period and @dutyCycleCurrentValue is zero, section start**************/
	if( (balancingStatus->dutyCycleCurrentValue == 0) && (balancingStatus->cellBalanceActiveFlag == 1) )
	{
		/*Keep original balance flag saved in a buffer, as original flag is modified */
		WEC_STD_Library_memcpy(unfilteredBalanceFlag, balancingStatus->balanceFlag, BMS_MAX_CELL_CAPACITY);

		/*take one cell voltages and it's index number as reference to compare with each cell to find actual reference cell*/
		for(volatile int8_t counter = 0; counter < balanceConfig->noOfCellUsed; counter ++)
		{
			if( ( (activeCells.activeCells >> counter) & 0x1 ) == 0x1)
			{
				if(balancingStatus->balanceFlag[counter] == 1)
				{
					cellBalanceFilterStatus.referenceCellVoltage	= cellVoltage[counter];
					cellBalanceFilterStatus.referenceCellIndex 		= counter;
					break;
				}
			}
		}

		/* Now compare with each cell and find the reference cell(maximum cell voltage)*/
		for(volatile int8_t counter = 0; counter < balanceConfig->noOfCellUsed; counter ++)
		{
			if( ( (activeCells.activeCells >> counter) & 0x1 ) == 0x1)
			{
				if((cellVoltage[counter] > cellBalanceFilterStatus.referenceCellVoltage) && (balancingStatus->balanceFlag[counter] == 1) )
				{
					cellBalanceFilterStatus.referenceCellVoltage	= cellVoltage[counter];
					cellBalanceFilterStatus.referenceCellIndex 		= counter;
				}
			}
		}

		/*If reference cell voltage is found then the below task is allowed.*/
		if(cellBalanceFilterStatus.referenceCellIndex != -1)
		{
			/*filter the flag towards ascending index*/
			for(volatile int8_t counter = cellBalanceFilterStatus.referenceCellIndex; counter < balanceConfig->noOfCellUsed; counter ++)
			{
				if( ( (activeCells.activeCells >> counter) & 0x1 ) == 0x1)
				{
					if(counter == cellBalanceFilterStatus.referenceCellIndex)
					{
						balancingStatus->balanceFlag[counter]               = 1;
						cellBalanceFilterStatus.lastAdjacentFlagSetStatus 	= 1;
					}
					/*If previous adjacent cell is not set*/
					else if( (cellBalanceFilterStatus.lastAdjacentFlagSetStatus == 0) && (balancingStatus->balanceFlag[counter] == 1))
					{
						balancingStatus->balanceFlag[counter]               = 1;
						cellBalanceFilterStatus.lastAdjacentFlagSetStatus	= 1;
					}
					/*If previous adjacent cell is set*/
					else if(cellBalanceFilterStatus.lastAdjacentFlagSetStatus == 1)
					{
						balancingStatus->balanceFlag[counter]               = 0;
						cellBalanceFilterStatus.lastAdjacentFlagSetStatus	= 0;
					}
				}
			}
			/*filter the flag towards descending index*/
			for(volatile int8_t counter = cellBalanceFilterStatus.referenceCellIndex; counter >= 0; counter --)
			{
				if( ( (activeCells.activeCells >> counter) & 0x1 ) == 0x1)
				{
					if(counter == cellBalanceFilterStatus.referenceCellIndex)
					{
						balancingStatus->balanceFlag[counter]               = 1;
						cellBalanceFilterStatus.lastAdjacentFlagSetStatus 	= 1;
					}
					/*If previous adjacent cell is not set*/
					else if( (cellBalanceFilterStatus.lastAdjacentFlagSetStatus == 0) && (balancingStatus->balanceFlag[counter] == 1))
					{
						balancingStatus->balanceFlag[counter]               = 1;
						cellBalanceFilterStatus.lastAdjacentFlagSetStatus	= 1;
					}
					/*If previous adjacent cell is set*/
					else if(cellBalanceFilterStatus.lastAdjacentFlagSetStatus == 1)
					{
						balancingStatus->balanceFlag[counter]               = 0;
						cellBalanceFilterStatus.lastAdjacentFlagSetStatus	= 0;
					}
				}
			}

#if (CELL_BALANCE_LIMIT_FEATURE == FEATURE_ENABLE)
			/*Limit Maximum Number of Cell Balancing.*/
			limitMaximumNumberOfCellBalancig(balanceConfig, balancingStatus);
#endif	/*CELL_BALANCE_LIMIT_FEATURE*/
		}
	}
	/*************Cell balance ON period and @dutyCycleCurrentValue is zero, section end**************/

	/*************Cell balance switch flag when @dutyCycleCurrentValue is half of @balancingON_Time, section start**************/
	if( (balancingStatus->dutyCycleCurrentValue >= (balanceConfig->balancingON_Time / 2)) && (balancingStatus->cellBalanceActiveFlag == 1)
																			&& (cellBalanceFilterStatus.switchCellBalanceCompleteFlag == 0))
	{
		/*filter the flag towards ascending index*/
		for(volatile int8_t counter = cellBalanceFilterStatus.referenceCellIndex; counter < balanceConfig->noOfCellUsed; counter ++)
		{
			if( ( (activeCells.activeCells >> counter) & 0x1 ) == 0x1)
			{
				if(counter == cellBalanceFilterStatus.referenceCellIndex)
				{
					balancingStatus->balanceFlag[counter]               = 1;
					cellBalanceFilterStatus.lastAdjacentFlagSetStatus 	= 1;

                    lastActiveCellReferenceFlag = 1;
				}
				else if( (cellBalanceFilterStatus.lastAdjacentFlagSetStatus == 0) && (balancingStatus->balanceFlag[counter] == 1))
				{
					balancingStatus->balanceFlag[counter]               = 1;
					cellBalanceFilterStatus.lastAdjacentFlagSetStatus	= 1;

                    lastActiveCellReferenceFlag = 0;
				}
				/*If flag is set but not balanced in first half cycle of ON period and the cell should not be adjacent to reference cell, then only set the flag*/
				else if((unfilteredBalanceFlag[counter] ^ balancingStatus->balanceFlag[counter]) & (lastActiveCellReferenceFlag != 1))
				{
					balancingStatus->balanceFlag[counter]               = 1;
					cellBalanceFilterStatus.lastAdjacentFlagSetStatus	= 1;

					/*clear the previous adjacent cell as it is balanced in first half cycle of balance ON period*/
					balancingStatus->balanceFlag[lastActiveCellIndexNumber] = 0;

                    lastActiveCellReferenceFlag = 0;
				}
				else if(cellBalanceFilterStatus.lastAdjacentFlagSetStatus == 1)
				{
					balancingStatus->balanceFlag[counter]               = 0;
					cellBalanceFilterStatus.lastAdjacentFlagSetStatus	= 0;

                    lastActiveCellReferenceFlag = 0;
				}

                lastActiveCellIndexNumber = counter;
			}
		}

		/*filter the flag towards descending index*/
		for(volatile int8_t counter = cellBalanceFilterStatus.referenceCellIndex; counter >= 0; counter --)
		{
			if( ( (activeCells.activeCells >> counter) & 0x1 ) == 0x1)
			{
				if(counter == cellBalanceFilterStatus.referenceCellIndex)
				{
					balancingStatus->balanceFlag[counter] 			= 1;
					cellBalanceFilterStatus.lastAdjacentFlagSetStatus 	= 1;

                    lastActiveCellReferenceFlag = 1;
				}
				else if( (cellBalanceFilterStatus.lastAdjacentFlagSetStatus == 0) && (balancingStatus->balanceFlag[counter] == 1))
				{
					balancingStatus->balanceFlag[counter] 			= 1;
					cellBalanceFilterStatus.lastAdjacentFlagSetStatus	= 1;

                    lastActiveCellReferenceFlag = 0;
				}
				/*If flag is set but not balanced in first half cycle of ON period and the cell should not be adjacent to reference cell, then only set the flag*/
				else if((unfilteredBalanceFlag[counter] ^ balancingStatus->balanceFlag[counter]) & (lastActiveCellReferenceFlag != 1) )
				{
					balancingStatus->balanceFlag[counter] 			= 1;
					cellBalanceFilterStatus.lastAdjacentFlagSetStatus	= 1;

					/*clear the previous adjacent cell as it is balanced in first half cycle of balance ON period*/
					balancingStatus->balanceFlag[lastActiveCellIndexNumber] = 0;

                    lastActiveCellReferenceFlag = 0;
				}
				else if(cellBalanceFilterStatus.lastAdjacentFlagSetStatus == 1)
				{
					balancingStatus->balanceFlag[counter] 			= 0;
					cellBalanceFilterStatus.lastAdjacentFlagSetStatus	= 0;

                    lastActiveCellReferenceFlag = 0;
				}

                lastActiveCellIndexNumber = counter;
			}
		}

#if (CELL_BALANCE_LIMIT_FEATURE == FEATURE_ENABLE)
		/*Limit Maximum Number of Cell Balancing.*/
		limitMaximumNumberOfCellBalancig(balanceConfig, balancingStatus);
#endif	/*CELL_BALANCE_LIMIT_FEATURE*/

		cellBalanceFilterStatus.switchCellBalanceCompleteFlag = 1;
        lastActiveCellReferenceFlag = 0;
        lastActiveCellIndexNumber = -1;
	}
	/*************Cell balance switch flag when @dutyCycleCurrentValue is half of @balancingON_Time section end**************/
	if(balancingStatus->balanceON_PeriodFlag == 0)
	{
		WEC_STD_Library_memset(unfilteredBalanceFlag, 0, sizeof(unfilteredBalanceFlag));
		cellBalanceFilterStatus.switchCellBalanceCompleteFlag = 0;

		cellBalanceFilterStatus.referenceCellVoltage		=  0;
		cellBalanceFilterStatus.referenceCellIndex 			= -1;
		cellBalanceFilterStatus.lastAdjacentFlagSetStatus 	= -1;
        lastActiveCellReferenceFlag = 0;
        lastActiveCellIndexNumber = -1;
	}
}

int16_t balanceCellVoltage(const int16_t * cellVoltage, const  Struct_Cell_Balance_Config * balanceConfig,
													Struct_Cell_Balance_Status * balancingStatus, int32_t loopSpeed)
{
	/*variables hold minimum and maximum cell voltage*/
	int16_t minCellVolt = 0 ;
	int16_t maxCellVolt = 0 ;

	/*clear flag to start again, if application program forcefully stop cell balance outside of driver or
	*									check if total balance period value reached maximum limit or not. */
	if( (balancingStatus->dutyCycleCurrentValue >= (balanceConfig->balancingON_Time + balanceConfig->balancingOFF_Time )) || (balancingStatus->dutyCycleCurrentValue == 0) )
	{
		balancingStatus->dutyCycleCurrentValue 	= 0;
		balancingStatus->balanceOFF_PeriodFlag 	= 0;
		balancingStatus->balanceON_PeriodFlag 	= 0;
	}

	/*check for cell balance condition for balance ON time Period */
	if(balancingStatus->dutyCycleCurrentValue < balanceConfig->balancingON_Time)
	{
		balancingStatus->balanceON_PeriodFlag = 1;

		/*For the first time of a complete balance ON time Period*/
		if( balancingStatus->dutyCycleCurrentValue == 0 )
		{
			/*extract minimum cell voltage and maximum cell voltages*/
			for(volatile uint8_t counter = 0; counter < balanceConfig->noOfCellUsed; counter ++)
			{
				if( ( (activeCells.activeCells >> counter) & 0x1 ) == 0x1)
				{
					/*first time store voltage value without compare for reference*/
					if(counter == 0)
					{
						minCellVolt = cellVoltage[counter];
						maxCellVolt	= cellVoltage[counter];
					}
					else
					{
						if(cellVoltage[counter] > maxCellVolt)
						{
							maxCellVolt	= cellVoltage[counter];
						}
						if(cellVoltage[counter] < minCellVolt)
						{
							minCellVolt	= cellVoltage[counter];
						}
					}
				}
			}

			if( ((maxCellVolt - minCellVolt) >=  balanceConfig->startDelta) && (maxCellVolt >= balanceConfig->maxVoltThreshold) && (minCellVolt >= balanceConfig->minVoltThreshold))
			{
				if(balancingStatus->cellBalanceActiveFlag == 0)
				{
					balancingStartAccumulator += (balancingStartAccumulator == -1) ? 1 : loopSpeed;

					if(balancingStartAccumulator >= (int32_t)CB_TRIGGER_DELAY)
					{
						balancingStatus->cellBalanceActiveFlag 	= 1;
						balancingStartAccumulator = -1;
					}
				}
			}
			else if(balancingStartAccumulator != -1)
			{
				(balancingStartAccumulator >= loopSpeed) ? (balancingStartAccumulator -= loopSpeed) : (balancingStartAccumulator = -1);
			}

			if( ((maxCellVolt - minCellVolt) <=  balanceConfig->stopDelta) || (maxCellVolt < balanceConfig->maxVoltThreshold)
								|| (minCellVolt < balanceConfig->minVoltThreshold) || (balancingStatus->cellBalanceActiveFlag == 0))
			{
				/*clear all balance status*/
				WEC_STD_Library_memset((uint8_t *)balancingStatus, 0, (int32_t)sizeof(Struct_Cell_Balance_Status));

				balancingStatus->balanceOFF_PeriodFlag 	= 0;
				balancingStatus->balanceON_PeriodFlag 	= 0;
				balancingStatus->cellBalanceActiveFlag 	= 0;
			}

			if(balancingStatus->cellBalanceActiveFlag == 1)
			{
				for(volatile uint8_t counter = 0; counter < balanceConfig->noOfCellUsed; counter ++)
				{
					if( ( (activeCells.activeCells >> counter) & 0x1 ) == 0x1)
					{
						/*Check for the minimum voltage difference between all other cells with the minimum cell voltage*/
						if( (cellVoltage[counter] - minCellVolt) >= balanceConfig->stopDelta )
						{
							balancingStatus->balanceFlag[counter] = 1;
						}
						else
						{
							balancingStatus->balanceFlag[counter] = 0;
						}
					}
				}
			}
		}
	}

	/*balance OFF time Period*/
	else if(balancingStatus->dutyCycleCurrentValue >= balanceConfig->balancingON_Time)
	{
		if(balancingStatus->balanceOFF_PeriodFlag == 0)
		{
			/*In balance OFF time Period set all the flag to zero, to stop cell balance */
			WEC_STD_Library_memset(balancingStatus->balanceFlag, 0, BMS_MAX_CELL_CAPACITY);

			balancingStatus->balanceOFF_PeriodFlag = 1;

			balancingStatus->balanceON_PeriodFlag 	= 0;
		}
	}

	/*NOTE: call the function only before increment of @dutyCycleCurrentValue, otherwise this function gives unpredictable result */
	filterCellBalance(cellVoltage, balanceConfig, balancingStatus);

	/*update duty cycle in every call of driver*/
	if(balancingStatus->cellBalanceActiveFlag == 1)
	{
		balancingStatus->dutyCycleCurrentValue += loopSpeed;
	}
	else
	{
		balancingStatus->dutyCycleCurrentValue = 0;
	}
	return STATUS_SUCCESS;
}

