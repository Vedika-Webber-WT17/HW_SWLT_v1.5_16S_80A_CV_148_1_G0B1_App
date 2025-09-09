/*
 * sd_card_data_retrieve_update.c
 *
 *  Created on: 15-Apr-2023
 *      Author: Admin
 */

#include "bms_config.h"

#if (MICRO_SD_CARD_FEATURE_STATUS == FEATURE_ENABLE)

#include "bq769xx.h"

#include "bq769xx_data_memory_config_update.h"
#include "wec_std_library.h"
#include "sd_card_update.h"

#include "bms_serial_can_communication_update.h"
#include "sd_card_data_retrieve_update.h"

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

extern volatile Struct_Config_File config_File;
extern volatile Struct_Data_File data_File;

/*Written by @HAL_FDCAN_RxFifo0Callback*/
volatile Struct_uSD_Card_Status uSD_Card_MasterStatus;

volatile Struct_uSD_Card_Status uSD_Card_SlaveStatus;

volatile Struct_uSD_Card_data_Block uSD_Card_DataBlock;

/*Written by @HAL_TIM_PeriodElapsedCallback, @HAL_FDCAN_RxFifo0Callback*/
volatile uint8_t uSD_CardDataRetrievRequestStatus;
volatile int32_t uSD_CardDataRetrieveTimeoutAccumulator;

//volatile uint8_t SD_CardDataRetrieveConfigUpdateModeStatus = 0;

uint8_t newPathName[20];
static FRESULT returnStatus;

volatile Struct_uSD_Card_Data_File dataFile;

volatile uint8_t totalAvailableDays;

volatile uint8_t slaveActualFileNumber;

//volatile uint8_t fileUploadCompleteStatus;

static UINT byteReadRequest;
static UINT byteRead;

uint32_t dataBlock_CRC;

extern volatile uint8_t buffer[];
volatile uint8_t *readBuffer = buffer;

volatile static uint32_t frameRetransmitAccumulator;

int16_t sendStatusToMasterThrough_CAN()
{
	int16_t returnStatus = 0;

	/*6th frame is sent i.e. indexNumber @0x06*/
	CAN_Tx_Data[0] = uSD_Card_SlaveStatus.connectionStatus;
	CAN_Tx_Data[1] = uSD_Card_SlaveStatus.frameAckStatus;
	CAN_Tx_Data[2] = uSD_Card_SlaveStatus.dataStatus;

	CAN_Tx_Data[3] = uSD_Card_SlaveStatus.days;
	CAN_Tx_Data[4] = ((uSD_Card_SlaveStatus.totalFileSize >> 0) & 0xFF);
	CAN_Tx_Data[5] = ((uSD_Card_SlaveStatus.totalFileSize >> 8) & 0xFF);
	CAN_Tx_Data[6] = ((uSD_Card_SlaveStatus.transferedFileSize >> 0) & 0xFF);
	CAN_Tx_Data[7] = ((uSD_Card_SlaveStatus.transferedFileSize >> 8) & 0xFF);

	TxHeader.Identifier = SD_CARD_MASTER_STATUS_ID;
	HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

	/*check for dirty delay to complete the CAN data transfer*/
	returnStatus = check_CAN_StatusUsingDirtydelay(50000, 1);

	return returnStatus;
}

static void checkAvailableDaysOfDdata(void)
{
	if(config_File.SD_CardStatus == FR_OK)
	{
		WEC_STD_Library_sprintf((char *)newPathName, "%d.csv", SD_CARD_BACKUP_TOTAL_DAYS);
		/* Open file to write/ create a file if it doesn't exist */
		returnStatus = f_open((FIL *)&dataFile.fil, (const TCHAR*)newPathName, FA_READ);

		if(returnStatus == FR_OK)
		{
			totalAvailableDays = SD_CARD_BACKUP_TOTAL_DAYS;

			f_close((FIL *)&dataFile.fil);
		}
		else if(config_File.presentFileNumber > 0)
		{
			totalAvailableDays = config_File.presentFileNumber;
		}
		else
		{
			totalAvailableDays = 0;
		}
	}
	else
	{
		totalAvailableDays = 0;
	}
}

static void checkPresentTransmittedFileNumber(void)
{
	if(config_File.SD_CardStatus == FR_OK)
	{
		if((uSD_Card_MasterStatus.days >= 1) && (uSD_Card_MasterStatus.days <= SD_CARD_BACKUP_TOTAL_DAYS)
				&& (uSD_Card_MasterStatus.days <= totalAvailableDays))
		{
			if(((int16_t)config_File.presentFileNumber + (int16_t)1 - (int16_t)uSD_Card_MasterStatus.days) > 0)
			{
				slaveActualFileNumber = config_File.presentFileNumber + 1 - uSD_Card_MasterStatus.days;
			}
			else
			{
				slaveActualFileNumber = SD_CARD_BACKUP_TOTAL_DAYS + (config_File.presentFileNumber + 1 - uSD_Card_MasterStatus.days);
			}
		}
		else
		{
			slaveActualFileNumber = 0;
		}
	}
	else
	{
		slaveActualFileNumber = 0;
	}
}

static FRESULT SD_Card_OpenFiles(void)
{
	WEC_STD_Library_sprintf((char *)newPathName, "%d.csv", slaveActualFileNumber);
	/* Open file to write/ create a file if it doesn't exist */
	returnStatus = f_open((FIL *)&dataFile.fil, (const TCHAR*)newPathName, FA_OPEN_EXISTING | FA_READ);

	if(returnStatus == FR_OK)
	{
		dataFile.fileOpenStatus = 1;

		dataFile.totalfileSize = f_size((FIL *)&dataFile.fil);
	}
	else
	{
		dataFile.fileOpenStatus = 0;
	}

	return returnStatus;
}

void transmitBinaryBlock(uint32_t transmitSize)
{
	uint32_t counter = 0;

	for(counter = 0; counter < transmitSize; counter += 8)
	{
		CAN_Tx_Data[0] = readBuffer[counter + 0];
		CAN_Tx_Data[1] = readBuffer[counter + 1];
		CAN_Tx_Data[2] = readBuffer[counter + 2];
		CAN_Tx_Data[3] = readBuffer[counter + 3];
		CAN_Tx_Data[4] = readBuffer[counter + 4];
		CAN_Tx_Data[5] = readBuffer[counter + 5];
		CAN_Tx_Data[6] = readBuffer[counter + 6];
		CAN_Tx_Data[7] = readBuffer[counter + 7];

		TxHeader.Identifier = SD_CARD_MASTER_DATA_ID;
		HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

		/*check for dirty delay to complete the CAN data transfer*/
		//check_CAN_StatusUsingDirtydelay(50000, 1);
		check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);

		IWDG_RelodeStaus = 1;
//		HAL_Delay(1);
	}

	dataBlock_CRC = HAL_CRC_Calculate(&hcrc, (uint32_t *)readBuffer, transmitSize);

	CAN_Tx_Data[0] = (dataBlock_CRC >> 0) & 0xFF;
	CAN_Tx_Data[1] = (dataBlock_CRC >> 8) & 0xFF;
	CAN_Tx_Data[2] = (dataBlock_CRC >> 16) & 0xFF;
	CAN_Tx_Data[3] = (dataBlock_CRC >> 24) & 0xFF;
	CAN_Tx_Data[4] = (transmitSize >> 0) & 0xFF;
	CAN_Tx_Data[5] = (transmitSize >> 8) & 0xFF;
	CAN_Tx_Data[6] = 0;
	CAN_Tx_Data[7] = 0;

	TxHeader.Identifier = SD_CARD_MASTER_CRC_ID;
	HAL_FDCAN_AddMessageToTxFifoQ(HAL_CAN, (FDCAN_TxHeaderTypeDef *)&TxHeader, CAN_Tx_Data);

	/*check for dirty delay to complete the CAN data transfer*/
	//check_CAN_StatusUsingDirtydelay(50000, 1);
	check_CAN_StatusUsingDirtydelay(CAN_DIRTY_DELAY_WAIT_COUNT, CAN_DIRTY_DELAY_COUNTS);

}

void transferDataFile(void)
{
	if(config_File.SD_CardStatus == FR_OK)
	{
		returnStatus = SD_Card_OpenFiles();

		if(dataFile.fileOpenStatus == 1)
		{
#if 0
			while((uSD_Card_MasterStatus.connectionStatus != SD_CARD_RUNNING) && (uSD_Card_MasterStatus.dataStatus != SD_CARD_START)
					&& (uSD_CardDataRetrieveTimeoutAccumulator < SD_CARD_TIMEOUT))
			{
				;
			}
#endif
			while((dataFile.totalfileSize > dataFile.transmitfileSize) && (uSD_CardDataRetrieveTimeoutAccumulator < (int32_t)SD_CARD_TIMEOUT))
			{
				WEC_STD_Library_memset((void *)&uSD_Card_MasterStatus, 0, sizeof(uSD_Card_MasterStatus));

				if(uSD_CardDataRetrieveTimeoutAccumulator < (int32_t)SD_CARD_TIMEOUT)
				{
					frameRetransmitAccumulator = 100;
					while((uSD_Card_MasterStatus.connectionStatus != SD_CARD_RUNNING) && (uSD_Card_MasterStatus.frameAckStatus != SD_CARD_ACK)
							&& (uSD_CardDataRetrieveTimeoutAccumulator < (int32_t)SD_CARD_TIMEOUT))
					{
						if(frameRetransmitAccumulator >= 100)
						{
							uSD_Card_SlaveStatus.connectionStatus 	= SD_CARD_RUNNING;
							uSD_Card_SlaveStatus.frameAckStatus		= SD_CARD_ACK_IDLE;
							uSD_Card_SlaveStatus.dataStatus			= (returnStatus == FR_OK) ? SD_CARD_START : SD_CARD_ERROR;
							uSD_Card_SlaveStatus.days				= slaveActualFileNumber;
							uSD_Card_SlaveStatus.totalFileSize		= dataFile.totalfileSize / 1024;
							uSD_Card_SlaveStatus.transferedFileSize = dataFile.transmitfileSize / 1024;

							sendStatusToMasterThrough_CAN();
							frameRetransmitAccumulator = 0;
						}
						HAL_Delay(50);//100
						frameRetransmitAccumulator += 50;
					}
					frameRetransmitAccumulator = 0;

					WEC_STD_Library_memset((void *)&uSD_Card_MasterStatus, 0, sizeof(uSD_Card_MasterStatus));
				}

				if(uSD_CardDataRetrieveTimeoutAccumulator < (int32_t)SD_CARD_TIMEOUT)
				{
					/*Data Byte Read section*/
					if(dataFile.totalfileSize >= (dataFile.transmitfileSize + SD_CARD_DATA_BLOCK_SIZE))
					{
						byteReadRequest = SD_CARD_DATA_BLOCK_SIZE;
					}
					else
					{
						byteReadRequest = (dataFile.totalfileSize - dataFile.transmitfileSize);
					}

					byteRead = 0;
					WEC_STD_Library_memset((void *)readBuffer, 0, sizeof(readBuffer));
					returnStatus = f_read((FIL *)&dataFile.fil, (void *)readBuffer, byteReadRequest, &byteRead);

					if(byteReadRequest == byteRead)
					{
						dataFile.transmitfileSize  += byteRead;
						transmitBinaryBlock(byteRead);

						if((dataFile.transmitfileSize % (1024 * 100)) == 0)
						{
							exit_CONFIG_UPDATE_Mode();
							enter_CONFIG_UPDATE_Mode();
//							writeWithDirectCommand(ALARM_STATUS, 0xFFFF);
						}
					}
				}

				if(uSD_CardDataRetrieveTimeoutAccumulator < (int32_t)SD_CARD_TIMEOUT)
				{
					WEC_STD_Library_memset((void *)&uSD_Card_MasterStatus, 0, sizeof(uSD_Card_MasterStatus));

					uSD_Card_SlaveStatus.connectionStatus 	= SD_CARD_RUNNING;
					uSD_Card_SlaveStatus.frameAckStatus		= SD_CARD_ACK_IDLE;
					uSD_Card_SlaveStatus.dataStatus			= SD_CARD_END;
					uSD_Card_SlaveStatus.days				= slaveActualFileNumber;

					sendStatusToMasterThrough_CAN();

					frameRetransmitAccumulator = 100;
					while((uSD_Card_MasterStatus.connectionStatus != SD_CARD_RUNNING) && (uSD_Card_MasterStatus.frameAckStatus != SD_CARD_ACK)
							&& (uSD_CardDataRetrieveTimeoutAccumulator < (int32_t)SD_CARD_TIMEOUT))
					{
						if(frameRetransmitAccumulator >= 100)
						{
							uSD_Card_SlaveStatus.connectionStatus 	= SD_CARD_RUNNING;
							uSD_Card_SlaveStatus.frameAckStatus		= SD_CARD_ACK_IDLE;
							uSD_Card_SlaveStatus.dataStatus			= SD_CARD_END;
							uSD_Card_SlaveStatus.days				= slaveActualFileNumber;

							sendStatusToMasterThrough_CAN();
							frameRetransmitAccumulator = 0;
						}

						HAL_Delay(50);//100
						frameRetransmitAccumulator += 50;
					}
					frameRetransmitAccumulator = 0;

					WEC_STD_Library_memset((void *)&uSD_Card_MasterStatus, 0, sizeof(uSD_Card_MasterStatus));
				}

#if 0
				if(dataFile.totalfileSize > dataFile.transmitfileSize)
				{
					uSD_Card_SlaveStatus.connectionStatus 	= SD_CARD_RUNNING;
					uSD_Card_SlaveStatus.frameAckStatus		= SD_CARD_ACK_IDLE;
					uSD_Card_SlaveStatus.dataStatus			= SD_CARD_START;
					uSD_Card_SlaveStatus.days				= slaveActualFileNumber;

					sendStatusToMasterThrough_CAN();
				}
#endif

				IWDG_RelodeStaus = 1;
			}

			if(uSD_CardDataRetrieveTimeoutAccumulator < (int32_t)SD_CARD_TIMEOUT)
			{
				frameRetransmitAccumulator = 100;
				while((uSD_Card_MasterStatus.connectionStatus != SD_CARD_END) && (uSD_CardDataRetrieveTimeoutAccumulator < (int32_t)SD_CARD_TIMEOUT))
				{
					if(frameRetransmitAccumulator >= 100)
					{
						uSD_Card_SlaveStatus.connectionStatus 	= SD_CARD_END;
						uSD_Card_SlaveStatus.frameAckStatus		= SD_CARD_ACK_IDLE;
						uSD_Card_SlaveStatus.dataStatus			= SD_CARD_IDLE;
						uSD_Card_SlaveStatus.days				= slaveActualFileNumber;

						sendStatusToMasterThrough_CAN();
						frameRetransmitAccumulator = 0;
					}

					HAL_Delay(50);//100
					frameRetransmitAccumulator += 50;
				}
				frameRetransmitAccumulator = 0;

				WEC_STD_Library_memset((void *)&uSD_Card_MasterStatus, 0, sizeof(uSD_Card_MasterStatus));
			}

			f_close((FIL *)&dataFile.fil);

			WEC_STD_Library_memset((void *)&dataFile, 0, sizeof(dataFile));
		}
	}
}


void uSD_CardDataRequestHandle(void)
{
	uint8_t temp_Status;

	/*BMS is requested to give number of days of data stored*/
	if((uSD_Card_MasterStatus.connectionStatus == SD_CARD_START) && (uSD_Card_MasterStatus.days == 0/*Inquiry*/))
	{
		checkAvailableDaysOfDdata();

		WEC_STD_Library_memset((void *)&uSD_Card_MasterStatus, 0, sizeof(uSD_Card_MasterStatus));

		uSD_Card_SlaveStatus.connectionStatus 	= SD_CARD_START;
		uSD_Card_SlaveStatus.frameAckStatus		= SD_CARD_ACK_IDLE;
		uSD_Card_SlaveStatus.dataStatus			= (totalAvailableDays > 0) ? SD_CARD_IDLE : SD_CARD_ERROR;
		uSD_Card_SlaveStatus.days				= totalAvailableDays;
		uSD_Card_SlaveStatus.totalFileSize		= 0;
		uSD_Card_SlaveStatus.transferedFileSize	= 0;

		sendStatusToMasterThrough_CAN();
	}

	/*BMS is requested to give data of particular day*/
	if((uSD_Card_MasterStatus.connectionStatus == SD_CARD_RUNNING) && (uSD_Card_MasterStatus.dataStatus == SD_CARD_START))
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

			/*close present day file pointer*/
			f_close((FIL *)&data_File.fil);

			transferDataFile();

			WEC_STD_Library_sprintf((char *)newPathName, "%d.csv", config_File.presentFileNumber);
			f_open((FIL *)&data_File.fil, (const TCHAR*)newPathName, FA_OPEN_APPEND | FA_OPEN_ALWAYS | FA_WRITE);
//			config_File.SD_CardStatus = FR_DISK_ERR;
//			slaveActualFileNumber = 0;

			/*****Configuration update mode of the BMS is exited*****/
			exit_CONFIG_UPDATE_Mode();

			writeWithDirectCommand(ALARM_STATUS, 0xFFFF);
			userExitConfigUpdateModeRequest = 1;
			/***********************************************************/

		}
	}

	if(uSD_CardDataRetrieveTimeoutAccumulator >= 20000)
	{
		if(dataFile.fileOpenStatus == 1)
		{
			f_close((FIL *)&dataFile.fil);
			WEC_STD_Library_memset((void *)&dataFile, 0, sizeof(dataFile));
		}

		WEC_STD_Library_memset((void *)&uSD_Card_DataBlock, 0, sizeof(uSD_Card_DataBlock));
		WEC_STD_Library_memset((void *)&uSD_Card_SlaveStatus, 0, sizeof(uSD_Card_SlaveStatus));
		WEC_STD_Library_memset((void *)&uSD_Card_MasterStatus, 0, sizeof(uSD_Card_MasterStatus));

		totalAvailableDays = 0;
		slaveActualFileNumber = 0;

		uSD_CardDataRetrievRequestStatus = 0;
		uSD_CardDataRetrieveTimeoutAccumulator = 0;
	}
}


#endif /*MICRO_SD_CARD_FEATURE_STATUS*/
