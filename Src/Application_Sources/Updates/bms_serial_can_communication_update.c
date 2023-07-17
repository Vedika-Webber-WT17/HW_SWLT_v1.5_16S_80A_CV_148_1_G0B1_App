/*
 * bms_serial_can_communication_update.c
 *
 *  Created on: Jan 6, 2022
 *      Author: Admin
 */

#include "main.h"
#include "bms_config.h"
#include "fault_and_recovery.h"

#include "state_update.h"
#include "cellbalancing_update.h"
#include "bms_serial_can_communication_update.h"
#include "bq769xx_temperature_sensor_update.h"
#include "charge_termination_update.h"
#include "sd_card_update.h"

#if (CAN_PROTOCOL_FEATURE_STATUS == FEATURE_ENABLE)

static uint32_t CAN_StatusCheckCounter;
static uint32_t CAN_TransferStatus;

static uint8_t CAN_Tx_Data[CLIENT_DATA_LENGTH];
static uint8_t CAN_PresentFrameCycleStatus = FRAME_CYCLE_1;

/*Written by @charger_CAN_CommunicationSetup and read by @task_Handler, @BMS_SOC_Update, @CUV_FaultChargeAllowCycle, @SD_Card_DataUpdate*/
volatile uint8_t chargerConnectionStatus = 0;

/*written by @HAL_FDCAN_RxFifo0Callback, @transfer_BMS_DataWith_Charger and read by @transfer_BMS_DataWith_Charger*/
volatile uint8_t chargerWakeUp;

/*Written by @HAL_FDCAN_RxFifo0Callback, @transfer_BMS_DataWith_Charger and
 * read by @transfer_BMS_DataWith_Charger*/
volatile uint16_t charger_ACK_Status = 1;

/*written by @HAL_FDCAN_RxFifo0Callback, and read by HAL_FDCAN_RxFifo0Callback, @transfer_BMS_DataWith_charger*/
volatile int16_t maxChargerVoltage;
volatile int16_t maxChargerCurrent;

/*Written by @HAL_FDCAN_RxFifo0Callback and*/
volatile Struct_Charger_Faults chargerFaults;

/*Written by @send_BMS_DataToClientThrough_CAN and @BLE_FrameTransfer, read by @send_BMS_DataToClientThrough_CAN and @BLE_FrameTransfer*/
volatile uint8_t cellDisconnectStatus = 0;

/*written by @ and read by @charger_CAN_CommunicationSetup, @sendConfigurationData, @sendRuntimeDataToSerialMonitor, @readUserConfigAndUpdateTo_BMS_Configuration*/
volatile uint16_t CAN_chargerSetVolatge;

/**********extern symbol section start**********/
extern FDCAN_HandleTypeDef * HAL_CAN;
extern volatile FDCAN_TxHeaderTypeDef TxHeader;

extern volatile uint32_t user_BMS_SerialNumber;
extern volatile uint16_t BMS_ConfigUpdateAccumulator;
extern volatile uint16_t BMS_RestartCounter;
extern volatile uint32_t RTC_TimeAccumulator;
extern volatile Struct_BMS_Present_State_Status BMS_PresentStateStatus;
extern volatile Struct_BMS_CellVolt_And_Current cellVoltageAndCurrent;
extern volatile int16_t SOC_ChargePercentage;
extern volatile Struct_Tempearature_In_Celsius temperatureInCelsius;
extern volatile Struct_BQ769xx_Faults BQ_Faults;
extern volatile int16_t maxCellVoltage, minCellVoltage, cellVoltDifference;
extern volatile int32_t averageCellVoltage;
extern volatile int32_t controllerAccumulatedCharge;
extern volatile uint16_t BMS_CycleCount;
extern volatile uint16_t BQ_WriteBalanceFlagFromSubCommand;
extern volatile uint16_t timeToCharge;
extern volatile uint8_t IgnitionKeyStatus;
extern volatile uint8_t chargerDetectionFlag;
extern volatile uint8_t read_BQ_SleepStateStatus;
extern volatile uint8_t BQ_ReedBack_CHGFET_Status, BQ_ReedBack_DSGFET_Status;
extern volatile Struct_Fault_Parameters PUV_FaultConfig;
extern volatile Struct_Fault_Parameters POV_FaultConfig;
extern volatile uint8_t CAN_CHG_CurrentlimitStatus;
extern volatile int16_t maxCellTemperature, minCellTemperature;
extern volatile Struct_Config_File config_File;
extern volatile uint8_t chargeFrameTransmitStatus;
extern volatile uint8_t thermalRunawayStatus;
extern volatile uint8_t temp_60_Alarm_FaultStatus;
extern volatile uint8_t changeInTemperatureDetectionStatus;
/**********extern symbol section end**********/

/*wait for the transfer complete, using dirty delay*/
int16_t check_CAN_StatusUsingDirtydelay(uint32_t loopCounts, uint32_t waitCounts)
{
	/*check transfer status using dirty delay*/
	for(CAN_StatusCheckCounter = 0; CAN_StatusCheckCounter < loopCounts; CAN_StatusCheckCounter++)
	{
		CAN_TransferStatus =  HAL_FDCAN_IsTxBufferMessagePending(HAL_CAN, FDCAN_TX_BUFFER0);

		if(CAN_TransferStatus == 0 )
		{
			break;
		}

		for(volatile uint32_t delayCounter = 0; delayCounter < waitCounts; delayCounter++)
		{
			;
		}
	}

	return CAN_TransferStatus;
}

int16_t send_BMS_DataToClientThrough_CAN(void)
{
	int16_t returnStatus = 0;

	if(CAN_PresentFrameCycleStatus == FRAME_CYCLE_1)
	{
		CAN_PresentFrameCycleStatus = FRAME_CYCLE_2;

		/*Cycle-1, 0th frame*/
		CAN_Tx_Data[0] = (user_BMS_SerialNumber & 0xFF);
		CAN_Tx_Data[1] = (user_BMS_SerialNumber >> 8) & 0xff;
		CAN_Tx_Data[2] = (user_BMS_SerialNumber >> 16) & 0xff;
		CAN_Tx_Data[3] = (user_BMS_SerialNumber >> 24) & 0xff;
		CAN_Tx_Data[4] = (cellVoltageAndCurrent.PACK_PinVoltage & 0xFF);
		CAN_Tx_Data[5] = ((cellVoltageAndCurrent.PACK_PinVoltage >> 8) & 0xFF);
		CAN_Tx_Data[6] = ((cellVoltageAndCurrent.PACK_PinVoltage >> 16) & 0xFF);
		CAN_Tx_Data[7] = ((cellVoltageAndCurrent.PACK_PinVoltage >> 24) & 0xFF);

		TxHeader.Identifier = (EXTD_TX_ID + 0);			/*Extended transmit ID : 0x1801A1F0 */
		HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

		/*check for dirty delay to complete the CAN data transfer*/
		returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);

		if(returnStatus == 0) 	/*Check the status of immediate previous frame, if error is detected then skip further data transmit*/
		{
			/*Cycle-1, 1st frame*/
			CAN_Tx_Data[0] = (BMS_RestartCounter & 0xFF);
			CAN_Tx_Data[1] = ((BMS_RestartCounter >> 8) & 0xFF);
			CAN_Tx_Data[2] = (RTC_TimeAccumulator & 0xFF);
			CAN_Tx_Data[3] = ((RTC_TimeAccumulator >> 8) & 0xFF);
			CAN_Tx_Data[4] = ((RTC_TimeAccumulator >> 16) & 0xFF);
			CAN_Tx_Data[5] = ((RTC_TimeAccumulator >> 24) & 0xFF);
			CAN_Tx_Data[6] = 0;	/*Reserved*/
			CAN_Tx_Data[7] = 0;	/*Reserved*/

			TxHeader.Identifier = (EXTD_TX_ID + 1);			/*Extended transmit ID : 0x1801A1F1 */
			HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

			/*check for dirty delay to complete the CAN data transfer*/
			returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);
		}

		if(returnStatus == 0)	/*Check the status of immediate previous frame, if error is detected then skip further data transmit*/
		{
			/*Cycle-1, 2nd frame*/
			CAN_Tx_Data[0] = *( (char *)( &controllerAccumulatedCharge));
			CAN_Tx_Data[1] = *( (char *)( &controllerAccumulatedCharge) + 1 );
			CAN_Tx_Data[2] = *( (char *)( &controllerAccumulatedCharge) + 2 );
			CAN_Tx_Data[3] = *( (char *)( &controllerAccumulatedCharge) + 3 );
			CAN_Tx_Data[4] = 0;	/*Reserved*/
			CAN_Tx_Data[5] = 0;	/*Reserved*/
			CAN_Tx_Data[6] = 0;
			CAN_Tx_Data[7] = 0;

			TxHeader.Identifier = (EXTD_TX_ID + 2);			/*Extended transmit ID : 0x1801A1F2 */
			HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

			/*check for dirty delay to complete the CAN data transfer*/
			returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);
		}

		if(returnStatus == 0)	/*Check the status of immediate previous frame, if error is detected then skip further data transmit*/
		{
			/*Cycle-1, 3rd frame*/
			CAN_Tx_Data[0]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[0]));
			CAN_Tx_Data[1]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[0]) + 1 );
			CAN_Tx_Data[2]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[1]));
			CAN_Tx_Data[3]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[1]) + 1 );
			CAN_Tx_Data[4]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[2]));
			CAN_Tx_Data[5]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[2]) + 1 );
			CAN_Tx_Data[6]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[3]));
			CAN_Tx_Data[7]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[3]) + 1 );

			TxHeader.Identifier = (EXTD_TX_ID + 3);			/*Extended transmit ID : 0x1801A1F3 */
			HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

			/*check for dirty delay to complete the CAN data transfer*/
			returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);
		}

		if(returnStatus == 0)	/*Check the status of immediate previous frame, if error is detected then skip further data transmit*/
		{
			/*Cycle-1, 4th frame*/
			CAN_Tx_Data[0]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[4]));
			CAN_Tx_Data[1]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[4]) + 1 );
			CAN_Tx_Data[2]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[5]));
			CAN_Tx_Data[3]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[5]) + 1 );
			CAN_Tx_Data[4]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[6]));
			CAN_Tx_Data[5]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[6]) + 1 );
			CAN_Tx_Data[6]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[7]));
			CAN_Tx_Data[7]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[7]) + 1 );

			TxHeader.Identifier = (EXTD_TX_ID + 4);			/*Extended transmit ID : 0x1801A1F4 */
			HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

			/*check for dirty delay to complete the CAN data transfer*/
			returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);
		}

		if(returnStatus == 0)	/*Check the status of immediate previous frame, if error is detected then skip further data transmit*/
		{
			/*Cycle-1, 5th frame*/
			CAN_Tx_Data[0]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[8]));
			CAN_Tx_Data[1]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[8]) + 1 );
			CAN_Tx_Data[2]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[9]));
			CAN_Tx_Data[3]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[9]) + 1 );
			CAN_Tx_Data[4]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[10]));
			CAN_Tx_Data[5]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[10]) + 1 );
			CAN_Tx_Data[6]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[11]));
			CAN_Tx_Data[7]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[11]) + 1 );

			TxHeader.Identifier = (EXTD_TX_ID + 5);			/*Extended transmit ID : 0x1801A1F5 */
			HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

			/*check for dirty delay to complete the CAN data transfer*/
			returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);
		}


		if(returnStatus == 0)	/*Check the status of immediate previous frame, if error is detected then skip further data transmit*/
		{
			/*Cycle-1, 6th frame*/
			CAN_Tx_Data[0]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[12]));
			CAN_Tx_Data[1]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[12]) + 1 );
			CAN_Tx_Data[2]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[13]));
			CAN_Tx_Data[3]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[13]) + 1 );
			CAN_Tx_Data[4]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[14]));
			CAN_Tx_Data[5]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[14]) + 1 );
			CAN_Tx_Data[6]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[15]));
			CAN_Tx_Data[7]  = *( (char *)( &cellVoltageAndCurrent.cellVoltage[15]) + 1 );

			TxHeader.Identifier = (EXTD_TX_ID + 6);			/*Extended transmit ID : 0x1801A1F6 */
			HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

			/*check for dirty delay to complete the CAN data transfer*/
			returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);
		}
	}
	else if(CAN_PresentFrameCycleStatus == FRAME_CYCLE_2)
	{
		CAN_PresentFrameCycleStatus = FRAME_CYCLE_1;

		/*Cycle-2, 1th frame*/
		CAN_Tx_Data[0] = (cellVoltageAndCurrent.stackVoltage / 10) & 0xff;
		CAN_Tx_Data[1] = ((cellVoltageAndCurrent.stackVoltage / 10) >> 8) & 0xff;
		CAN_Tx_Data[2] = *( (char *)( &cellVoltageAndCurrent.CC2_Current));
		CAN_Tx_Data[3] = *( (char *)( &cellVoltageAndCurrent.CC2_Current) + 1 );
		CAN_Tx_Data[4] = *( (char *)( &cellVoltageAndCurrent.CC2_Current) + 2 );
		CAN_Tx_Data[5] = *( (char *)( &cellVoltageAndCurrent.CC2_Current) + 3 );
		CAN_Tx_Data[6] = ((maxCellTemperature >= THERMAL_RUNAWAY_LEVEL_2_TEMP_THRSHLD) || thermalRunawayStatus || changeInTemperatureDetectionStatus || ((maxCellTemperature - minCellTemperature) >= (int16_t)THERMAL_RUNAWAY_FAULT_DELTA_TEMP_THR));
		CAN_Tx_Data[7] = temp_60_Alarm_FaultStatus;

		TxHeader.Identifier = (EXTD_TX_ID + 0xC);			/*Extended transmit ID : 0x1801A1FC */
		HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

		/*check for dirty delay to complete the CAN data transfer*/
		returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);

		if(returnStatus == 0)	/*Check the status of immediate previous frame, if error is detected then skip further data transmit*/
		{
			/*Cycle-2, 2nd frame*/
			CAN_Tx_Data[0] = (maxCellVoltage & 0xFF);
			CAN_Tx_Data[1] = (maxCellVoltage >> 8);

			/*If @minCellVoltage is negative value then send 0*/
			if(minCellVoltage < 0)
			{
				CAN_Tx_Data[2] = 0;
				CAN_Tx_Data[3] = 0;
			}
			else
			{
				CAN_Tx_Data[2] = (minCellVoltage & 0xFF);
				CAN_Tx_Data[3] = (minCellVoltage >> 8);
			}

			/*If @minCellVoltage is negative value then send average cell voltage = (@maxCellVoltage - 0) i.e. @maxCellVoltage*/
			if(minCellVoltage < 0)
			{
				CAN_Tx_Data[4] = (maxCellVoltage & 0xFF);
				CAN_Tx_Data[5] = (maxCellVoltage >> 8);
			}
			else
			{
				CAN_Tx_Data[4] = (cellVoltDifference & 0xFF);
				CAN_Tx_Data[5] = (cellVoltDifference >> 8);
			}

			CAN_Tx_Data[6] = ((int16_t)averageCellVoltage & 0xFF);
			CAN_Tx_Data[7] = ((int16_t)averageCellVoltage >> 8);

			TxHeader.Identifier = (EXTD_TX_ID + 0xD);			/*Extended transmit ID : 0x1801A1FD */
			HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

			/*check for dirty delay to complete the CAN data transfer*/
			returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);
		}

		if(returnStatus == 0)	/*Check the status of immediate previous frame, if error is detected then skip further data transmit*/
		{
			/*Cycle-2, 3rd frame*/
			CAN_Tx_Data[0] = config_File.SD_CardStatus;
			CAN_Tx_Data[1] = chargerConnectionStatus;
			CAN_Tx_Data[2] = (BQ_WriteBalanceFlagFromSubCommand & 0xFF); 			/*C0 to C7*/
			CAN_Tx_Data[3] = ((BQ_WriteBalanceFlagFromSubCommand >> 8) & 0xFF); 	/*C8 to C16*/
			CAN_Tx_Data[4] = (uint8_t)(SOC_ChargePercentage & 0xFF);
			CAN_Tx_Data[5] = 100;		/*SOH is not implemented so default value is 100%*/
			CAN_Tx_Data[6] = (BMS_CycleCount & 0xFF);
			CAN_Tx_Data[7] = (BMS_CycleCount >> 0x8);

			TxHeader.Identifier = (EXTD_TX_ID + 0xE);			/*Extended transmit ID : 0x1801A1FE */
			HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

			/*check for dirty delay to complete the CAN data transfer*/
			returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);
		}

		if(returnStatus == 0)	/*Check the status of immediate previous frame, if error is detected then skip further data transmit*/
		{
			/*Cycle-2, 4th frame*/
			CAN_Tx_Data[0] = IgnitionKeyStatus;

			CAN_Tx_Data[1] = ((cellVoltageAndCurrent.CC2_Current > DISCHARGE_CURRENT_THRESHOLD ) && (cellVoltageAndCurrent.CC2_Current < CHARGE_CURRENT_THRESHOLD)) ?
					0x00 : ((cellVoltageAndCurrent.CC2_Current <= DISCHARGE_CURRENT_THRESHOLD ) ? 0x01 : 0x02);

			CAN_Tx_Data[2] = BMS_PresentStateStatus.presentStateStatus;
			CAN_Tx_Data[3] = chargeTerminationStatus;
			CAN_Tx_Data[4] = BMS_PresentStateStatus.idleAfterChargeBalancingTimeoutStatus;
			CAN_Tx_Data[5] = read_BQ_SleepStateStatus;
			CAN_Tx_Data[6] = 0;	/*Reserved for hand break*/
			CAN_Tx_Data[7] = chargerDetectionFlag;

			TxHeader.Identifier = (EXTD_TX_ID + 0xF);			/*Extended transmit ID : 0x1801A1FF */
			HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

			/*check for dirty delay to complete the CAN data transfer*/
			returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);
		}

		if(returnStatus == 0)	/*Check the status of immediate previous frame, if error is detected then skip further data transmit*/
		{
			/*Cycle-2, 5th frame*/
			CAN_Tx_Data[0] = temperatureInCelsius.BQ_CFETOFF_Temp;
			CAN_Tx_Data[1] = temperatureInCelsius.BQ_TS1_Temp;
			CAN_Tx_Data[2] = temperatureInCelsius.BQ_HDQ_Temp;
			CAN_Tx_Data[3] = temperatureInCelsius.controller_TS1_Temp;
			CAN_Tx_Data[4] = temperatureInCelsius.controller_TS2_Temp;
			CAN_Tx_Data[5] = temperatureInCelsius.controller_TS3_Temp;
			CAN_Tx_Data[6] = temperatureInCelsius.BQ_InternalTemp;
			CAN_Tx_Data[7] = temperatureInCelsius.BQ_TS3_Temp;

			TxHeader.Identifier = (EXTD_TX_ID + 0x10);			/*Extended transmit ID : 0x1801A200 */
			HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

			/*check for dirty delay to complete the CAN data transfer*/
			returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);
		}

		if(returnStatus == 0)	/*Check the status of immediate previous frame, if error is detected then skip further data transmit*/
		{
			/*Cycle-2, 6th frame*/
			CAN_Tx_Data[0] = BQ_ReedBack_CHGFET_Status;
			CAN_Tx_Data[1] = BQ_ReedBack_DSGFET_Status;
			CAN_Tx_Data[2] = BQ_Faults.SafetyStatus;
			CAN_Tx_Data[3] = BQ_Faults.PermanentFail;
			CAN_Tx_Data[4] = ((BQ_Faults.OTC_Fault << 7) | (BQ_Faults.SCD_Fault << 6) |  (BQ_Faults.OCD_Fault << 5) |  (BQ_Faults.OCC_Fault << 4) | (BQ_Faults.PUV_Fault << 3) | (BQ_Faults.POV_Fault << 2) | (BQ_Faults.CUV_Fault << 1) | BQ_Faults.COV_Fault);
			CAN_Tx_Data[5] = ((BQ_Faults.UTF_Fault << 6) | (0 << 5) |  (BQ_Faults.UTD_Fault << 4) | (BQ_Faults.UTC_Fault << 3) | (BQ_Faults.OTINT_Fault << 2) | (BQ_Faults.OTF_Fault << 1) | BQ_Faults.OTD_Fault);

			/*Beyond BQ cell voltage reading limit, the cell voltage is converted to negative as BQ cell voltage reading limit ranges from -0.2 V to 5.5 V*/
			cellDisconnectStatus = ((minCellVoltage < -5800) || (BQ_Faults.SOV_PF == 1)) ? 1 : 0;

			CAN_Tx_Data[6] = ((BQ_Faults.OCDL_PF << 6) |  (BQ_Faults.SCDL_PF << 5) |  (cellDisconnectStatus << 4) | (BQ_Faults.SUV_PF << 3) | (BQ_Faults.SOV_PF << 2) | (BQ_Faults.DFETF_PF << 1) | BQ_Faults.CFETF_PF);
			CAN_Tx_Data[7] = 0;
			TxHeader.Identifier = (EXTD_TX_ID + 0x11);			/*Extended transmit ID : 0x1801A201*/
			HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

			/*check for dirty delay to complete the CAN data transfer*/
			returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);
		}

		if(returnStatus == 0)	/*Check the status of immediate previous frame, if error is detected then skip further data transmit*/
		{
			/*Cycle-2, 7th frame*/
			CAN_Tx_Data[0] = (BMS_HW_VERSION & 0xFF);
			CAN_Tx_Data[1] = (BMS_HW_VERSION >> 8);
			CAN_Tx_Data[2] = (BMS_SW_VERSION_MAJOR & 0xFF);
			CAN_Tx_Data[3] = (BMS_SW_VERSION_MAJOR >> 8);
			CAN_Tx_Data[4] = BMS_SW_VERSION_MINOR;
			CAN_Tx_Data[5] = BMS_SW_VERSION_PATCH;
			CAN_Tx_Data[6] = BMS_SW_VERSION_FEATURE;
			CAN_Tx_Data[7] = BMS_SW_VERSION_STATUS;

			TxHeader.Identifier = (EXTD_TX_ID + 0x12);			/*Extended transmit ID : 0x1801A202 */
			HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

			/*check for dirty delay to complete the CAN data transfer*/
			returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);
		}

		if(returnStatus == 0)	/*Check the status of immediate previous frame, if error is detected then skip further data transmit*/
		{
			/*Cycle-2, 8th frame*/
			CAN_Tx_Data[0] = (CLIENT_UNQ_NUMBER & 0xFF);
			CAN_Tx_Data[1] = (CLIENT_UNQ_NUMBER >> 8);
			CAN_Tx_Data[2] = BMS_SERIES;
			CAN_Tx_Data[3] = (BMS_SOFTWARE_UPDATE & 0xFF);
			CAN_Tx_Data[4] = (BMS_SOFTWARE_UPDATE >> 8);
			CAN_Tx_Data[5] = BMS_CONFIG_MODIFY_COUNT;
			CAN_Tx_Data[6] = 0;
			CAN_Tx_Data[7] = 0;

			TxHeader.Identifier = (EXTD_TX_ID + 0x13);			/*Extended transmit ID : 0x1801A203 */
			HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

			/*check for dirty delay to complete the CAN data transfer*/
			returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);
		}
	}
	return returnStatus;
}

int16_t charger_CAN_CommunicationSetup(void)
{
	int16_t returnStatus = 0;

	CAN_chargerSetVolatge = (activeCells.totalNumberOfCellsUsed * (chargeTerminationConfig.minCellThreshold + 50)) / 100;

	if((chargerWakeUp == 0xAA) || (charger_ACK_Status == 0))
	{
		chargerConnectionStatus = 1;
	}
	else
	{
		chargerConnectionStatus = 0;
	}

	if(chargerWakeUp == 0xAA)
	{
		CAN_Tx_Data[0] = ((PUV_FaultConfig.faultThreshold / 100) >> 8) & 0xFF;
		CAN_Tx_Data[1] = (PUV_FaultConfig.faultThreshold / 100) & 0xFF;
		CAN_Tx_Data[2] = ((POV_FaultConfig.faultThreshold / 100) >> 8) & 0xFF;
		CAN_Tx_Data[3] = (POV_FaultConfig.faultThreshold / 100) & 0xFF;
		if(maxChargerCurrent == 0)
		{
			CAN_Tx_Data[4] = (CAN_CHGR_DEFAULT_SET_CURRENT >> 8) & 0xFF;
			CAN_Tx_Data[5] = (CAN_CHGR_DEFAULT_SET_CURRENT & 0xFF);
		}
		else
		{
			CAN_Tx_Data[4] = ((maxChargerCurrent + 20) >> 8) & 0xFF;	/*Ex:25Amp*/
			CAN_Tx_Data[5] = ((maxChargerCurrent + 20) & 0xFF);
		}

		CAN_Tx_Data[6] = 0;	/*Reserved*/
		CAN_Tx_Data[7] = 0;	/*Reserved*/

		TxHeader.Identifier = CHGR_INIT_RESPONSE_EXTD_TX_ID;
		HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

		/*check for dirty delay to complete the CAN data transfer*/
		returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);

		chargerWakeUp = 0;		/*Reset to default value*/
		charger_ACK_Status = 1; /*Reset to NACK value*/
	}

	if((charger_ACK_Status == 0) && (chargeFrameTransmitStatus == 1))
	{
		chargeFrameTransmitStatus = 0;

		CAN_Tx_Data[0] = (CAN_chargerSetVolatge >> 8) & 0xFF;
		CAN_Tx_Data[1] = (CAN_chargerSetVolatge & 0xFF);

		if(CAN_CHG_CurrentlimitStatus == 0)
		{
			if(maxChargerCurrent == 0)
			{
				CAN_Tx_Data[2] = (CAN_CHGR_DEFAULT_SET_CURRENT >> 8) & 0xFF;
				CAN_Tx_Data[3] = (CAN_CHGR_DEFAULT_SET_CURRENT & 0xFF);
			}
			else
			{
				CAN_Tx_Data[2] = ((maxChargerCurrent - 10) >> 8) & 0xFF;
				CAN_Tx_Data[3] = ((maxChargerCurrent - 10) & 0xFF);
			}
		}
		else
		{
			CAN_Tx_Data[2] = (CAN_CHGR_LOW_SET_CURRENT >> 8) & 0xFF;
			CAN_Tx_Data[3] = (CAN_CHGR_LOW_SET_CURRENT & 0xFF);
		}
		CAN_Tx_Data[4] = 0;
		CAN_Tx_Data[5] = (chargeTerminationStatus == 1) ? 2 : (!BQ_ReedBack_CHGFET_Status);
		CAN_Tx_Data[6] = (0 << 1) | (BQ_ReedBack_CHGFET_Status << 0);
		CAN_Tx_Data[7] = (BQ_Faults.SUV_PF << 7) | (BQ_Faults.SCD_Fault << 6) | (BQ_Faults.OCD_Fault << 5) | (BQ_Faults.OCC_Fault << 4) | (BQ_Faults.PUV_Fault << 3) |  (BQ_Faults.POV_Fault << 2) | (BQ_Faults.UTC_Fault << 1) | (BQ_Faults.OTC_Fault << 0);

		TxHeader.Identifier = CHGR_REPEATED_DATA_EXTD_TX_ID;
		HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

		/*check for dirty delay to complete the CAN data transfer*/
		returnStatus = check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);
	}

	return returnStatus;
}
#endif /*CAN_PROTOCOL_FEATURE_STATUS*/
