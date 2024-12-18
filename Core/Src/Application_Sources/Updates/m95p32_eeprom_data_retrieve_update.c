/*
 * m95p32_eeprom_data_retrieve_update.c
 *
 *  Created on: Dec 7, 2023
 *      Author: Admin
 */

#include "bms_config.h"

#if (M95P32_EEPROM_FEATURE_STATUS == FEATURE_ENABLE)
#include "main.h"
#include "bq769xx.h"
#include "board_defines.h"

#include "bq769xx_data_memory_config_update.h"
#include "wec_std_library.h"
#include "EEPROM_update.h"
#include "m95p32_eeprom.h"
#include "sd_card_update.h"

#include "bms_serial_can_communication_update.h"
#include "m95p32_eeprom_update.h"
#include "m95p32_eeprom_data_retrieve_update.h"

/*CAN driver related section start*/
static uint8_t CAN_Tx_Data[CLIENT_DATA_LENGTH];

extern FDCAN_HandleTypeDef * HAL_CAN;
extern volatile FDCAN_TxHeaderTypeDef TxHeader;

extern CRC_HandleTypeDef hcrc;

int16_t check_CAN_StatusUsingDirtydelay(uint32_t loopCounts, uint32_t waitCounts);
/*CAN driver related section end*/

extern volatile uint8_t current_CHGFET_Status;
extern volatile uint8_t current_DSGFET_Status;

extern volatile uint8_t BQ_ReedBack_CHGFET_Status, BQ_ReedBack_DSGFET_Status;

extern volatile uint8_t IWDG_RelodeStaus;
extern volatile uint8_t userExitConfigUpdateModeRequest;

extern volatile Struct_M95P32_EEPROM_MetaData M95P32_EEPROM_MetaData;
static volatile Struct_M95P32_EEPROM_MetaData M95P32_EEPROM_DataRetrieve_MetaData;

/*Written by @HAL_FDCAN_RxFifo0Callback*/
volatile Struct_EEPROM_Status EEPROM_MasterStatus;
volatile Struct_EEPROM_Status EEPROM_SlaveStatus;

volatile Struct_EEPROM_data_Block EEPROM_DataBlock;

/*Written by @HAL_TIM_PeriodElapsedCallback, @HAL_FDCAN_RxFifo0Callback*/
volatile uint8_t EEPROM_DataRetrievRequestStatus;
volatile int32_t EEPROM_DataRetrieveTimeoutAccumulator;

uint8_t newPathName[20];
static FRESULT returnStatus;

volatile Struct_EEPROM_Data_File dataFile;

volatile uint8_t totalAvailableDays;

volatile uint8_t slaveActualFileNumber;

static UINT byteReadRequest;
static UINT byteRead;

uint32_t dataBlock_CRC;

extern volatile uint8_t buffer[];
volatile uint8_t *readBuffer = buffer;

volatile Struct_M95P32_EEPROM_Data_Backup M95P32_EEPROM_DataBackupRead;

static uint32_t ASCII_TotalDataByteTransferCount;
static uint8_t ASCII_DataTransferRunningStatus;

volatile uint8_t M95P32_ASCII_Buffer[800];
volatile uint16_t ASCII_BufferDataByteCount;

volatile static uint32_t frameRetransmitAccumulator;

int16_t sendStatusToMasterThrough_CAN()
{
	int16_t returnStatus = 0;

	/*6th frame is sent i.e. indexNumber @0x06*/
	CAN_Tx_Data[0] = EEPROM_SlaveStatus.connectionStatus;
	CAN_Tx_Data[1] = EEPROM_SlaveStatus.frameAckStatus;
	CAN_Tx_Data[2] = EEPROM_SlaveStatus.dataStatus;

	CAN_Tx_Data[3] = EEPROM_SlaveStatus.days;
	CAN_Tx_Data[4] = ((EEPROM_SlaveStatus.totalFileSize >> 0) & 0xFF);
	CAN_Tx_Data[5] = ((EEPROM_SlaveStatus.totalFileSize >> 8) & 0xFF);
	CAN_Tx_Data[6] = ((EEPROM_SlaveStatus.transferedFileSize >> 0) & 0xFF);
	CAN_Tx_Data[7] = ((EEPROM_SlaveStatus.transferedFileSize >> 8) & 0xFF);

	TxHeader.Identifier = EEPROM_MASTER_STATUS_ID;
	HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

	/*check for dirty delay to complete the CAN data transfer*/
	returnStatus = check_CAN_StatusUsingDirtydelay(50000, 1);

	return returnStatus;
}

static void checkAvailableDaysOfDdata(void)
{
	if(M95P32_EEPROM_MetaData.EEPROM_ConnectionStatus == 1)
	{
		totalAvailableDays = 1;
	}
	else
	{
		totalAvailableDays = 0;
	}
}

static void checkPresentTransmittedFileNumber(void)
{
	if(M95P32_EEPROM_MetaData.EEPROM_ConnectionStatus == 1)
	{
		slaveActualFileNumber = 1;
	}
	else
	{
		slaveActualFileNumber = 0;
	}
}

static FRESULT EEPROM_OpenFiles(void)
{
	if(M95P32_EEPROM_MetaData.EEPROM_ConnectionStatus == 1)
	{
		dataFile.fileOpenStatus = 1;
		dataFile.totalfileSize = ((uint32_t)M95P32_EEPROM_MetaData.totalDataPageWritten * M95P32_EEPROM_PAGE_SIZE);

		returnStatus = 0;
	}
	else
	{
		returnStatus = 1;
	}

	return returnStatus;
}

void transmitBinaryBlock(uint32_t transmitSize)
{
	uint32_t counter = 0;

	for(counter = 0; counter < transmitSize; counter += 8)
	{
		CAN_Tx_Data[0] = M95P32_ASCII_Buffer[counter + 0];
		CAN_Tx_Data[1] = M95P32_ASCII_Buffer[counter + 1];
		CAN_Tx_Data[2] = M95P32_ASCII_Buffer[counter + 2];
		CAN_Tx_Data[3] = M95P32_ASCII_Buffer[counter + 3];
		CAN_Tx_Data[4] = M95P32_ASCII_Buffer[counter + 4];
		CAN_Tx_Data[5] = M95P32_ASCII_Buffer[counter + 5];
		CAN_Tx_Data[6] = M95P32_ASCII_Buffer[counter + 6];
		CAN_Tx_Data[7] = M95P32_ASCII_Buffer[counter + 7];

		TxHeader.Identifier = EEPROM_MASTER_DATA_ID;
		HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

		/*check for dirty delay to complete the CAN data transfer*/
		check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);

		IWDG_RelodeStaus = 1;
//		HAL_Delay(1);
	}

	dataBlock_CRC = HAL_CRC_Calculate(&hcrc, (uint32_t *)M95P32_ASCII_Buffer, transmitSize);

	CAN_Tx_Data[0] = (dataBlock_CRC >> 0) & 0xFF;
	CAN_Tx_Data[1] = (dataBlock_CRC >> 8) & 0xFF;
	CAN_Tx_Data[2] = (dataBlock_CRC >> 16) & 0xFF;
	CAN_Tx_Data[3] = (dataBlock_CRC >> 24) & 0xFF;
	CAN_Tx_Data[4] = (transmitSize >> 0) & 0xFF;
	CAN_Tx_Data[5] = (transmitSize >> 8) & 0xFF;
	CAN_Tx_Data[6] = 0;
	CAN_Tx_Data[7] = 0;

	TxHeader.Identifier = EEPROM_MASTER_CRC_ID;
	HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

	/*check for dirty delay to complete the CAN data transfer*/
	check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);

}

uint32_t fetchedTotalDataBytes = 0;

static uint8_t tempBuffer[5];
uint8_t headingFrameTransferCount;

void convert_EEPROM_DataTo_ASCII(void)
{

	WEC_STD_Library_memset((void *)M95P32_ASCII_Buffer, 0, WEC_STD_Library_strlen((const char *)M95P32_ASCII_Buffer));

	if(headingFrameTransferCount < 3)
	{
		if(headingFrameTransferCount == 0)
		{
			WEC_STD_Library_sprintf((char *)M95P32_ASCII_Buffer, "Uptime, Max_SOC, Min_SOC, Max_BAT_V, Min_BAT_V, Max_Pack_V, Min_Pack_V, "\
					"MaxCurrent, MinCurrent, MaxCellTemp, MaxCellTempIndex, MinCellTemp, MinCellTempIndex, "\
					"MaxCellDiff, MinCellDiff, AFE_TempMax, AFE_TempMin, FET_TempMax, FET_TempMin, "\
					"MaxCellVolt, DiffAtMaxCellVolt, AVG_AtMaxVolt, CurrentAtMaxVolt, MinCellVolt, DiffAtMinCellVolt, ");
		}
		else if(headingFrameTransferCount == 1)
		{
			WEC_STD_Library_sprintf((char *)M95P32_ASCII_Buffer, "AVG_AtMinVolt, CurrentAtMinVolt, MaxCellVoltIndex, MinCellVoltIndex, TS1_Fail, TS2_Fail, "\
					"TS3_Fail, TS4_Fail, TS5_Fail, TS6_Fail, TSF_Fail, "\
					"SOH, Capacity_mAh, COV, CUV, POV, PUV, "\
					"OCC, OCD, SCD, OTC, OTD, OTF, "\
					"OTINT, UTC, UTD, UTF, RVSR, CFETF, "\
					"DFETF, SOV, SUV, OpenWire, SCDL, OCDL, "\
					"ThermalRunawayWarning, HighTempWarning, SF, PF, ");
		}
		else if(headingFrameTransferCount == 2)
		{
			WEC_STD_Library_sprintf((char *)M95P32_ASCII_Buffer, "IGN_Status, CHG_Dect, CHG_CAN_Conn, SystemState, CHG_Termination, "\
					"IdleAfter_CHG_CB_Timeout, SleepStatus, CHG_FET_STatus, DSG_FET_Status, "\
					"CB1, CB2, CB3, CB4, CB5, CB6, CB7, CB8, CB9, CB10, CB11, CB12, CB13, CB14, CB15, CB16, CycleCount, SW_V, MR, "\
					"SnapShotTime, C1, C2, C3, C4, C5, C6, C7, C8, C9, C10, C11, C12, C13, C14, C15, C16, "\
					"TS1, TS2, TS3, TS4, TS5, TS6, T_INT, T_FET\r\n");
		}

		ASCII_BufferDataByteCount = WEC_STD_Library_strlen((const char *)M95P32_ASCII_Buffer);

		ASCII_DataTransferRunningStatus = 1;

		headingFrameTransferCount++;
	}
	else
	{
		WEC_STD_Library_memcpy((void *)&M95P32_EEPROM_DataBackupRead, (void *)&readBuffer[ASCII_TotalDataByteTransferCount], M95P32_EEPROM_TRAVERSE_SUB_PAGE_COUNT);
		WEC_STD_Library_sprintf((char *)M95P32_ASCII_Buffer, "%d,%d,%d,%d,%d,%d,%d,"\
				"%d,%d,%d,%d,%d,%d,"\
				"%d,%d,%d,%d,%d,%d,"\
				"%d,%d,%d,%d,%d,%d,"\
				"%d,%d,%d,%d,%d,%d,"\
				"%d,%d,%d,%d,%d,"\
				"%d,%d,%d,%d,%d,%d,"\
				"%d,%d,%d,%d,%d,%d,"\
				"%d,%d,%d,%d,%d,%d,"\
				"%d,%d,%d,%d,%d,%d,"\
				"%d,%d,%d,%d,"\
				"%d,%d,%d,%d,%d,"\
				"%d,%d,%d,%d,"\
				"%d,%d,%d,%d,%d,"\
				"%d,%d,%d,%d,%d,"\
				"%d,%d,%d,%d,%d,"\
				"%d,%d,%d:%d:%d:%d,%d,"\
				"%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\r\n",
				M95P32_EEPROM_DataBackupRead.BMS_upTime, M95P32_EEPROM_DataBackupRead.max_SOC, M95P32_EEPROM_DataBackupRead.min_SOC, (M95P32_EEPROM_DataBackupRead.max_BAT_Volt * 10), (M95P32_EEPROM_DataBackupRead.min_BAT_Volt * 10), (M95P32_EEPROM_DataBackupRead.max_Pack_Volt * 10), (M95P32_EEPROM_DataBackupRead.min_Pack_Volt * 10),
				(M95P32_EEPROM_DataBackupRead.max_BAT_Current * 10), (M95P32_EEPROM_DataBackupRead.min_BAT_Current * 10), M95P32_EEPROM_DataBackupRead.maxCellTempValue, M95P32_EEPROM_DataBackupRead.maxCellTempIndex, M95P32_EEPROM_DataBackupRead.minCellTempValue, M95P32_EEPROM_DataBackupRead.minCellTempIndex,
				M95P32_EEPROM_DataBackupRead.maxCellVoltDifference, M95P32_EEPROM_DataBackupRead.minCellVoltDifference, M95P32_EEPROM_DataBackupRead.AFE_Temp_Max, M95P32_EEPROM_DataBackupRead.AFE_Temp_Min, M95P32_EEPROM_DataBackupRead.MOSFET_Temp_Max, M95P32_EEPROM_DataBackupRead.MOSFET_Temp_Min,
				M95P32_EEPROM_DataBackupRead.maxCellVolt, M95P32_EEPROM_DataBackupRead.differenceAtMaxVolt, M95P32_EEPROM_DataBackupRead.AverageAtMaxVolt, (M95P32_EEPROM_DataBackupRead.CurentAtMaxVolt * 10), M95P32_EEPROM_DataBackupRead.minCellVolt, M95P32_EEPROM_DataBackupRead.differenceAtMinVolt,
				M95P32_EEPROM_DataBackupRead.AverageAtMinVolt, (M95P32_EEPROM_DataBackupRead.CurentAtMinVolt * 10), M95P32_EEPROM_DataBackupRead.maxCellVoltIndex, M95P32_EEPROM_DataBackupRead.minCellVoltIndex, (M95P32_EEPROM_DataBackupRead.TS_FailureStatus >> 0) & 0x1, (M95P32_EEPROM_DataBackupRead.TS_FailureStatus >> 1) & 0x1,
				(M95P32_EEPROM_DataBackupRead.TS_FailureStatus >> 2) & 0x1, (M95P32_EEPROM_DataBackupRead.TS_FailureStatus >> 3) & 0x1, (M95P32_EEPROM_DataBackupRead.TS_FailureStatus >> 4) & 0x1, (M95P32_EEPROM_DataBackupRead.TS_FailureStatus >> 5) & 0x1, (M95P32_EEPROM_DataBackupRead.TS_FailureStatus >> 6) & 0x1,
				M95P32_EEPROM_DataBackupRead.SOH, M95P32_EEPROM_DataBackupRead.BMS_AvailableCapacity, (M95P32_EEPROM_DataBackupRead.faults >> 0) & 0x1 /*COV*/, (M95P32_EEPROM_DataBackupRead.faults >> 1) & 0x1 /*CUV*/, (M95P32_EEPROM_DataBackupRead.faults >> 2) & 0x1 /*POV*/, (M95P32_EEPROM_DataBackupRead.faults >> 3) & 0x1 /*PUV*/,
				(M95P32_EEPROM_DataBackupRead.faults >> 4) & 0x1 /*OCC*/, (M95P32_EEPROM_DataBackupRead.faults >> 5) & 0x1 /*OCD*/, (M95P32_EEPROM_DataBackupRead.faults >> 6) & 0x1 /*SCD*/, (M95P32_EEPROM_DataBackupRead.faults >> 7) & 0x1 /*OTC*/, (M95P32_EEPROM_DataBackupRead.faults >> 8) & 0x1 /*OTD*/, (M95P32_EEPROM_DataBackupRead.faults >> 9) & 0x1 /*OTF*/,
				(M95P32_EEPROM_DataBackupRead.faults >> 10) & 0x1 /*OTINT*/, (M95P32_EEPROM_DataBackupRead.faults >> 11) & 0x1 /*UTC*/, (M95P32_EEPROM_DataBackupRead.faults >> 12) & 0x1 /*UTD*/, (M95P32_EEPROM_DataBackupRead.faults >> 14) & 0x1 /*UTF*/, (M95P32_EEPROM_DataBackupRead.faults >> 15) & 0x1 /*RVSR*/, (M95P32_EEPROM_DataBackupRead.faults >> 16) & 0x1 /*CFETF*/,
				(M95P32_EEPROM_DataBackupRead.faults >> 17) & 0x1 /*DFETF*/, (M95P32_EEPROM_DataBackupRead.faults >> 18) & 0x1 /*SOV*/, (M95P32_EEPROM_DataBackupRead.faults >> 19) & 0x1 /*SUV*/, (M95P32_EEPROM_DataBackupRead.faults >> 20) & 0x1 /*OpenWire*/, (M95P32_EEPROM_DataBackupRead.faults >> 21) & 0x1 /*SCDL*/, (M95P32_EEPROM_DataBackupRead.faults >> 22) & 0x1 /*OCDL*/,
				(M95P32_EEPROM_DataBackupRead.faults >> 24) & 0x1 /*ThermalRunawayAlarm*/, (M95P32_EEPROM_DataBackupRead.faults >> 25) & 0x1 /*HighTempAlarm*/, (M95P32_EEPROM_DataBackupRead.faults >> 26) & 0x1 /*SF*/, (M95P32_EEPROM_DataBackupRead.faults >> 27) & 0x1 /*PF*/,

				(M95P32_EEPROM_DataBackupRead.BMS_Status >> 0) & 0x1/*Ignition*/, (M95P32_EEPROM_DataBackupRead.BMS_Status >> 1) & 0x1/*Charger Detect*/, (M95P32_EEPROM_DataBackupRead.BMS_Status >> 2) & 0x1/*Charger Connection*/, (M95P32_EEPROM_DataBackupRead.BMS_Status >> 3) & 0x3/*SystemState*/, (M95P32_EEPROM_DataBackupRead.BMS_Status >> 5) & 0x1/*Charge Termination*/,
				(M95P32_EEPROM_DataBackupRead.BMS_Status >> 6) & 0x1/*CB Timeout*/, (M95P32_EEPROM_DataBackupRead.BMS_Status >> 7) & 0x1 /*SleepStatus*/, (M95P32_EEPROM_DataBackupRead.BMS_Status >> 8) & 0x1 /*CFET_Status*/, (M95P32_EEPROM_DataBackupRead.BMS_Status >> 9) & 0x1 /*DFET_Status*/,

				(M95P32_EEPROM_DataBackupRead.balancingStatus >> 0) & 0x1/*CB1*/, (M95P32_EEPROM_DataBackupRead.balancingStatus >> 1) & 0x1/*CB2*/, (M95P32_EEPROM_DataBackupRead.balancingStatus >> 2) & 0x1/*CB3*/, (M95P32_EEPROM_DataBackupRead.balancingStatus >> 3) & 0x1/*CB4*/, (M95P32_EEPROM_DataBackupRead.balancingStatus >> 4) & 0x1/*CB5*/,
				(M95P32_EEPROM_DataBackupRead.balancingStatus >> 5) & 0x1/*CB6*/, (M95P32_EEPROM_DataBackupRead.balancingStatus >> 6) & 0x1/*CB7*/, (M95P32_EEPROM_DataBackupRead.balancingStatus >> 7) & 0x1/*CB8*/, (M95P32_EEPROM_DataBackupRead.balancingStatus >> 8) & 0x1/*CB9*/, (M95P32_EEPROM_DataBackupRead.balancingStatus >> 9) & 0x1/*CB10*/,
				(M95P32_EEPROM_DataBackupRead.balancingStatus >> 10) & 0x1/*CB11*/, (M95P32_EEPROM_DataBackupRead.balancingStatus >> 11) & 0x1/*CB12*/, (M95P32_EEPROM_DataBackupRead.balancingStatus >> 12) & 0x1/*CB13*/, (M95P32_EEPROM_DataBackupRead.balancingStatus >> 13) & 0x1/*CB14*/, (M95P32_EEPROM_DataBackupRead.balancingStatus >> 14) & 0x1/*CB15*/,
				(M95P32_EEPROM_DataBackupRead.balancingStatus >> 15) & 0x1/*CB16*/, M95P32_EEPROM_DataBackupRead.cycleCount, M95P32_EEPROM_DataBackupRead.clientUniqueNumber, M95P32_EEPROM_DataBackupRead.BMS_Series, M95P32_EEPROM_DataBackupRead.SW_Updates, M95P32_EEPROM_DataBackupRead.configModifyCount, M95P32_EEPROM_DataBackupRead.CV_MinorUpdates,

				M95P32_EEPROM_DataBackupRead.screenshotTimeStamp, M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[0], M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[1], M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[2], M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[3], M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[4],
				M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[5], M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[6], M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[7], M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[8], M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[9],
				M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[10], M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[11], M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[12], M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[13], M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[14], M95P32_EEPROM_DataBackupRead.cellVoltageSnapShot[15],
				M95P32_EEPROM_DataBackupRead.temperatureSensorSnapShot[0], M95P32_EEPROM_DataBackupRead.temperatureSensorSnapShot[1], M95P32_EEPROM_DataBackupRead.temperatureSensorSnapShot[2], M95P32_EEPROM_DataBackupRead.temperatureSensorSnapShot[3], M95P32_EEPROM_DataBackupRead.temperatureSensorSnapShot[4],
				M95P32_EEPROM_DataBackupRead.temperatureSensorSnapShot[5], M95P32_EEPROM_DataBackupRead.temperatureSensorSnapShot[6], M95P32_EEPROM_DataBackupRead.temperatureSensorSnapShot[7]);

		ASCII_BufferDataByteCount = WEC_STD_Library_strlen((const char *)M95P32_ASCII_Buffer);

		ASCII_TotalDataByteTransferCount += M95P32_EEPROM_TRAVERSE_SUB_PAGE_COUNT;

		if(ASCII_TotalDataByteTransferCount < byteReadRequest)
		{
			ASCII_DataTransferRunningStatus = 1;
		}
		else
		{
			ASCII_DataTransferRunningStatus = 0;
			ASCII_TotalDataByteTransferCount = 0;
		}

	}



}

void read_EEPROM_Data(void)
{
	for(uint32_t counter = 0; counter < byteReadRequest; counter += M95P32_EEPROM_MAX_DATA_TRANSFER_BYTE)
	{
		M95P32_EEPROM_DataRetrieve_MetaData.readAddress = ((M95P32_EEPROM_DataRetrieve_MetaData.pageStartNumber * M95P32_EEPROM_PAGE_SIZE) + fetchedTotalDataBytes) % M95P32_EEPROM_DATA_END_SECTION;

		tempBuffer[0] = M95P32_EEPROM_CMD_READ;
		tempBuffer[1] = (M95P32_EEPROM_DataRetrieve_MetaData.readAddress >> 16) & 0xFF;
		tempBuffer[2] = (M95P32_EEPROM_DataRetrieve_MetaData.readAddress >> 8) & 0xFF;
		tempBuffer[3] = (M95P32_EEPROM_DataRetrieve_MetaData.readAddress >> 0) & 0xFF;
		M95P32_EEPROM_ReadCommandWithData(tempBuffer, 4, (uint8_t *)&readBuffer[counter], M95P32_EEPROM_MAX_DATA_TRANSFER_BYTE);

		fetchedTotalDataBytes += ((byteReadRequest - counter) >= M95P32_EEPROM_MAX_DATA_TRANSFER_BYTE) ? M95P32_EEPROM_MAX_DATA_TRANSFER_BYTE : (byteReadRequest - counter);
	}

	byteRead = byteReadRequest;
}

void transferDataFile(void)
{
	if(M95P32_EEPROM_MetaData.EEPROM_ConnectionStatus == 1)
	{
		returnStatus = EEPROM_OpenFiles();

		while((dataFile.totalfileSize > dataFile.transmitfileSize) && (EEPROM_DataRetrieveTimeoutAccumulator < (int32_t)EEPROM_TIMEOUT))
		{
			WEC_STD_Library_memset((void *)&EEPROM_MasterStatus, 0, sizeof(EEPROM_MasterStatus));

			if(EEPROM_DataRetrieveTimeoutAccumulator < (int32_t)EEPROM_TIMEOUT)
			{
				frameRetransmitAccumulator = 100;
				while((EEPROM_MasterStatus.connectionStatus != EEPROM_RUNNING) && (EEPROM_MasterStatus.frameAckStatus != EEPROM_ACK)
						&& (EEPROM_DataRetrieveTimeoutAccumulator < (int32_t)EEPROM_TIMEOUT))
				{
					if(frameRetransmitAccumulator >= 100)
					{
						EEPROM_SlaveStatus.connectionStatus 	= EEPROM_RUNNING;
						EEPROM_SlaveStatus.frameAckStatus		= EEPROM_ACK_IDLE;
						EEPROM_SlaveStatus.dataStatus			= (returnStatus == FR_OK) ? EEPROM_START : EEPROM_ERROR;
						EEPROM_SlaveStatus.days					= slaveActualFileNumber;
						EEPROM_SlaveStatus.totalFileSize		= dataFile.totalfileSize / 1024;
						EEPROM_SlaveStatus.transferedFileSize 	= dataFile.transmitfileSize / 1024;

						sendStatusToMasterThrough_CAN();
					}
					HAL_Delay(50);//100
					frameRetransmitAccumulator += 50;
				}
				frameRetransmitAccumulator = 0;

				WEC_STD_Library_memset((void *)&EEPROM_MasterStatus, 0, sizeof(EEPROM_MasterStatus));
			}

			if(EEPROM_DataRetrieveTimeoutAccumulator < (int32_t)EEPROM_TIMEOUT)
			{
				if(ASCII_DataTransferRunningStatus == 0)
				{
					/*Data Byte Read section*/
					if(dataFile.totalfileSize >= (dataFile.transmitfileSize + EEPROM_DATA_BLOCK_SIZE))
					{
						byteReadRequest = EEPROM_DATA_BLOCK_SIZE;
					}
					else
					{
						byteReadRequest = (dataFile.totalfileSize - dataFile.transmitfileSize);
					}

					byteRead = 0;
					WEC_STD_Library_memset((void *)readBuffer, 0, byteReadRequest);
					read_EEPROM_Data();
				}

				convert_EEPROM_DataTo_ASCII();

				if(byteReadRequest == byteRead)
				{
					if(ASCII_DataTransferRunningStatus == 0)
					{
						dataFile.transmitfileSize  += byteRead;
					}

					transmitBinaryBlock(ASCII_BufferDataByteCount);

					if((dataFile.transmitfileSize % (1024 * 50)) == 0)
					{
						exit_CONFIG_UPDATE_Mode();
						enter_CONFIG_UPDATE_Mode();
					}
				}
			}

			if(EEPROM_DataRetrieveTimeoutAccumulator < (int32_t)EEPROM_TIMEOUT)
			{
				WEC_STD_Library_memset((void *)&EEPROM_MasterStatus, 0, sizeof(EEPROM_MasterStatus));

				EEPROM_SlaveStatus.connectionStatus 	= EEPROM_RUNNING;
				EEPROM_SlaveStatus.frameAckStatus		= EEPROM_ACK_IDLE;
				EEPROM_SlaveStatus.dataStatus			= EEPROM_END;
				EEPROM_SlaveStatus.days				= slaveActualFileNumber;

				sendStatusToMasterThrough_CAN();

				frameRetransmitAccumulator = 100;
				while((EEPROM_MasterStatus.connectionStatus != EEPROM_RUNNING) && (EEPROM_MasterStatus.frameAckStatus != EEPROM_ACK)
						&& (EEPROM_DataRetrieveTimeoutAccumulator < (int32_t)EEPROM_TIMEOUT))
				{
					if(frameRetransmitAccumulator >= 100)
					{
					EEPROM_SlaveStatus.connectionStatus 	= EEPROM_RUNNING;
					EEPROM_SlaveStatus.frameAckStatus		= EEPROM_ACK_IDLE;
					EEPROM_SlaveStatus.dataStatus			= EEPROM_END;
					EEPROM_SlaveStatus.days				= slaveActualFileNumber;

					sendStatusToMasterThrough_CAN();
					}
					HAL_Delay(50);//100
					frameRetransmitAccumulator += 50;
				}
				frameRetransmitAccumulator = 0;

				WEC_STD_Library_memset((void *)&EEPROM_MasterStatus, 0, sizeof(EEPROM_MasterStatus));
			}

			IWDG_RelodeStaus = 1;
		}

		if(EEPROM_DataRetrieveTimeoutAccumulator < (int32_t)EEPROM_TIMEOUT)
		{
			frameRetransmitAccumulator = 100;
			while((EEPROM_MasterStatus.connectionStatus != EEPROM_END) && (EEPROM_DataRetrieveTimeoutAccumulator < (int32_t)EEPROM_TIMEOUT))
			{
				if(frameRetransmitAccumulator >= 100)
				{
					EEPROM_SlaveStatus.connectionStatus 	= EEPROM_END;
					EEPROM_SlaveStatus.frameAckStatus		= EEPROM_ACK_IDLE;
					EEPROM_SlaveStatus.dataStatus			= EEPROM_IDLE;
					EEPROM_SlaveStatus.days				= slaveActualFileNumber;

					sendStatusToMasterThrough_CAN();
				}
				HAL_Delay(50);//100
				frameRetransmitAccumulator += 50;
			}
			frameRetransmitAccumulator = 0;

			WEC_STD_Library_memset((void *)&EEPROM_MasterStatus, 0, sizeof(EEPROM_MasterStatus));
		}

		WEC_STD_Library_memset((void *)&dataFile, 0, sizeof(dataFile));
		WEC_STD_Library_memset((void *)&M95P32_EEPROM_DataRetrieve_MetaData, 0, sizeof(M95P32_EEPROM_DataRetrieve_MetaData));
		fetchedTotalDataBytes = 0;

		ASCII_DataTransferRunningStatus = 0;
		ASCII_TotalDataByteTransferCount = 0;
		headingFrameTransferCount = 0;
	}
}


void EEPROM_DataRequestHandle(void)
{
	uint8_t temp_Status;

	/*BMS is requested to give number of days of data stored*/
	if((EEPROM_MasterStatus.connectionStatus == EEPROM_START) && (EEPROM_MasterStatus.days == 0/*Inquiry*/))
	{
		checkAvailableDaysOfDdata();

		WEC_STD_Library_memset((void *)&EEPROM_MasterStatus, 0, sizeof(EEPROM_MasterStatus));

		EEPROM_SlaveStatus.connectionStatus 	= EEPROM_START;
		EEPROM_SlaveStatus.frameAckStatus		= EEPROM_ACK_IDLE;
		EEPROM_SlaveStatus.dataStatus			= (totalAvailableDays > 0) ? EEPROM_IDLE : EEPROM_ERROR;
		EEPROM_SlaveStatus.days					= totalAvailableDays;
		EEPROM_SlaveStatus.totalFileSize		= 0;
		EEPROM_SlaveStatus.transferedFileSize	= 0;

		sendStatusToMasterThrough_CAN();
	}

	/*BMS is requested to give data of particular day*/
	if((EEPROM_MasterStatus.connectionStatus == EEPROM_RUNNING) && (EEPROM_MasterStatus.dataStatus == EEPROM_START))
	{
		checkPresentTransmittedFileNumber();

		if(slaveActualFileNumber > 0)
		{
			/*****Configuration update mode of the BMS is entered*****/
			DSG_OFF();

			temp_Status = (1 << CHGFET_BIT_POS);
			writeDataFromSubCommand(FET_CONTROL, &temp_Status, 1);

			current_CHGFET_Status = DISABLE_FET;
			current_DSGFET_Status = DISABLE_FET;

			enter_CONFIG_UPDATE_Mode();

			/*Read back both FET status from AFE*/
			readWithDirectCommand(FET_STATUS, &temp_Status, 1);
			BQ_ReedBack_CHGFET_Status = ( (temp_Status >> 0) & 0x1 );
			BQ_ReedBack_DSGFET_Status = ( (temp_Status >> 2) & 0x1 );
			/***********************************************************/

			WEC_STD_Library_memcpy((void *)&M95P32_EEPROM_DataRetrieve_MetaData, (const void *)&M95P32_EEPROM_MetaData, sizeof(Struct_M95P32_EEPROM_MetaData));

			transferDataFile();

			/*****Configuration update mode of the BMS is exited*****/
			exit_CONFIG_UPDATE_Mode();

			writeWithDirectCommand(ALARM_STATUS, 0xFFFF);
			userExitConfigUpdateModeRequest = 1;
			/***********************************************************/

		}
	}

	if(EEPROM_DataRetrieveTimeoutAccumulator >= 20000)
	{
		if(dataFile.fileOpenStatus == 1)
		{
			WEC_STD_Library_memset((void *)&dataFile, 0, sizeof(dataFile));
		}

		WEC_STD_Library_memset((void *)&EEPROM_SlaveStatus, 0, sizeof(EEPROM_SlaveStatus));
		WEC_STD_Library_memset((void *)&EEPROM_MasterStatus, 0, sizeof(EEPROM_MasterStatus));

		totalAvailableDays = 0;
		slaveActualFileNumber = 0;

		EEPROM_DataRetrievRequestStatus = 0;
		EEPROM_DataRetrieveTimeoutAccumulator = 0;

		fetchedTotalDataBytes = 0;
		headingFrameTransferCount = 0;
	}
}


#endif /*M95P32_EEPROM_FEATURE_STATUS*/
