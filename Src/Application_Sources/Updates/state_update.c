/*
 * LTC6813_1_ControlAndStatusDriver.c
 *
 *  Created on: 15-Apr-2021
 *      Author: Admin
 */

#include "board_defines.h"
#include "state_update.h"

extern volatile uint8_t chargeTerminationStatus;

volatile Struct_BMS_Present_State_Config BMS_PresentStateConfig = {
				.stateChangeLoopCount							= STATE_CHANGE_LOOP_COUNT,
				.chargeCurrentThreshold 						= CHARGE_CURRENT_THRESHOLD,
				.dischargeCurrentThreshold 						= DISCHARGE_CURRENT_THRESHOLD,
				.idleAfterChargeToIdleBasedOnVoltThreshold		= IDLE_AFTR_CHG_TO_IDLE_VOLT_BASED_SWITCH,
				.chargeToIdleStateTimeoutDelay					= CHG_TO_IDLE_WAIT_TIME,
				.idleAfterChargeCellBalance_OFF_TimeoutDelay	= IDLE_AFTR_CHG_BALANCE_OFF_TIME,
				.idleAfterChargeToIdleBasedOnTimeDelay			= IDLE_AFTR_CHG_TO_IDLE_TIME_BASED_SWITCH

};

static volatile Struct_BMS_Present_State_Accumulator BMS_PresentStateAccumulator = {
				.idleStateAccumulator								= -1,
				.idleAfterChargeStateAccumulator 					= -1,
				.chargeStateAccumulator								= -1,
				.dischargeStateAccumulator							= -1,
				.chargeToIdleStateTimeoutAccumulator				=  0,
				.idleAfterChargeCellBalance_OFF_TimeoutAccumulator	=  0,

				.idleAfterChargeToIdleBasedOnTimeAccumulator 		= -1,

};

/*It is written by @BMS_PresentStateCheckAndUpdate, read by @terminalPrintFunction, @sevenSegment_LED_Print, @PendSV_Handler and @send_BMS_DataToClientThrough_CAN */
volatile Struct_BMS_Present_State_Status BMS_PresentStateStatus = {
		.presentStateStatus 					= IDLE_STATE,
		.idleAfterChargeBalancingTimeoutStatus 	= TIMEOUT_NOT_TRIGGERED
};

/*It is written by @readFrom_EEPROM_AndUpdate_BMS_Config, read by @PendSV_Handler, @filterCellBalance, @balanceCellVoltage and @filterCellVoltage*/
volatile Struct_Present_Active_Cells activeCells = {
														.activeCells 			= PRESENT_ACTIVE_CELLS,
														.maxCellCapacity 		= BMS_MAX_CELL_CAPACITY,
														.totalNumberOfCellsUsed = TOTAL_NUMBER_OF_USED_CELL
												};

extern volatile Struct_Cell_Balance_Config EEPROM_ChargeCellBalanceConfig;
extern volatile Struct_Cell_Balance_Config EEPROM_RelaxCellBalanceConfig;

/*Below function checks is there any state change condition matched, if state change occurred then update the state*/
void BMS_PresentStateCheckAndUpdate(int32_t currentValue, int16_t maxCellVoltage, Struct_Variables_Reinitialize_Pointer * variablesReinitializePointer, int32_t loopSpeed)
{
	/*It indicates the state is changed, it is used to reinitialize the variables in the @variablesReinitializePointer structure */
	static uint8_t stateChangeFlag = 0;

	/*******************section for @CHARGE_STATE start**********************/
	/*Check below condition only when BMS is not in charge state and the charge current flow*/
	if( (currentValue >= BMS_PresentStateConfig.chargeCurrentThreshold) && (BMS_PresentStateStatus.presentStateStatus != CHARGE_STATE))
	{
		/*Increment only when accumulator is not reached the maximum accumulated counts*/
		(BMS_PresentStateAccumulator.chargeStateAccumulator < BMS_PresentStateConfig.stateChangeLoopCount) ?
			(BMS_PresentStateAccumulator.chargeStateAccumulator++) : BMS_PresentStateAccumulator.chargeStateAccumulator ;

		if(BMS_PresentStateAccumulator.chargeStateAccumulator >= BMS_PresentStateConfig.stateChangeLoopCount)
		{
			BMS_PresentStateStatus.presentStateStatus = CHARGE_STATE;

			BMS_PresentStateAccumulator.chargeStateAccumulator = -1;
			stateChangeFlag = 1;				/*State is changed */
		}
	}
	else
	{
		BMS_PresentStateAccumulator.chargeStateAccumulator = -1;
	}
	/*******************section for @CHARGE_STATE end**********************/

	/*******************section for @DISCHARGE_STATE start**********************/
	/*Check below condition only when BMS is not in charge state and the charge current flow*/
	if( (currentValue <= BMS_PresentStateConfig.dischargeCurrentThreshold) && (BMS_PresentStateStatus.presentStateStatus != DISCHARGE_STATE))
	{
		/*Increment only when accumulator is not reached the maximum accumulated counts*/
		(BMS_PresentStateAccumulator.dischargeStateAccumulator < BMS_PresentStateConfig.stateChangeLoopCount) ?
			(BMS_PresentStateAccumulator.dischargeStateAccumulator++) : BMS_PresentStateAccumulator.dischargeStateAccumulator ;

		if(BMS_PresentStateAccumulator.dischargeStateAccumulator >= BMS_PresentStateConfig.stateChangeLoopCount)
		{
			BMS_PresentStateStatus.presentStateStatus = DISCHARGE_STATE;

			BMS_PresentStateAccumulator.dischargeStateAccumulator = -1;
			stateChangeFlag = 1;			/*State is changed */
		}
	}
	else
	{
		BMS_PresentStateAccumulator.dischargeStateAccumulator = -1;
	}
	/*******************section for @DISCHARGE_STATE end**********************/

	/*******************section for @IDLE_AFTER_CHG_SATE start**********************/
	if((chargeTerminationStatus == 1) && (BMS_PresentStateStatus.presentStateStatus == CHARGE_STATE))
	{
		(BMS_PresentStateAccumulator.idleAfterChargeStateAccumulator < BMS_PresentStateConfig.stateChangeLoopCount) ?
			(BMS_PresentStateAccumulator.idleAfterChargeStateAccumulator++) : BMS_PresentStateAccumulator.idleAfterChargeStateAccumulator;

		if(BMS_PresentStateAccumulator.idleAfterChargeStateAccumulator >= BMS_PresentStateConfig.stateChangeLoopCount)
		{
			BMS_PresentStateStatus.presentStateStatus = IDLE_AFTER_CHG_STATE;

			BMS_PresentStateAccumulator.idleAfterChargeStateAccumulator = -1;
			stateChangeFlag = 1;			/*State is changed */
		}
	}
	else
	{
		BMS_PresentStateAccumulator.idleAfterChargeStateAccumulator = -1;
	}

	/*check the condition to turn OFF cell balance after BMS stay in @IDLE_AFTER_CHG state for @idleAfterChargeToIdleStateWait time.*/
	if( (BMS_PresentStateStatus.presentStateStatus == IDLE_AFTER_CHG_STATE) && (BMS_PresentStateStatus.idleAfterChargeBalancingTimeoutStatus == TIMEOUT_NOT_TRIGGERED))
	{
		(BMS_PresentStateAccumulator.idleAfterChargeCellBalance_OFF_TimeoutAccumulator < BMS_PresentStateConfig.idleAfterChargeCellBalance_OFF_TimeoutDelay) ?
			(BMS_PresentStateAccumulator.idleAfterChargeCellBalance_OFF_TimeoutAccumulator += loopSpeed) : BMS_PresentStateAccumulator.idleAfterChargeCellBalance_OFF_TimeoutAccumulator ;

		if(BMS_PresentStateAccumulator.idleAfterChargeCellBalance_OFF_TimeoutAccumulator >= BMS_PresentStateConfig.idleAfterChargeCellBalance_OFF_TimeoutDelay)
		{
			BMS_PresentStateStatus.idleAfterChargeBalancingTimeoutStatus = TIMEOUT_TRIGGERED_CELL_BALANCE_ON;

			BMS_PresentStateAccumulator.idleAfterChargeCellBalance_OFF_TimeoutAccumulator = 0;
		}
	}
	else
	{
		BMS_PresentStateAccumulator.idleAfterChargeCellBalance_OFF_TimeoutAccumulator = 0;
	}
	/*******************section for @IDLE_AFTER_CHG_SATE end**********************/


	/***********************section for @IDLE_SATE start*********************/
	/*If the current neither reach charge current threshold nor discharge current threshold*/
	if((currentValue > BMS_PresentStateConfig.dischargeCurrentThreshold) && (currentValue < BMS_PresentStateConfig.chargeCurrentThreshold))
	{
		/*Idle state comes after discharge state only or after @IDLE_AFTER_CHG_STATE and max cell is below @idleAfterChargeToIdleBasedOnVoltThreshold*/
		if( (BMS_PresentStateStatus.presentStateStatus == DISCHARGE_STATE) ||
			((BMS_PresentStateStatus.presentStateStatus == IDLE_AFTER_CHG_STATE) && ( maxCellVoltage <= BMS_PresentStateConfig.idleAfterChargeToIdleBasedOnVoltThreshold)) )
		{
			(BMS_PresentStateAccumulator.idleStateAccumulator < BMS_PresentStateConfig.stateChangeLoopCount) ?
				(BMS_PresentStateAccumulator.idleStateAccumulator++) : BMS_PresentStateAccumulator.idleStateAccumulator ;

			if(BMS_PresentStateAccumulator.idleStateAccumulator >= BMS_PresentStateConfig.stateChangeLoopCount)
			{
				BMS_PresentStateStatus.presentStateStatus = IDLE_STATE;

				BMS_PresentStateAccumulator.idleStateAccumulator = -1;
				stateChangeFlag = 1;			/*State is changed */
			}
		}
		else
		{
			BMS_PresentStateAccumulator.idleStateAccumulator = -1;
		}

		/*check the condition for transition from charge state to idle state*/
		if(BMS_PresentStateStatus.presentStateStatus == CHARGE_STATE)
		{
			(BMS_PresentStateAccumulator.chargeToIdleStateTimeoutAccumulator < BMS_PresentStateConfig.chargeToIdleStateTimeoutDelay) ?
				(BMS_PresentStateAccumulator.chargeToIdleStateTimeoutAccumulator += loopSpeed) : BMS_PresentStateAccumulator.chargeToIdleStateTimeoutAccumulator ;

			if(BMS_PresentStateAccumulator.chargeToIdleStateTimeoutAccumulator >= BMS_PresentStateConfig.chargeToIdleStateTimeoutDelay)
			{
				BMS_PresentStateStatus.presentStateStatus = IDLE_STATE;

				BMS_PresentStateAccumulator.chargeToIdleStateTimeoutAccumulator = 0;
				stateChangeFlag = 1;			/*State is changed */
			}
		}
		else
		{
			BMS_PresentStateAccumulator.chargeToIdleStateTimeoutAccumulator = 0;
		}

		/*check the state switch condition from @IDLE_AFTER_CHG to @IDLE_STATE based on time out delay*/
		if(BMS_PresentStateStatus.presentStateStatus == IDLE_AFTER_CHG_STATE)
		{
			/*time based accumulator*/
			(BMS_PresentStateAccumulator.idleAfterChargeToIdleBasedOnTimeAccumulator < BMS_PresentStateConfig.idleAfterChargeToIdleBasedOnTimeDelay) ?
				(BMS_PresentStateAccumulator.idleAfterChargeToIdleBasedOnTimeAccumulator += loopSpeed) : BMS_PresentStateAccumulator.idleAfterChargeToIdleBasedOnTimeAccumulator ;

			if(BMS_PresentStateAccumulator.idleAfterChargeToIdleBasedOnTimeAccumulator >= BMS_PresentStateConfig.idleAfterChargeToIdleBasedOnTimeDelay)
			{
				BMS_PresentStateStatus.presentStateStatus = IDLE_STATE;

				BMS_PresentStateAccumulator.idleAfterChargeToIdleBasedOnTimeAccumulator = -1;
				stateChangeFlag = 1;				/*State is changed */
			}
		}
		else
		{
			BMS_PresentStateAccumulator.idleAfterChargeToIdleBasedOnTimeAccumulator = -1;
		}
	}
	else
	{
		BMS_PresentStateAccumulator.idleStateAccumulator = -1;

		BMS_PresentStateAccumulator.chargeToIdleStateTimeoutAccumulator = 0;

		BMS_PresentStateAccumulator.idleAfterChargeToIdleBasedOnTimeAccumulator = -1;
	}
	/*******************section for @IDLE_SATE end**********************/


	/**if state is changed then initialize all variables to their default state*/
	if(stateChangeFlag == 1)
	{
		stateChangeFlag = 0;

		BMS_PresentStateStatus.idleAfterChargeBalancingTimeoutStatus = TIMEOUT_NOT_TRIGGERED;

		if( BMS_PresentStateStatus.presentStateStatus == CHARGE_STATE )
		{
			variablesReinitializePointer->cellBalanceConfigPointer->maxVoltThreshold 	= EEPROM_ChargeCellBalanceConfig.maxVoltThreshold;
			variablesReinitializePointer->cellBalanceConfigPointer->minVoltThreshold 	= EEPROM_ChargeCellBalanceConfig.minVoltThreshold;
			variablesReinitializePointer->cellBalanceConfigPointer->balancingON_Time 	= EEPROM_ChargeCellBalanceConfig.balancingON_Time;
			variablesReinitializePointer->cellBalanceConfigPointer->balancingOFF_Time	= EEPROM_ChargeCellBalanceConfig.balancingOFF_Time;
			variablesReinitializePointer->cellBalanceConfigPointer->startDelta			= EEPROM_ChargeCellBalanceConfig.startDelta;
			variablesReinitializePointer->cellBalanceConfigPointer->stopDelta			= EEPROM_ChargeCellBalanceConfig.stopDelta;
		}
		/*After charge termination condition*/
		else if(BMS_PresentStateStatus.presentStateStatus == IDLE_AFTER_CHG_STATE)
		{
			variablesReinitializePointer->cellBalanceConfigPointer->maxVoltThreshold 	= EEPROM_RelaxCellBalanceConfig.maxVoltThreshold;
			variablesReinitializePointer->cellBalanceConfigPointer->minVoltThreshold 	= EEPROM_RelaxCellBalanceConfig.minVoltThreshold;
			variablesReinitializePointer->cellBalanceConfigPointer->balancingON_Time 	= EEPROM_RelaxCellBalanceConfig.balancingON_Time;
			variablesReinitializePointer->cellBalanceConfigPointer->balancingOFF_Time	= EEPROM_RelaxCellBalanceConfig.balancingOFF_Time;
			variablesReinitializePointer->cellBalanceConfigPointer->startDelta			= EEPROM_RelaxCellBalanceConfig.startDelta;
			variablesReinitializePointer->cellBalanceConfigPointer->stopDelta			= EEPROM_RelaxCellBalanceConfig.stopDelta;
		}
		else
		{
			variablesReinitializePointer->cellBalanceConfigPointer->maxVoltThreshold = 5000;
		}

		/*Set all balance flags to 0 when BMS is in discharge state or idle state*/
		if( (BMS_PresentStateStatus.presentStateStatus == DISCHARGE_STATE ) || (BMS_PresentStateStatus.presentStateStatus == IDLE_STATE ))
		{
			WEC_STD_Library_memset((uint8_t *)variablesReinitializePointer->cellBalanceStatusPointer, 0, (int32_t)sizeof(Struct_Cell_Balance_Status));
		}
	}
}

