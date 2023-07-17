/*
 * bms_isr.c
 *
 *  Created on: 26-Apr-2021
 *      Author: Admin
 */

#include "main.h"
#include "bms_config.h"

#include "board_defines.h"
#include "peripherals.h"
#include "state_update.h"

#include "bodydiode_protection_update.h"
#include "bms_serial_can_communication_update.h"
#include "user_command_process_update.h"
#include "sd_card_update.h"

#define UART_RX_BUFFER_SIZE			40

volatile uint8_t ADC_ScanComplete = 0;

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
	ADC_ScanComplete = 1;
}

/*******************************RTC related ISR callback starts here ************************************/
void HAL_RTC_AlarmAEventCallback(RTC_HandleTypeDef *hrtc)
{
	UNUSED(hrtc);
}

/*********************************RTC related ISR callback end here *************************************/

/************************* Serial communication related ISR callback start here *************************/
void HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	UNUSED(hi2c);
}

void HAL_I2C_MasterRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	UNUSED(hi2c);
}


static FDCAN_RxHeaderTypeDef RxHeader;

static uint8_t RxData[8];

static volatile int16_t chargerOutputVoltage;
static volatile int16_t chargerOutputCurrent;

extern volatile uint8_t chargerWakeUp;
extern volatile uint16_t charger_ACK_Status;
extern volatile int16_t maxChargerVoltage;
extern volatile int16_t maxChargerCurrent;
extern volatile Struct_Charger_Faults chargerFaults;

/*written by @HAL_FDCAN_RxFifo0Callback, and read by @charger_CAN_CommunicationSetup*/
volatile uint8_t chargeFrameTransmitStatus = 0;
static int16_t chargerFrameTransmitIntervalAccumulator = -1;

static uint8_t chargerFrameReceiveStatus = 0;
static int16_t chargerFrameReceiveIntervalAccumulator = -1;

volatile uint8_t firmwareUpdateRequestStatus = 0;

extern volatile uint8_t SOC_UserUpdateRequestStatus;
extern volatile int16_t SOC_UserUpdateRequestValue;

void HAL_FDCAN_ErrorCallback(FDCAN_HandleTypeDef *hfdcan)
{

}

void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs)
{
	HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &RxHeader, RxData);

	if(RxHeader.Identifier == 0x1806B0C0U)
	{
		chargerWakeUp 		= RxData[0];
		maxChargerVoltage 	= ((uint16_t)RxData[1] << 8) | RxData[2];
		maxChargerCurrent 	= ((uint16_t)RxData[3] << 8) | RxData[4];

		chargerFrameReceiveStatus = 1;
		chargerFrameReceiveIntervalAccumulator = -1;
	}
	else if(RxHeader.Identifier == 0x1806B2C2U)
	{
		charger_ACK_Status = ((uint16_t)RxData[1] << 8) | RxData[0];

		chargerFrameReceiveStatus = 1;
		chargerFrameReceiveIntervalAccumulator = -1;
	}
	else if(RxHeader.Identifier == 0x1806B4C4U)
	{
		charger_ACK_Status = 0;
		chargerFrameReceiveStatus = 1;
		chargerFrameReceiveIntervalAccumulator = -1;

		chargerOutputVoltage = ((uint16_t)RxData[0] << 8) | RxData[1];
		chargerOutputCurrent = ((uint16_t)RxData[2] << 8) | RxData[3];

		chargerFaults.hardwareFault 			= (RxData[7] >> 0) & 0x1;
		chargerFaults.temperatureFault 			= (RxData[7] >> 1) & 0x1;
		chargerFaults.inputVoltageFault 		= (RxData[7] >> 2) & 0x1;
		chargerFaults.inputVoltageStatus 		= (RxData[7] >> 3) & 0x1;
		chargerFaults.outputOverCurrent 		= (RxData[7] >> 4) & 0x1;
		chargerFaults.chargingStatus 			= (RxData[7] >> 5) & 0x1;
		chargerFaults.communicationStatus 		= (RxData[7] >> 6) & 0x1;
		chargerFaults.batteryConnectionStatus 	= (RxData[7] >> 7) & 0x1;

		chargerFaults.outputShortCircuit 		= (RxData[6] >> 0) & 0x1;
		chargerFaults.outputOverVoltage 		= (RxData[6] >> 1) & 0x1;
		chargerFaults.outputUnderCurrent 		= (RxData[6] >> 2) & 0x1;
	}
	else if(RxHeader.Identifier == 0x18000200U)
	{
		   firmwareUpdateRequestStatus = 1;
	}
	else if(RxHeader.Identifier == 0x18100000U)
	{
		   if((RxData[0] == 0x10) && (RxData[7] == 0x1A) && (RxData[1] <= 100))
		   {
				   SOC_UserUpdateRequestValue = RxData[1];
				   SOC_UserUpdateRequestStatus = 1;
		   }
	}
}

volatile uint8_t USART_Data_RX_Temp_Buffer;	/*written by @HAL_UART_RxCpltCallback, @start_BMS and read by @HAL_UART_RxCpltCallback*/

volatile uint8_t USART_Command_RX_Buffer[UART_RX_BUFFER_SIZE];	/*written by @HAL_UART_RxCpltCallback, @userCommandProcess and read by @HAL_UART_RxCpltCallback, @userCommandProcess*/

volatile uint16_t USART_RX_Counter = 0;			/*written by @HAL_UART_RxCpltCallback, @userCommandProcess and read by @HAL_UART_RxCpltCallback, @userCommandProcess*/

extern volatile Struct_ComandProcessing_Status commandProcessingStatus;
extern volatile Struct_ComandProcessing_Accumulator commandProcessingAccumulator;

volatile int8_t frameStartingIndex = -1;

extern UART_HandleTypeDef huart2;

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
	huart->Instance->ICR |= USART_ICR_TCBGTCF | USART_ICR_TXFECF | USART_ICR_IDLECF | USART_ICR_FECF | USART_ICR_NECF | USART_ICR_ORECF;

	huart->Instance->RDR;
}

#if 0
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
	UNUSED(huart);
}
#endif

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	/*@dataReceiveBlockStaus is used to stop receiving data till, the received data is processed, then the status is cleared.*/
	if(commandProcessingStatus.dataReceiveBlockStaus == 0)
	{
		USART_Command_RX_Buffer[USART_RX_Counter] = USART_Data_RX_Temp_Buffer;

		if( (USART_RX_Counter >= 1) && (USART_Command_RX_Buffer[USART_RX_Counter - 1] == USER_COMMAND_START_BYTE) && (USART_Command_RX_Buffer[USART_RX_Counter] == USER_COMMAND_BMS_ADDRESS))
		{
			frameStartingIndex = USART_RX_Counter - 1;
		}

		if( (frameStartingIndex != -1) && (((USART_RX_Counter + 1) - frameStartingIndex) == USER_COMMAND_LENGTH) &&
				(USART_Command_RX_Buffer[USART_RX_Counter] == USER_COMMAND_END_BYTE_0) )
		{
			commandProcessingStatus.dataReceiveBlockStaus = 1;
			frameStartingIndex = -1;
		}
		else if(USART_RX_Counter >= (UART_RX_BUFFER_SIZE - 1))
		{
			frameStartingIndex = -1;
		}

		if(USART_RX_Counter < (UART_RX_BUFFER_SIZE - 1))
		{
			USART_RX_Counter++;
		}
	}

	/*Error Clear section start*/
	huart->Instance->ICR |= USART_ICR_TCBGTCF | USART_ICR_TXFECF | USART_ICR_IDLECF | USART_ICR_FECF | USART_ICR_NECF | USART_ICR_ORECF;
	/*Error Clear section end*/

	USART_RECEIVE_IT(&huart2, (uint8_t *)&USART_Data_RX_Temp_Buffer, 1);
}
/*************************** Serial communication related ISR callback end here ***************************/

/*********************************** Timer related ISR callback start here ********************************/

#if (ADC_SCAN_ALERT_FEATUERE == FEATURE_ENABLE)
extern volatile int32_t BQ_AlertTimeoutAccumulator;
#endif

static int32_t PF_BuzzerToggleDelayTimeAccumulator = 0;

extern volatile uint8_t PF_BuzzerAlertFlag;

extern volatile Struct_BQ769xx_Faults BQ_Faults;

static uint8_t shutDownFlag = 0;   /*Written by @TC0_Handler_Callback , read by @TC0_Handler_Callback*/
static int32_t shutDownAccumulator = 0;

/*written by @HAL_GPIO_EXTI_Rising_Callback, @HAL_GPIO_EXTI_Falling_Callback  and read by @HAL_TIM_PeriodElapsedCallback, @HAL_GPIO_EXTI_Rising_Callback, @HAL_GPIO_EXTI_Falling_Callback, @checkAndUpdate_MOSFET_InitialStatus*/
volatile uint8_t ignition_1_Status = 0;   /*Ignition switch connected to on-board*/
/*written by @ HAL_TIM_PeriodElapsedCallback and read by @HAL_TIM_PeriodElapsedCallback, @checkAndUpdate_MOSFET_InitialStatus*/
volatile uint8_t ignition_2_Status = 0;   /*Ignition switch connected to OLED display*/

#if (OLED_DISPLAY_FEATURE_STATUS == FEATURE_ENABLE)
static uint8_t ignition_2_StatusLock  = 0;
#endif

extern volatile uint8_t IgnitionKeyStatus;
extern volatile uint8_t chargerDetectionFlag;

extern volatile uint8_t current_DSGFET_Status;
extern volatile uint8_t new_DSGFET_Status;
extern volatile uint8_t BQ_ReedBack_DSGFET_Status;

extern volatile uint8_t chargeAllowStatus;

extern volatile uint8_t dischargeRelatedFaultStatus;

extern volatile uint8_t BQ_ADC_ScanCompleteFlag;

extern volatile Struct_BQ769xx_Faults BQ_Faults;
extern volatile Struct_FET_Body_Diode_Protection_Status bodyDiodeProtectionStatus;

extern volatile uint32_t SOC_BoardOffsetTimeAccumulator;

extern volatile int8_t BMS_SOC_CalibrationFlag;

/*written by @sendRuntimeDataToSerialMonitor, @HAL_TIM_PeriodElapsedCallback and read by @sendRuntimeDataToSerialMonitor, @HAL_TIM_PeriodElapsedCallback*/
volatile uint8_t configSerialTransferStatus;
volatile uint16_t configSerialTransferTimeAccumulator;

extern volatile uint8_t BQ_FaultAlertTriggerStatus;

#if (ADC_SCAN_ALERT_FEATUERE == FEATURE_DISABLE)
volatile static int32_t BQ_FaultAlertRecoveryAccumulator = -1;

extern volatile int16_t loopTimeCompensationAccumulator;
#endif

extern volatile uint8_t IWDG_RelodeStaus;
static int32_t IWDG_RelodeTimeAccumulator = 0;
extern IWDG_HandleTypeDef hiwdg;

extern volatile uint8_t reset_BMS_Status;

extern TIM_HandleTypeDef htim3;

extern volatile int32_t buzzerTurn_OFF_TimePeriod;
extern volatile int32_t buzzerTurn_ON_TimePeriod;

#if(MICRO_SD_CARD_FEATURE_STATUS == FEATURE_ENABLE)
/*SD Card related variable section start*/
static volatile uint8_t FAT_FsCounter = 0;
/*Written by @HAL_TIM_PeriodElapsedCallback and read by @HAL_TIM_PeriodElapsedCallback, @SD_RxDataBlock, @SD_disk_initialize*/
volatile uint8_t Timer1, Timer2;
/*Written by @HAL_TIM_PeriodElapsedCallback, @SD_Card_Initialize and read by @SD_Card_Initialize*/
volatile uint32_t uSD_CardRetryAccumulator;
extern volatile Struct_Config_File config_File;
/*SD Card related variable section end*/
#endif /*MICRO_SD_CARD_FEATURE_STATUS*/

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM2)	/*2 mSec time interval continuous timer*/
	{
#if (ADC_SCAN_ALERT_FEATUERE == FEATURE_DISABLE)
		loopTimeCompensationAccumulator += 2;
#endif
		/******SD card section start******/
#if (MICRO_SD_CARD_FEATURE_STATUS == FEATURE_ENABLE)
		FAT_FsCounter += 2;
		if(FAT_FsCounter >= 10)
		{
			FAT_FsCounter = 0;

			if(Timer1 > 0)
			{
				Timer1 -= 2;
			}

			if(Timer2 > 0)
			{
				Timer2 -= 2;
			}
		}
#endif /*MICRO_SD_CARD_FEATURE_STATUS*/
		/******SD card section End******/
	}

	if(htim->Instance == TIM3)	/*80 mSec time interval single pulse timer*/
	{
		HAL_TIM_Base_Stop_IT(&htim3);
#if (ADC_SCAN_ALERT_FEATUERE == FEATURE_ENABLE)
	    if(commandProcessingStatus.BMS_ConfigModeStateStatus == 0)
	    {
			/*set the flag to indicate cell voltage scan complete*/
			BQ_ADC_ScanCompleteFlag = 1;

			pendingPendSVException();
	    }
#endif
	}

	if(htim->Instance == TIM4)	/*100 mSec time interval continuous timer*/
	{
#if (ADC_SCAN_ALERT_FEATUERE == FEATURE_ENABLE)
	    BQ_AlertTimeoutAccumulator += 100;	/*LPIT interrupt trigger in every 100 mSec*/
#else

#if(MICRO_SD_CARD_FEATURE_STATUS == FEATURE_ENABLE)
	    if(config_File.SD_CardStatus != FR_OK)
	    {
	    	uSD_CardRetryAccumulator += 100;
	    }
	    else
	    {
	    	uSD_CardRetryAccumulator = 0;
	    }
#endif /*MICRO_SD_CARD_FEATURE_STATUS*/
		/******Alert fault recovery section start******/
		if(BQ_FaultAlertTriggerStatus == 1)
		{
			BQ_FaultAlertRecoveryAccumulator += (BQ_FaultAlertRecoveryAccumulator == -1) ? 1 : 100;

			if(BQ_FaultAlertRecoveryAccumulator >= (int32_t)ALERT_BASED_FAULT_RECOVERY_DELAY)
			{
				BQ_FaultAlertTriggerStatus = 0;
				BQ_FaultAlertRecoveryAccumulator = -1;

				if( (dischargeRelatedFaultStatus != 1) && (IgnitionKeyStatus == 1) && (BQ_FaultAlertTriggerStatus == 0))
				{
					new_DSGFET_Status = ENABLE_FET;
				}
				else
				{
					new_DSGFET_Status = DISABLE_FET;
				}
				/*check ignition if key is turn ON, then switch ON the discharge MOSFET*/
				if((bodyDiodeProtectionStatus.discharge_FET_BodyDiodeProtectionStatus == 1) || (new_DSGFET_Status == ENABLE_FET) || (chargeAllowStatus == 1) )
				{
					new_DSGFET_Status = ENABLE_FET;
				}
				else
				{
					new_DSGFET_Status = DISABLE_FET;
				}

				if(new_DSGFET_Status != current_DSGFET_Status)
				{
					(new_DSGFET_Status == DISABLE_FET) ? DSG_OFF() : DSG_ON();
	            }

				current_DSGFET_Status = new_DSGFET_Status;
			}
		}
		/******Alert fault recovery section end******/
#endif

		/******CAN charger frame transmit allow section start******/
		if(charger_ACK_Status == 0)
		{
			chargerFrameTransmitIntervalAccumulator += (chargerFrameTransmitIntervalAccumulator == -1) ? 1 : 100;

			if(chargerFrameTransmitIntervalAccumulator >= 1000)
			{
				chargeFrameTransmitStatus = 1;
				chargerFrameTransmitIntervalAccumulator = -1;
			}
		}
		else
		{
			chargeFrameTransmitStatus = 0;
			chargerFrameTransmitIntervalAccumulator = -1;
		}
		/******CAN charger frame transmit allow section end******/

		/******CAN charger frame receive section start******/
		if(chargerFrameReceiveStatus == 1)
		{
			chargerFrameReceiveIntervalAccumulator += (chargerFrameReceiveIntervalAccumulator == -1) ? 1 : 100;

			if(chargerFrameReceiveIntervalAccumulator >= 5000)
			{
				charger_ACK_Status = 1;
				maxChargerVoltage = 0;
				maxChargerCurrent = 0;
				chargerOutputVoltage = 0;
				chargerOutputCurrent = 0;

				chargerFrameReceiveStatus = 0;
				chargerFrameReceiveIntervalAccumulator = -1;
			}
		}
		/******CAN charger frame receive section end******/

		/**************Config serial transfer section start**************/
		/*In every 10S interval, after 9.5 sec transfer config data*/
		if((configSerialTransferTimeAccumulator >= 29500) && (configSerialTransferStatus == 0) )
		{
			configSerialTransferStatus = 1;
		}
		else if((configSerialTransferTimeAccumulator < 30000) && (configSerialTransferStatus == 0) )
		{
			configSerialTransferTimeAccumulator += 100;
		}
		/**************Config serial transfer section end**************/

		/****************Buzzer update section start***************/
		if(PF_BuzzerAlertFlag == 1)
		{
			if(PF_BuzzerToggleDelayTimeAccumulator <= (int32_t)buzzerTurn_ON_TimePeriod)
			{
				BUZZER_Set();
			}
			else if(PF_BuzzerToggleDelayTimeAccumulator <= (int32_t)(buzzerTurn_OFF_TimePeriod + buzzerTurn_ON_TimePeriod))
			{
				BUZZER_Clear();
			}
			else
			{
				BUZZER_Clear();
				PF_BuzzerToggleDelayTimeAccumulator = 0;
			}

			PF_BuzzerToggleDelayTimeAccumulator += 100;
		}
		else
		{
			BUZZER_Clear();
			PF_BuzzerToggleDelayTimeAccumulator = 0;
		}
		/****************Buzzer update section end***************/

		/****************RST_SHUTDOWN update section start***************/
	    /*Check if RST_IN pin is asserted for @BQ_RST_SHTDWN_TIMEOUT time then send the RST_SHTDWN signal to BQ*/
	    if( (BQ_RST_IN_Get() == 0) && (shutDownAccumulator < (int32_t)BQ_SHTDWN_TIMEOUT))
	    {
	        shutDownAccumulator += 100;

	        if((shutDownAccumulator >= (int32_t)BQ_SHTDWN_TIMEOUT) && (shutDownFlag == 0))
	        {
	            BQ_RST_SHTDWN_Set();  /*After 1sec of this step controller loses it's power as BQ goes to SHUTDWN mode*/
	            shutDownFlag = 1;
	        }
	    }
	    else if( (BQ_RST_IN_Get() == 1) && (shutDownAccumulator > (int32_t)0))
	    {
	        shutDownFlag = 0;
	        shutDownAccumulator = 0;
	    }
	    /****************RST_SHUTDOWN update section end***************/

	    /****************Ignition update section start***************/
#if (OLED_DISPLAY_FEATURE_STATUS == FEATURE_ENABLE)
	    if(((!IGNITION_2_Get()) == 1) && (ignition_2_StatusLock == 0))
	    {
	        ignition_2_StatusLock = 1;
	        ignition_2_Status ^= 1;

	        /*check and update final Ignition status*/
	        ((ignition_1_Status == 1) && (ignition_2_Status == 1)) ? (IgnitionKeyStatus = 1) : (IgnitionKeyStatus = 0);

	        if(commandProcessingStatus.BMS_ConfigModeStateStatus == 0)
	        {
	        	if( (dischargeRelatedFaultStatus != 1) & (IgnitionKeyStatus == 1) & (BQ_FaultAlertTriggerStatus == 0))
				{
					new_DSGFET_Status = ENABLE_FET;
				}
				else
				{
					new_DSGFET_Status = DISABLE_FET;
				}
				/*check ignition key is turn ON, then switch ON the discharge MOSFET*/
	        	if((bodyDiodeProtectionStatus.discharge_FET_BodyDiodeProtectionStatus == 1) || (new_DSGFET_Status == ENABLE_FET) || (chargeAllowStatus == 1) )
				{
					new_DSGFET_Status = ENABLE_FET;
				}
				else
				{
					new_DSGFET_Status = DISABLE_FET;
				}

				if(new_DSGFET_Status != current_DSGFET_Status)
				{
					(new_DSGFET_Status == DISABLE_FET) ? (DSG_OFF() ) : DSG_ON();
				}

				current_DSGFET_Status = new_DSGFET_Status;
	        }
	    }
	    else if(((!IGNITION_2_Get()) == 0) && (ignition_2_StatusLock == 1))
	    {
	        ignition_2_StatusLock = 0;
	    }
#else
	    ignition_2_Status = 1;
#endif
	    /****************Ignition update section end****************/

		/*****IWDG timer reload section start here*****/
		if(IWDG_RelodeStaus == 1)
		{
			/*Reloads IWDG counter*/
			hiwdg.Instance->KR = IWDG_KEY_RELOAD;

			IWDG_RelodeTimeAccumulator = 0;
			IWDG_RelodeStaus = 0;
		}
		else if( (IWDG_RelodeStaus == 0) && (IWDG_RelodeTimeAccumulator <= 60000))
		{
			/*Reloads IWDG counter*/
			hiwdg.Instance->KR = IWDG_KEY_RELOAD;

			IWDG_RelodeTimeAccumulator += 100;
		}
		else
		{
			/*After 10 Sec if BMS could not established communication then the Watch-dog fault is triggered and restart the BMS*/
		}
		/*****IWDG timer reload section end here*****/


	    /****************RTC time update section start***************/
	    HAL_RTC_GetTime(&hrtc, (RTC_TimeTypeDef *)&RTC_Time, RTC_FORMAT_BIN);
	    HAL_RTC_GetDate(&hrtc, (RTC_DateTypeDef *)&RTC_Date, RTC_FORMAT_BIN);

	    if(RTC_PreviousSec != RTC_Time.Seconds)
	    {
	        RTC_TimeAccumulator++;

	        RTC_PreviousSec = RTC_Time.Seconds;

		    if((BMS_SOC_CalibrationFlag != SOC_INITIALIZED) && (BMS_SOC_CalibrationFlag != SOC_NOT_INITIALIZED))
		    {
		    	SOC_BoardOffsetTimeAccumulator++;
		    }
	    }
	    /****************RTC time update section end***************/

	    /*******section for user command processing start*******/
	    if( (commandProcessingStatus.BMS_ConfigModeStateStatus == 1) && (commandProcessingAccumulator.configUpdateModeTimeoutAccumulator < USER_COMMAND_CONFIG_UPDATE_MODE_TIMEOUT) )
	    {
	    	commandProcessingAccumulator.configUpdateModeTimeoutAccumulator += (commandProcessingAccumulator.configUpdateModeTimeoutAccumulator == -1) ? 1 : 100;
	    }

	    if((commandProcessingStatus.BMS_ConfigModeStateStatus == 1) && (reset_BMS_Status == 0))
	    {
	    	IWDG_RelodeStaus = 1; /*Set the @IWDG_RelodeStaus if BMS is in config update mode, @PendSV_Handler will not be triggerd, so @IWDG_RelodeStaus can not be updated from @PendSV_Handler*/
	    }
	    /*******section for user command processing end*******/
	}
}
/*********************************** Timer related ISR callback end here ********************************/

/****************************** GPIO PORT related ISR callback start here *******************************/

void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin)
{
	/*check for Ignition pin interrupt*/
	if(GPIO_Pin == IGNITION_1_Pin)
	{
		ignition_1_Status = 1;

	    /*check and update final Ignition status*/
		IgnitionKeyStatus = ((ignition_1_Status == 1) && (ignition_2_Status == 1)) ? 1 : 0;

	    if(commandProcessingStatus.BMS_ConfigModeStateStatus == 0)
	    {
	    	if( (dischargeRelatedFaultStatus != 1) && (IgnitionKeyStatus == 1) && (BQ_FaultAlertTriggerStatus == 0))
			{
				new_DSGFET_Status = ENABLE_FET;
			}
			else
			{
				new_DSGFET_Status = DISABLE_FET;
			}
			/*check ignition key is turn ON, then switch ON the discharge MOSFET*/
	    	if((bodyDiodeProtectionStatus.discharge_FET_BodyDiodeProtectionStatus == 1) || (new_DSGFET_Status == ENABLE_FET) || (chargeAllowStatus == 1))
			{
				new_DSGFET_Status = ENABLE_FET;
			}
			else
			{
				new_DSGFET_Status = DISABLE_FET;
			}

			if(new_DSGFET_Status != current_DSGFET_Status)
			{
				(new_DSGFET_Status == DISABLE_FET) ? (DSG_OFF() ) : DSG_ON();
			}

			current_DSGFET_Status = new_DSGFET_Status;
	    }
	}
}

extern volatile uint8_t allowPendSV_TriggerStatus;

#if (ADC_SCAN_ALERT_FEATUERE == FEATURE_DISABLE)
extern volatile uint8_t clearAlarmStatus;
#endif

void HAL_GPIO_EXTI_Falling_Callback(uint16_t GPIO_Pin)
{
	/*check for Alert Pin interrupt*/
	if(GPIO_Pin == ALERT_Pin)
	{
		if(allowPendSV_TriggerStatus == 1)
		{
#if (ADC_SCAN_ALERT_FEATUERE == FEATURE_ENABLE)
			HAL_TIM_Base_Start_IT(&htim3);
#else
			BQ_FaultAlertTriggerStatus = 1;
			clearAlarmStatus = 1;
			DSG_OFF();
			current_DSGFET_Status = DISABLE_FET;
#endif
		}
	}

	/*check for Ignition pin interrupt*/
	if(GPIO_Pin == IGNITION_1_Pin)
	{
		ignition_1_Status = 0;

	    /*check and update final Ignition status*/
		IgnitionKeyStatus = ((ignition_1_Status == 1) && (ignition_2_Status == 1)) ? 1 : 0;

	    if(commandProcessingStatus.BMS_ConfigModeStateStatus == 0)
	    {
	    	if( (dischargeRelatedFaultStatus != 1) && (IgnitionKeyStatus == 1) && (BQ_FaultAlertTriggerStatus == 0))
			{
				new_DSGFET_Status = ENABLE_FET;
			}
			else
			{
				new_DSGFET_Status = DISABLE_FET;
			}
			/*check ignition key is turn ON, then switch ON the discharge MOSFET*/
	    	if((bodyDiodeProtectionStatus.discharge_FET_BodyDiodeProtectionStatus == 1) || (new_DSGFET_Status == ENABLE_FET) || (chargeAllowStatus == 1))
			{
				new_DSGFET_Status = ENABLE_FET;
			}
			else
			{
				new_DSGFET_Status = DISABLE_FET;
			}

			if(new_DSGFET_Status != current_DSGFET_Status)
			{
				(new_DSGFET_Status == DISABLE_FET) ? (DSG_OFF()) : (DSG_ON());
			}

			current_DSGFET_Status = new_DSGFET_Status;
	    }
	}
}
/****************************** GPIO PORT related ISR callback end here *******************************/

