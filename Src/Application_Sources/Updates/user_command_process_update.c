/*
 * user_command_process_update.c
 *
 *  Created on: Feb 1, 2022
 *      Author: Admin
 */

#include "bms_config.h"
#include "board_defines.h"

#include "bq769xx.h"
#include "fault_and_recovery.h"

#include "user_command_process_update.h"
#include "eeprom_update.h"
#include "bq769xx_temperature_sensor_update.h"
#include "bq769xx_data_memory_config_update.h"
#include "cellbalancing_update.h"
#include "state_update.h"
#include "charge_termination_update.h"
#include "sd_card_update.h"

extern UART_HandleTypeDef huart2;

Struct_User_Command RX_Command;

Struct_ComandProcessing_Config commandProcessingConfig = {
    .configUpdateModeTimeoutDelay = USER_COMMAND_CONFIG_UPDATE_MODE_TIMEOUT
};

/*read by @start_BMS, @userCommandProcess, @HAL_UART_RxCpltCallback, @HAL_TIM_PeriodElapsedCallback, @HAL_GPIO_EXTI_Rising_Callback, @HAL_GPIO_EXTI_Falling_Callback
 *  written by @userCommandProcess, @HAL_UART_RxCpltCallback*/
volatile Struct_ComandProcessing_Status commandProcessingStatus = {
    .BMS_ConfigModeStateStatus          = 0,
    .commandReciveVerificationStatus    = 0,
    .dataReceiveBlockStaus              = 0
};

/*read @HAL_TIM_PeriodElapsedCallback, @userCommandProcess and written by @HAL_TIM_PeriodElapsedCallback, @userCommandProcess*/
volatile Struct_ComandProcessing_Accumulator commandProcessingAccumulator = {
    .configUpdateModeTimeoutAccumulator = -1
};
/*written by @readUserConfigAndUpdateTo_BMS_Configuration, read by @userCommandProcess, @BLE_FrameTransfer, @send_BMS_DataToClientThrough_CAN, @sendRuntimeDataToSerialMonitor*/
volatile uint32_t user_BMS_SerialNumber = 0;
/*written by @readUserConfigAndUpdateTo_BMS_Configuration, read by @userCommandProcess, @BLE_FrameTransfer, @send_BMS_DataToClientThrough_CAN, @sendRuntimeDataToSerialMonitor*/
volatile uint16_t BMS_ConfigUpdateAccumulator = 0;

static Struct_EEPROM_User_Config_Data tempUserConfig;
extern volatile Struct_EEPROM_User_Config_Data userConfig;
extern volatile Struct_EEPROM_Runtime_Parameter_Data EEPROM_RuntimeParameter;

extern volatile uint8_t USART_Command_RX_Buffer[40];
extern volatile uint16_t USART_RX_Counter;

static volatile uint8_t USART_Command_TX_Buffer[17];

/*Read by @PendSV_Handler and written by @userCommandProcess, @PendSV_Handler*/
volatile uint8_t userExitConfigUpdateModeRequest = 0;

extern volatile uint8_t current_CHGFET_Status;
extern volatile uint8_t current_DSGFET_Status;

extern volatile uint8_t BQ_ReedBack_CHGFET_Status, BQ_ReedBack_DSGFET_Status;

extern volatile uint8_t pensvHandlerRunningStatus;

extern volatile Struct_Config_File config_File;

static uint8_t configUpdateSubFunctionCodeStatus[USER_COMMAND_CONFIG_UPDATE_SUB_FUNCTION_NUMBER + 1] = {0};
static uint8_t configUpdateSubFunctionCodeCounter = 0;

/*Written by @userCommandProcess and read by @HAL_TIM_PeriodElapsedCallback.
 * If this flag is set after  user config apply command is received, then BMS will reset*/
volatile uint8_t reset_BMS_Status = 0;

static uint8_t tempBuffer[1];

extern UART_HandleTypeDef huart2;

int16_t userCommandProcess(void)
{
    uint8_t temp_CHGFET_Status = 0;

    /*clear the buffer if garbage data is received*/
    if( (USART_RX_Counter >= (sizeof(USART_Command_RX_Buffer) - 1) ) && (commandProcessingStatus.dataReceiveBlockStaus == 0) )
    {
    	WEC_STD_Library_memset((uint8_t *)USART_Command_RX_Buffer, 0, sizeof(USART_Command_RX_Buffer));
        USART_RX_Counter = 0;

        /*Error Clear section start*/
        huart2.Instance->ICR |= USART_ICR_TCBGTCF | USART_ICR_TXFECF | USART_ICR_IDLECF | USART_ICR_FECF | USART_ICR_NECF | USART_ICR_ORECF;
        huart2.Instance->RDR;
        /*Error Clear section end*/

    }

    /*check the complete received data and filter the command*/
    if(commandProcessingStatus.dataReceiveBlockStaus == 1)
    {
        if((USART_Command_RX_Buffer[USART_RX_Counter - 3] == USER_COMMAND_END_BYTE_2) && (USART_Command_RX_Buffer[USART_RX_Counter - 2] == USER_COMMAND_END_BYTE_1) &&
            (USART_Command_RX_Buffer[USART_RX_Counter - 1] == USER_COMMAND_END_BYTE_0))
        {
            RX_Command.startByte            = USART_Command_RX_Buffer[USART_RX_Counter - 17];
            RX_Command.destinationAddress   = USART_Command_RX_Buffer[USART_RX_Counter - 16];
            RX_Command.originalAddress      = USART_Command_RX_Buffer[USART_RX_Counter - 15];
            RX_Command.functionCode         = USART_Command_RX_Buffer[USART_RX_Counter - 14];
            RX_Command.subFunctionCode      = USART_Command_RX_Buffer[USART_RX_Counter - 13];

            WEC_STD_Library_memcpy(RX_Command.data, (uint8_t *)&USART_Command_RX_Buffer[USART_RX_Counter - 12], 8);

            RX_Command.checkSum             = USART_Command_RX_Buffer[USART_RX_Counter - 4];

            WEC_STD_Library_memcpy(RX_Command.endByte, (uint8_t *)&USART_Command_RX_Buffer[USART_RX_Counter - 3], 3);

            /*check for data integrity*/
            if(RX_Command.checkSum == checkSum(RX_Command.data, 8))
            {
                commandProcessingStatus.commandReciveVerificationStatus = 1;
            }
            else
            {
               commandProcessingStatus.commandReciveVerificationStatus = 0;
            }
        }

        if(commandProcessingStatus.commandReciveVerificationStatus == 1)
        {
            /* 1:0 configuration update Mode request*/
            if((RX_Command.functionCode == 1) && ((RX_Command.subFunctionCode == 0)))
            {
            	if(commandProcessingStatus.BMS_ConfigModeStateStatus == 0)
            	{
					/* wait till pendsv completion*/
					while(pensvHandlerRunningStatus == 1)
					{
						;
					}

					/*set to configuration update mode*/
					commandProcessingStatus.BMS_ConfigModeStateStatus = 1;

					DSG_OFF();

					temp_CHGFET_Status = (1 << CHGFET_BIT_POS);
					writeDataFromSubCommand(FET_CONTROL, &temp_CHGFET_Status, 1);

					current_CHGFET_Status = DISABLE_FET;
					current_DSGFET_Status = DISABLE_FET;

					enter_CONFIG_UPDATE_Mode();

					/*Read back both FET status from AFE*/
					readWithDirectCommand(FET_STATUS, tempBuffer, 1);
					BQ_ReedBack_CHGFET_Status = ( (tempBuffer[0] >> 0) & 0x1 );
					BQ_ReedBack_DSGFET_Status = ( (tempBuffer[0] >> 2) & 0x1 );
            	}

                commandProcessingStatus.commandProcessingError = 0;
            }

            /*configuration update value*/
            else if( (RX_Command.functionCode == 2) && (commandProcessingStatus.BMS_ConfigModeStateStatus == 1) )
            {
                switch(RX_Command.subFunctionCode)
                {
                    case 1 :
                        tempUserConfig.numberOfCell         	= RX_Command.data[0];
                        tempUserConfig.bms_Ah_Capacity      	= (((uint16_t)RX_Command.data[1] << 8) | (uint16_t)RX_Command.data[2]);
                        tempUserConfig.COV_Threshold        	= (((uint16_t)RX_Command.data[3] << 8) | (uint16_t)RX_Command.data[4]);
                        tempUserConfig.COV_TriggerDelay     	= RX_Command.data[5];
                        tempUserConfig.COV_RecoveryThreshold	= (((uint16_t)RX_Command.data[6] << 8) | (uint16_t)RX_Command.data[7]);

                        /*Error handling*/
                        if( (tempUserConfig.numberOfCell > 16) || (tempUserConfig.numberOfCell < 3) || (tempUserConfig.bms_Ah_Capacity > 65000) || (tempUserConfig.bms_Ah_Capacity < 100) ||
                            (tempUserConfig.COV_Threshold > 4300) || (tempUserConfig.COV_Threshold < 3400) || (tempUserConfig.COV_TriggerDelay > 10) || (tempUserConfig.COV_TriggerDelay < 1) ||
                            (tempUserConfig.COV_RecoveryThreshold > 4300) || (tempUserConfig.COV_RecoveryThreshold < 3400) )
                        {
                           commandProcessingStatus.commandProcessingError = 1;
                           configUpdateSubFunctionCodeStatus[1] = 0;
                        }
                        else
                        {
                            commandProcessingStatus.commandProcessingError = 0;
                            configUpdateSubFunctionCodeStatus[1] = 1;
                        }
                        break;

                    case 2 :
                    	tempUserConfig.COV_RecoveryDelay     = (((uint16_t)RX_Command.data[0] << 8) | (uint16_t)RX_Command.data[1]);
                        tempUserConfig.CUV_Threshold         = (((uint16_t)RX_Command.data[2] << 8) | (uint16_t)RX_Command.data[3]);
                        tempUserConfig.CUV_TriggerDelay      = *((uint8_t *)&RX_Command.data[4]);
                        tempUserConfig.CUV_RecoveryThreshold = (((uint16_t)RX_Command.data[5] << 8) | (uint16_t)RX_Command.data[6]);

                        /*Error handling*/
                        if( (tempUserConfig.COV_RecoveryDelay > 1800) || (tempUserConfig.COV_RecoveryDelay < 120) || (tempUserConfig.CUV_Threshold > 3300) || (tempUserConfig.CUV_Threshold < 2000) ||
                        	(tempUserConfig.CUV_TriggerDelay > 10) || (tempUserConfig.CUV_TriggerDelay < 1) || (tempUserConfig.CUV_RecoveryThreshold > 3500) || (tempUserConfig.CUV_RecoveryThreshold < 2000) )
                        {
                           commandProcessingStatus.commandProcessingError = 1;
                           configUpdateSubFunctionCodeStatus[2] = 0;
                        }
                        else
                        {
                            commandProcessingStatus.commandProcessingError = 0;
                            configUpdateSubFunctionCodeStatus[2] = 1;
                        }
                        break;

                    case 3 :
                    	tempUserConfig.cellDeepDischargeThreshold 			= (((uint16_t)RX_Command.data[0] << 8) | (uint16_t)RX_Command.data[1]);
                    	tempUserConfig.chargerCurrentLimitMaxCellThreshold  = (((uint16_t)RX_Command.data[2] << 8) | (uint16_t)RX_Command.data[3]);
                    	tempUserConfig.chargeOverCurrentTriggerDelayLevel_1 = RX_Command.data[4];
                    	tempUserConfig.chargeTerminationMinCellThreshold 	= (((uint16_t)RX_Command.data[5] << 8) | (uint16_t)RX_Command.data[6]);

                        /*Error handling*/
                        if( (tempUserConfig.cellDeepDischargeThreshold > 3300) || (tempUserConfig.cellDeepDischargeThreshold < 2000) ||
                        		(tempUserConfig.chargeTerminationMinCellThreshold > 4250) || (tempUserConfig.chargeTerminationMinCellThreshold < 3350)/* ||
								(tempUserConfig.chargerCurrentLimitMaxCellThreshold > 4250) || (tempUserConfig.chargerCurrentLimitMaxCellThreshold < 3200) ||
								(tempUserConfig.chargeOverCurrentTriggerDelayLevel_1 > 150) || (tempUserConfig.chargeOverCurrentTriggerDelayLevel_1 < 1)*/)
                        {
                           commandProcessingStatus.commandProcessingError = 1;
                           configUpdateSubFunctionCodeStatus[3] = 0;
                        }
                        else
                        {
                            commandProcessingStatus.commandProcessingError = 0;
                            configUpdateSubFunctionCodeStatus[3] = 1;
                        }
                        break;

                    case 4 :
                    	tempUserConfig.chargeTerminationCurrent	= (((uint16_t)RX_Command.data[0] << 8) | (uint16_t)RX_Command.data[1]);
                        tempUserConfig.OTC_Threshold         	= RX_Command.data[2];
                        tempUserConfig.OTC_RecoveryThreshold 	= RX_Command.data[3];
                        tempUserConfig.OTC_TriggerDelay      	= RX_Command.data[4];
                        tempUserConfig.OTD_Threshold         	= RX_Command.data[5];
                        tempUserConfig.OTD_RecoveryThreshold 	= RX_Command.data[6];
                        tempUserConfig.OTD_TriggerDelay      	= RX_Command.data[7];

                        /*Error handling*/
                        if( (tempUserConfig.chargeTerminationCurrent > 65000) || (tempUserConfig.chargeTerminationCurrent < 600) || (tempUserConfig.OTC_Threshold > 120) || (tempUserConfig.OTC_Threshold < 30) || (tempUserConfig.OTC_RecoveryThreshold > 120) || (tempUserConfig.OTC_RecoveryThreshold < 30) ||
                            (tempUserConfig.OTC_TriggerDelay > 240) || (tempUserConfig.OTC_TriggerDelay < 1) || (tempUserConfig.OTD_Threshold > 120) || (tempUserConfig.OTD_Threshold < 30) || (tempUserConfig.OTD_RecoveryThreshold > 120) || (tempUserConfig.OTD_RecoveryThreshold < 30) ||
                            (tempUserConfig.OTD_TriggerDelay > 240) || (tempUserConfig.OTD_TriggerDelay < 1))
                        {
                           commandProcessingStatus.commandProcessingError = 1;
                           configUpdateSubFunctionCodeStatus[4] = 0;
                        }
                        else
                        {
                            commandProcessingStatus.commandProcessingError = 0;
                            configUpdateSubFunctionCodeStatus[4] = 1;
                        }
                        break;

                    case 5 :
                        tempUserConfig.OTM_Threshold         = RX_Command.data[0];
                        tempUserConfig.OTM_RecoveryThreshold = RX_Command.data[1];
                        tempUserConfig.OTM_TriggerDelay      = RX_Command.data[2];
                        tempUserConfig.UTC_Threshold         = RX_Command.data[3];
                        tempUserConfig.UTC_RecoveryThreshold = RX_Command.data[4];
                        tempUserConfig.UTC_TriggerDelay      = RX_Command.data[5];
                        tempUserConfig.CAN_BasedChargerSetVoltage  = (((uint16_t)RX_Command.data[6] << 8) | (uint16_t)RX_Command.data[7]);

                        /*Error handling*/
                        if( (tempUserConfig.OTM_Threshold > 92) || (tempUserConfig.OTM_Threshold < 50) || (tempUserConfig.OTM_RecoveryThreshold > 60) || (tempUserConfig.OTM_RecoveryThreshold < 30) ||
                            (tempUserConfig.OTM_TriggerDelay > 12) || (tempUserConfig.OTM_TriggerDelay < 1) || (tempUserConfig.UTC_Threshold > 25) || (tempUserConfig.UTC_Threshold < -20) ||
                            (tempUserConfig.UTC_RecoveryThreshold > 30) || (tempUserConfig.UTC_RecoveryThreshold < -20) || (tempUserConfig.UTC_TriggerDelay > 240) || (tempUserConfig.UTC_TriggerDelay < 1) /*||
							(tempUserConfig.CAN_BasedChargerSetVoltage > 730) || (tempUserConfig.CAN_BasedChargerSetVoltage < 135)*/)
                        {
                           commandProcessingStatus.commandProcessingError = 1;
                           configUpdateSubFunctionCodeStatus[5] = 0;
                        }
                        else
                        {
                            commandProcessingStatus.commandProcessingError = 0;
                            configUpdateSubFunctionCodeStatus[5] = 1;
                        }
                        break;

                    case 6:
                    	tempUserConfig.UTD_Threshold			= RX_Command.data[0];
						tempUserConfig.UTD_RecoveryThreshold	= RX_Command.data[1];
						tempUserConfig.UTD_TriggerDelay			= RX_Command.data[2];
						tempUserConfig.faultRecoveryDelay		= RX_Command.data[3];
						tempUserConfig.SOV_Threshold			= (((uint16_t)RX_Command.data[4] << 8) | (uint16_t)RX_Command.data[5]);
						tempUserConfig.SUV_Threshold			= (((uint16_t)RX_Command.data[6] << 8) | (uint16_t)RX_Command.data[7]);

                        /*Error handling*/
                        if( (tempUserConfig.UTD_Threshold > 25) || (tempUserConfig.UTD_Threshold < -20) || (tempUserConfig.UTD_RecoveryThreshold > 30) || (tempUserConfig.UTD_RecoveryThreshold < -20) ||
                            (tempUserConfig.UTD_TriggerDelay > 240) || (tempUserConfig.UTD_TriggerDelay < 1) || (tempUserConfig.faultRecoveryDelay > 255) || (tempUserConfig.faultRecoveryDelay < 10) ||
                            (tempUserConfig.SOV_Threshold > 4600) || (tempUserConfig.SOV_Threshold < 3700) || (tempUserConfig.SUV_Threshold > 2600) || (tempUserConfig.SUV_Threshold < 1500) )
                        {
                           commandProcessingStatus.commandProcessingError = 1;
                           configUpdateSubFunctionCodeStatus[6] = 0;
                        }
                        else
                        {
                            commandProcessingStatus.commandProcessingError = 0;
                            configUpdateSubFunctionCodeStatus[6] = 1;
                        }
                        break;

                    case 7:
                        tempUserConfig.charge_CB_maxVoltThreshold   = (((uint16_t)RX_Command.data[0] << 8) | (uint16_t)RX_Command.data[1]);
                        tempUserConfig.charge_CB_minVoltThreshold   = (((uint16_t)RX_Command.data[2] << 8) | (uint16_t)RX_Command.data[3]);
                        tempUserConfig.charge_CB_startDelta         = RX_Command.data[4];
                        tempUserConfig.charge_CB_stopDelta          = RX_Command.data[5];
                        tempUserConfig.charge_CB_balancingON_Time   = RX_Command.data[6];
                        tempUserConfig.charge_CB_balancingOFF_Time  = RX_Command.data[7];

                        /*Error handling*/
                        if( (tempUserConfig.charge_CB_maxVoltThreshold > 4200) || (tempUserConfig.charge_CB_maxVoltThreshold < 3200) || (tempUserConfig.charge_CB_minVoltThreshold > 4200) || (tempUserConfig.charge_CB_minVoltThreshold < 3200) ||
                            (tempUserConfig.charge_CB_startDelta > 100) || (tempUserConfig.charge_CB_startDelta < 5) || (tempUserConfig.charge_CB_stopDelta > 100) || (tempUserConfig.charge_CB_stopDelta < 5) ||
                            (tempUserConfig.charge_CB_balancingON_Time > 120) || (tempUserConfig.charge_CB_balancingON_Time < 5) || (tempUserConfig.charge_CB_balancingOFF_Time > 10) || (tempUserConfig.charge_CB_balancingOFF_Time < 1) )
                        {
                           commandProcessingStatus.commandProcessingError = 1;
                           configUpdateSubFunctionCodeStatus[7] = 0;
                        }
                        else
                        {
                           commandProcessingStatus.commandProcessingError = 0;
                           configUpdateSubFunctionCodeStatus[7] = 1;
                        }
                        break;

                    case 8:
                        tempUserConfig.relax_CB_maxVoltThreshold   = (((uint16_t)RX_Command.data[0] << 8) | (uint16_t)RX_Command.data[1]);
                        tempUserConfig.relax_CB_minVoltThreshold   = (((uint16_t)RX_Command.data[2] << 8) | (uint16_t)RX_Command.data[3]);
                        tempUserConfig.relax_CB_startDelta         = RX_Command.data[4];
                        tempUserConfig.relax_CB_stopDelta          = RX_Command.data[5];
                        tempUserConfig.relax_CB_balancingON_Time   = RX_Command.data[6];
                        tempUserConfig.relax_CB_balancingOFF_Time  = RX_Command.data[7];

                        /*Error handling*/
                        if( (tempUserConfig.relax_CB_maxVoltThreshold > 4200) || (tempUserConfig.relax_CB_maxVoltThreshold < 3200) || (tempUserConfig.relax_CB_minVoltThreshold > 4200) || (tempUserConfig.relax_CB_minVoltThreshold < 3200) ||
                            (tempUserConfig.relax_CB_startDelta > 100) || (tempUserConfig.relax_CB_startDelta < 5) || (tempUserConfig.relax_CB_stopDelta > 100) || (tempUserConfig.relax_CB_stopDelta < 5) ||
                            (tempUserConfig.relax_CB_balancingON_Time > 120) || (tempUserConfig.relax_CB_balancingON_Time < 5) || (tempUserConfig.relax_CB_balancingOFF_Time > 10) || (tempUserConfig.relax_CB_balancingOFF_Time < 1) )
                        {
                           commandProcessingStatus.commandProcessingError = 1;
                           configUpdateSubFunctionCodeStatus[8] = 0;
                        }
                        else
                        {
                            commandProcessingStatus.commandProcessingError = 0;
                            configUpdateSubFunctionCodeStatus[8] = 1;
                        }
                        break;

                    case 9:
                        tempUserConfig.chargeToIdleTimeout                  = (((uint16_t)RX_Command.data[0] << 8) | (uint16_t)RX_Command.data[1]);
                        tempUserConfig.idleafterChargeToIdleTimeout         = (((uint16_t)RX_Command.data[2] << 8) | (uint16_t)RX_Command.data[3]);
                        tempUserConfig.idleAfterChargeToidleVoltageSwitch   = (((uint16_t)RX_Command.data[4] << 8) | (uint16_t)RX_Command.data[5]);
                        tempUserConfig.idleAfterChargebalancingTimeout      = (((uint16_t)RX_Command.data[6] << 8) | (uint16_t)RX_Command.data[7]);

                        /*Error handling*/
                        if( (tempUserConfig.chargeToIdleTimeout > 65000) || (tempUserConfig.chargeToIdleTimeout < 5) || (tempUserConfig.idleafterChargeToIdleTimeout > 65000) || (tempUserConfig.idleafterChargeToIdleTimeout < 5) ||
                            (tempUserConfig.idleAfterChargeToidleVoltageSwitch > 4100) || (tempUserConfig.idleAfterChargeToidleVoltageSwitch < 3000) || (tempUserConfig.idleAfterChargebalancingTimeout > 65000) || (tempUserConfig.idleAfterChargebalancingTimeout < 5) )
                        {
                           commandProcessingStatus.commandProcessingError = 1;
                           configUpdateSubFunctionCodeStatus[9] = 0;
                        }
                        else
                        {
                            commandProcessingStatus.commandProcessingError = 0;
                            configUpdateSubFunctionCodeStatus[9] = 1;
                        }
                        break;

                    case 10:
                        tempUserConfig.currentgain          = ( ((uint32_t)RX_Command.data[0] << 24) | ((uint32_t)RX_Command.data[1] << 16) | ((uint32_t)RX_Command.data[2] << 8) | (uint32_t)RX_Command.data[3] );
                        tempUserConfig.cellVoltageOffset    = RX_Command.data[4];
                        tempUserConfig.cycleCountOffset		= (((uint16_t)RX_Command.data[5] << 8) | (uint16_t)RX_Command.data[6]);

                        /*Error handling*/
                        if( (tempUserConfig.currentgain > 47000000) || (tempUserConfig.currentgain < 1000000) || (tempUserConfig.cellVoltageOffset > 120) || (tempUserConfig.cellVoltageOffset < -120) ||
                        	(tempUserConfig.cycleCountOffset > 10000) || (tempUserConfig.cycleCountOffset < 0))
                        {
                           commandProcessingStatus.commandProcessingError = 1;
                           configUpdateSubFunctionCodeStatus[10] = 0;
                        }
                        else
                        {
                            commandProcessingStatus.commandProcessingError = 0;
                            configUpdateSubFunctionCodeStatus[10] = 1;
                        }
                        break;

                    case 11:
                        tempUserConfig.POV_Threshold            = (((uint16_t)RX_Command.data[0] << 8) | (uint16_t)RX_Command.data[1]);
                        tempUserConfig.POV_RecoveryThreshold    = (((uint16_t)RX_Command.data[2] << 8) | (uint16_t)RX_Command.data[3]);
                        tempUserConfig.PUV_Threshold   			= (((uint16_t)RX_Command.data[4] << 8) | (uint16_t)RX_Command.data[5]);
                        tempUserConfig.PUV_RecoveryThreshold    = (((uint16_t)RX_Command.data[6] << 8) | (uint16_t)RX_Command.data[7]);

                        /*Error handling*/
                        if( (tempUserConfig.POV_Threshold > 7000) || (tempUserConfig.POV_Threshold < 1000) || (tempUserConfig.POV_RecoveryThreshold > 7000) || (tempUserConfig.POV_RecoveryThreshold < 1000) ||
                            (tempUserConfig.PUV_Threshold > 7000) || (tempUserConfig.PUV_Threshold < 1000) || (tempUserConfig.PUV_RecoveryThreshold > 7000) || (tempUserConfig.PUV_RecoveryThreshold < 1000) )
                        {
                           commandProcessingStatus.commandProcessingError = 1;
                           configUpdateSubFunctionCodeStatus[11] = 0;
                        }
                        else
                        {
                            commandProcessingStatus.commandProcessingError = 0;
                            configUpdateSubFunctionCodeStatus[11] = 1;
                        }
                        break;
                    case 12:
                        tempUserConfig.BMS_SerialNumber = ( ((uint32_t)RX_Command.data[0] << 24) | ((uint32_t)RX_Command.data[1] << 16) | ((uint32_t)RX_Command.data[2] << 8) | (uint32_t)RX_Command.data[3] );

                        /*Error handling*/
                        if( (tempUserConfig.BMS_SerialNumber > 4294967290) || (tempUserConfig.BMS_SerialNumber < 0) )
                        {
                           commandProcessingStatus.commandProcessingError = 1;
                           configUpdateSubFunctionCodeStatus[12] = 0;
                        }
                        else
                        {
                            commandProcessingStatus.commandProcessingError = 0;
                            configUpdateSubFunctionCodeStatus[12] = 1;
                        }
                        break;
                    case 13:
                    	tempUserConfig.OCD_1_Threshold      = (((uint16_t)RX_Command.data[0] << 8) | (uint16_t)RX_Command.data[1]);
                        tempUserConfig.OCD_1_TriggerDelay   = RX_Command.data[2];
                        tempUserConfig.OCD_2_Threshold   	= (((uint16_t)RX_Command.data[3] << 8) | (uint16_t)RX_Command.data[4]);
                        tempUserConfig.chargeOverCurrent   	= (((uint16_t)RX_Command.data[5] << 8) | (uint16_t)RX_Command.data[6]);
                        tempUserConfig.chargeOverCurrentThresholdLevel_1 = RX_Command.data[7];

                        /*Error handling*/
#if(BMS_CURRENT_CAPACITY == CURRENT_CONTACTOR)
                        if( (tempUserConfig.OCD_1_Threshold > 350) || (tempUserConfig.OCD_1_Threshold < 30) || (tempUserConfig.OCD_1_TriggerDelay > 240) || (tempUserConfig.OCD_1_TriggerDelay < 5) || (tempUserConfig.OCD_2_Threshold > 350) ||
							(tempUserConfig.OCD_2_Threshold < 100) || (tempUserConfig.chargeOverCurrent > 350) || (tempUserConfig.chargeOverCurrent < 20) /*|| (tempUserConfig.chargeOverCurrentThresholdLevel_1 > 150) || (tempUserConfig.chargeOverCurrentThresholdLevel_1 < 1)*/)
#elif (BMS_CURRENT_CAPACITY == CURRENT_75A)
						if( (tempUserConfig.OCD_1_Threshold > 85) || (tempUserConfig.OCD_1_Threshold < 15) || (tempUserConfig.OCD_1_TriggerDelay > 40) || (tempUserConfig.OCD_1_TriggerDelay < 5) || (tempUserConfig.OCD_2_Threshold > 210) ||
							(tempUserConfig.OCD_2_Threshold < 15) || (tempUserConfig.chargeOverCurrent > 85) || (tempUserConfig.chargeOverCurrent < 15) /*|| (tempUserConfig.chargeOverCurrentThresholdLevel_1 > 80) || (tempUserConfig.chargeOverCurrentThresholdLevel_1 < 1)*/)
#elif (BMS_CURRENT_CAPACITY == CURRENT_60A)
						if( (tempUserConfig.OCD_1_Threshold > 65) || (tempUserConfig.OCD_1_Threshold < 15) || (tempUserConfig.OCD_1_TriggerDelay > 40) || (tempUserConfig.OCD_1_TriggerDelay < 5) || (tempUserConfig.OCD_2_Threshold > 155) ||
							(tempUserConfig.OCD_2_Threshold < 15) || (tempUserConfig.chargeOverCurrent > 65) || (tempUserConfig.chargeOverCurrent < 15) /*|| (tempUserConfig.chargeOverCurrentThresholdLevel_1 > 60) || (tempUserConfig.chargeOverCurrentThresholdLevel_1 < 1)*/)
#endif
                        {
                           commandProcessingStatus.commandProcessingError = 1;
                           configUpdateSubFunctionCodeStatus[13] = 0;
                        }
                        else
                        {
                            commandProcessingStatus.commandProcessingError = 0;
                            configUpdateSubFunctionCodeStatus[13] = 1;
                        }
                        break;
                }
            }
            /*Apply configuration update*/
            else if((RX_Command.functionCode == 3) && (RX_Command.subFunctionCode == 0) && (commandProcessingStatus.BMS_ConfigModeStateStatus == 1) )
            {
                /*check that all update command sub-functions are received*/
                for(uint8_t counter = 0; counter < (USER_COMMAND_CONFIG_UPDATE_SUB_FUNCTION_NUMBER + 1); counter ++)
                {
                    if(configUpdateSubFunctionCodeStatus[counter] == 1)
                    {
                        configUpdateSubFunctionCodeCounter++;
                    }
                }
                /*if all sub-functions are received then update the configuration now*/
                if(configUpdateSubFunctionCodeCounter >= USER_COMMAND_CONFIG_UPDATE_SUB_FUNCTION_NUMBER)
                {
                    /*new configuration is updated from temporary structure*/
                	userConfig = tempUserConfig;

                	userConfigChangeRequestUpdate((Struct_EEPROM_Runtime_Parameter_Data *)&EEPROM_RuntimeParameter, (Struct_EEPROM_User_Config_Data *)&userConfig);

                    /****BQ parameter is updated*****/
                    write_BQ769xx_DataMemorySettings(1);

                    read_BQ769xx_DataMemorySettings();

                    commandProcessingStatus.commandProcessingError = 0;
                }
                else
                {
                    commandProcessingStatus.commandProcessingError = 1;
                }

                WEC_STD_Library_memset((void *)&tempUserConfig, 0, sizeof(tempUserConfig));
                WEC_STD_Library_memset((void *)configUpdateSubFunctionCodeStatus, 0, sizeof(configUpdateSubFunctionCodeStatus));
                configUpdateSubFunctionCodeCounter = 0;
            }
            /*exit configuration update*/
            else if( (RX_Command.functionCode == 4) &&  (RX_Command.subFunctionCode == 0))
            {
            	if(commandProcessingStatus.BMS_ConfigModeStateStatus == 1)
            	{
            		WEC_STD_Library_memset((void *)configUpdateSubFunctionCodeStatus, 0, sizeof(configUpdateSubFunctionCodeStatus));
					configUpdateSubFunctionCodeCounter = 0;

					userExitConfigUpdateModeRequest = 1;

					commandProcessingStatus.BMS_ConfigModeStateStatus = 0;

					exit_CONFIG_UPDATE_Mode();

					writeWithDirectCommand(ALARM_STATUS, 0xFFFF);
            	}

                commandProcessingStatus.commandProcessingError = 0;
            }
            /*check for read configuration request*/
            else if(RX_Command.functionCode == 9)
            {
                sendConfigurationData();

                commandProcessingStatus.commandProcessingError = 0;
            }

            /*Before config update mode, if config update data is received return error frame */
            if( (RX_Command.functionCode == 2) && (commandProcessingStatus.BMS_ConfigModeStateStatus == 0) )
            {
                commandProcessingStatus.commandProcessingError = 1;
            }
        }
        else
        {
            /*return error to indicate received data is incorrect*/
            commandProcessingStatus.commandProcessingError = 1;
        }

        WEC_STD_Library_memset((void *)USART_Command_RX_Buffer, 0, sizeof(USART_Command_RX_Buffer));
        USART_RX_Counter = 0;


        commandProcessingStatus.dataReceiveBlockStaus = 0;

        USART_Command_TX_Buffer[0]    = RX_Command.startByte;
        USART_Command_TX_Buffer[1]    = RX_Command.originalAddress;
        USART_Command_TX_Buffer[2]    = USER_COMMAND_BMS_ADDRESS;
        USART_Command_TX_Buffer[3]    = RX_Command.functionCode;
        USART_Command_TX_Buffer[4]    = RX_Command.subFunctionCode;

        if(commandProcessingStatus.commandProcessingError == 0)
        {
        	WEC_STD_Library_memset((void *)&USART_Command_TX_Buffer[5], 1, sizeof(RX_Command.data));
        }
        else if(commandProcessingStatus.commandProcessingError == 1)
        {
        	WEC_STD_Library_memset((void *)&USART_Command_TX_Buffer[5], 0, sizeof(RX_Command.data));
        }
        USART_Command_TX_Buffer[13]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[5], 8);
        WEC_STD_Library_memcpy((void *)&USART_Command_TX_Buffer[14], RX_Command.endByte, 3);

        USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)sizeof(USART_Command_TX_Buffer), HAL_MAX_DELAY);

        /*If apply configuration update mode is requested and successfully updated to BMS(and also EEPROM) then restart the BMS by stop communicating with BQ. Then BQ toggle the REG1*/
        if((RX_Command.functionCode == 3) && (RX_Command.subFunctionCode == 0) && (commandProcessingStatus.BMS_ConfigModeStateStatus == 1) )
        {
			if(commandProcessingStatus.commandProcessingError == 0)
			{
				exit_CONFIG_UPDATE_Mode();

				reset_BMS_Status = 1;

				while(1)
				{
					;//Reset controller
				}
			}
        }
    }

    /*if data is not received after enter configuration update mode command
     * then after timeout, exit from configuration update mode*/
    if(commandProcessingAccumulator.configUpdateModeTimeoutAccumulator >= commandProcessingConfig.configUpdateModeTimeoutDelay)
    {
        commandProcessingAccumulator.configUpdateModeTimeoutAccumulator = -1;

        WEC_STD_Library_memset((void *)USART_Command_RX_Buffer, 0, sizeof(USART_Command_RX_Buffer));
        USART_RX_Counter = 0;

        WEC_STD_Library_memset((void *)configUpdateSubFunctionCodeStatus, 0, sizeof(configUpdateSubFunctionCodeStatus));
        configUpdateSubFunctionCodeCounter = 0;

        userExitConfigUpdateModeRequest = 1;

        commandProcessingStatus.BMS_ConfigModeStateStatus   = 0;
        commandProcessingStatus.commandProcessingError      = 0;
        commandProcessingStatus.commandReciveVerificationStatus = 0;
        commandProcessingStatus.dataReceiveBlockStaus       = 0;

        exit_CONFIG_UPDATE_Mode();

        writeWithDirectCommand(ALARM_STATUS, 0xFFFF);

    }
    return 0;
}

extern volatile Struct_Present_Active_Cells activeCells;
extern volatile Struct_Settings_Configuration configuration;
extern volatile int32_t BMS_Max_Ah_Capacity;

extern volatile Struct_Fault_Parameters COV_FaultConfig;
extern volatile Struct_Fault_Parameters CUV_FaultConfig;
extern volatile Struct_Fault_Parameters CAN_CHG_CurrentlimitConfig;

extern volatile Struct_Power_Shutdown powerShutdown;
extern volatile Struct_Protection_OCD3 prot_OCD3;
extern volatile Struct_Protection_OCD1 prot_OCD1;
extern volatile Struct_Charge_Termination_Config chargeTerminationConfig;
extern volatile Struct_Protection_OCC prot_OCC;

extern volatile Struct_Fault_Parameters OTC_Config;

extern volatile Struct_Fault_Parameters OTD_Config;
extern volatile Struct_Fault_Parameters OTF_Config;
extern volatile Struct_Fault_Parameters UTC_Config;

extern volatile Struct_Fault_Parameters UTD_Config;
extern volatile Struct_Protection_Recovery prot_Recovery;
extern volatile Struct_Permanent_Fail_SOV permanentFail_SOV;
extern volatile Struct_Permanent_Fail_SUV permanentFail_SUV;

extern volatile Struct_BMS_Present_State_Config BMS_PresentStateConfig;

extern volatile Struct_Cell_Balance_Config cellBalanceConfig;
extern volatile Struct_Cell_Balance_Config EEPROM_ChargeCellBalanceConfig;
extern volatile Struct_Cell_Balance_Config EEPROM_RelaxCellBalanceConfig;

extern volatile Struct_Calibration_Current cali_Current;
extern volatile Struct_Calibration_VCellOffset cali_VCellOffset;

extern volatile Struct_Fault_Parameters POV_FaultConfig;
extern volatile Struct_Fault_Parameters PUV_FaultConfig;
extern volatile Struct_Fault_Parameters OCC_L1_FaultConfig;
extern volatile uint16_t CAN_chargerSetVolatge;

int16_t sendConfigurationData(void)
{
    USART_Command_TX_Buffer[0]    = RX_Command.startByte;
    USART_Command_TX_Buffer[1]    = RX_Command.originalAddress;
    USART_Command_TX_Buffer[2]    = USER_COMMAND_BMS_ADDRESS;
    USART_Command_TX_Buffer[3]    = RX_Command.functionCode;

    /*send Function:9, sub-function:1*/
    USART_Command_TX_Buffer[4]  = 1;
    USART_Command_TX_Buffer[5]  = activeCells.totalNumberOfCellsUsed;
    USART_Command_TX_Buffer[6]  = ((BMS_Max_Ah_Capacity / 10) >> 8);
    USART_Command_TX_Buffer[7]  = ((BMS_Max_Ah_Capacity / 10) & 0xFF);
    USART_Command_TX_Buffer[8]  = (COV_FaultConfig.faultThreshold >> 8);
    USART_Command_TX_Buffer[9]  = (COV_FaultConfig.faultThreshold & 0xFF);
    USART_Command_TX_Buffer[10] = (COV_FaultConfig.faultTriggerDelay / CORE_RUN_MODE_LOOP_SPEED);
    USART_Command_TX_Buffer[11] = (COV_FaultConfig.recoveryThreshold_1 >> 8);
    USART_Command_TX_Buffer[12] = (COV_FaultConfig.recoveryThreshold_1 & 0xFF);

    USART_Command_TX_Buffer[13]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[5], 8);
    WEC_STD_Library_memcpy((void *)&USART_Command_TX_Buffer[14], RX_Command.endByte, 3);

    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)sizeof(USART_Command_TX_Buffer), HAL_MAX_DELAY);
    delay(999);

    /*send Function:9, sub-function:2*/
    USART_Command_TX_Buffer[4]  = 2;
    USART_Command_TX_Buffer[5]  = ((COV_FaultConfig.recoveryDelay_1 / 1000) >> 8);
    USART_Command_TX_Buffer[6]  = ((COV_FaultConfig.recoveryDelay_1 / 1000) & 0xFF);
    USART_Command_TX_Buffer[7]  = (CUV_FaultConfig.faultThreshold >> 8);
    USART_Command_TX_Buffer[8]  = (CUV_FaultConfig.faultThreshold & 0xFF);
    USART_Command_TX_Buffer[9]  = (CUV_FaultConfig.faultTriggerDelay / CORE_RUN_MODE_LOOP_SPEED);
    USART_Command_TX_Buffer[10] = (CUV_FaultConfig.recoveryThreshold_1 >> 8);
    USART_Command_TX_Buffer[11] = (CUV_FaultConfig.recoveryThreshold_1 & 0xFF);
    USART_Command_TX_Buffer[12]	= 0;

    USART_Command_TX_Buffer[13]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[5], 8);
    WEC_STD_Library_memcpy((void *)&USART_Command_TX_Buffer[14], RX_Command.endByte, 3);

    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)sizeof(USART_Command_TX_Buffer), HAL_MAX_DELAY);
    delay(999);

    /*send Function:9, sub-function:3*/
    USART_Command_TX_Buffer[4]  = 3;
    USART_Command_TX_Buffer[5]  = (powerShutdown.shutdownCellVoltage >> 8);
    USART_Command_TX_Buffer[6]  = (powerShutdown.shutdownCellVoltage & 0xFF);
    USART_Command_TX_Buffer[7]  = (CAN_CHG_CurrentlimitConfig.faultThreshold >> 8);
    USART_Command_TX_Buffer[8]  = (CAN_CHG_CurrentlimitConfig.faultThreshold & 0xFF);
    USART_Command_TX_Buffer[9]  = (OCC_L1_FaultConfig.faultTriggerDelay / CORE_RUN_MODE_LOOP_SPEED);
    USART_Command_TX_Buffer[10] = (chargeTerminationConfig.minCellThreshold >> 8);
    USART_Command_TX_Buffer[11] = (chargeTerminationConfig.minCellThreshold & 0xFF);
    USART_Command_TX_Buffer[12] = 0;

    USART_Command_TX_Buffer[13]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[5], 8);
    WEC_STD_Library_memcpy((void *)&USART_Command_TX_Buffer[14], RX_Command.endByte, 3);

    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)sizeof(USART_Command_TX_Buffer), HAL_MAX_DELAY);
    delay(999);

    /*send Function:9, sub-function:4*/
    USART_Command_TX_Buffer[4]  = 4;
    USART_Command_TX_Buffer[5]  = (chargeTerminationConfig.ChargeCurrentTaperingThershold >> 8);
    USART_Command_TX_Buffer[6]  = (chargeTerminationConfig.ChargeCurrentTaperingThershold & 0xFF);
    USART_Command_TX_Buffer[7]  = OTC_Config.faultThreshold;
    USART_Command_TX_Buffer[8]  = OTC_Config.recoveryThreshold_1;
    USART_Command_TX_Buffer[9]  = (OTC_Config.faultTriggerDelay / 1000);
    USART_Command_TX_Buffer[10]  = OTD_Config.faultThreshold;
    USART_Command_TX_Buffer[11]  = OTD_Config.recoveryThreshold_1;
    USART_Command_TX_Buffer[12]  = (OTD_Config.faultTriggerDelay / 1000);

    USART_Command_TX_Buffer[13]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[5], 8);
    WEC_STD_Library_memcpy((void *)&USART_Command_TX_Buffer[14], RX_Command.endByte, 3);

    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)sizeof(USART_Command_TX_Buffer), HAL_MAX_DELAY);
    delay(999);

    /*send Function:9, sub-function:5*/
    USART_Command_TX_Buffer[4]  = 5;
    USART_Command_TX_Buffer[5]  = OTF_Config.faultThreshold;
    USART_Command_TX_Buffer[6]  = OTF_Config.recoveryThreshold_1;
    USART_Command_TX_Buffer[7]  = (OTF_Config.faultTriggerDelay / 1000);
    USART_Command_TX_Buffer[8]  = UTC_Config.faultThreshold;
    USART_Command_TX_Buffer[9]  = UTC_Config.recoveryThreshold_1;
    USART_Command_TX_Buffer[10]  = (UTC_Config.faultTriggerDelay / 1000);
    USART_Command_TX_Buffer[11]  = (CAN_chargerSetVolatge >> 8);
    USART_Command_TX_Buffer[12]  = (CAN_chargerSetVolatge & 0xFF);

    USART_Command_TX_Buffer[13]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[5], 8);
    WEC_STD_Library_memcpy((void *)&USART_Command_TX_Buffer[14], RX_Command.endByte, 3);

    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)sizeof(USART_Command_TX_Buffer), HAL_MAX_DELAY);
    delay(999);

    /*send Function:9, sub-function:6*/
    USART_Command_TX_Buffer[4]  = 6;
    USART_Command_TX_Buffer[5]  = UTD_Config.faultThreshold;
    USART_Command_TX_Buffer[6]  = UTD_Config.recoveryThreshold_1;
    USART_Command_TX_Buffer[7]  = (UTD_Config.faultTriggerDelay / 1000);
    USART_Command_TX_Buffer[8]  = prot_Recovery.time;
    USART_Command_TX_Buffer[9]  = (permanentFail_SOV.threshold >> 8);
    USART_Command_TX_Buffer[10] = (permanentFail_SOV.threshold & 0xFF);
    USART_Command_TX_Buffer[11] = (permanentFail_SUV.threshold >> 8);
    USART_Command_TX_Buffer[12] = (permanentFail_SUV.threshold & 0xFF);

    USART_Command_TX_Buffer[13]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[5], 8);
    WEC_STD_Library_memcpy((void *)&USART_Command_TX_Buffer[14], RX_Command.endByte, 3);

    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)sizeof(USART_Command_TX_Buffer), HAL_MAX_DELAY);
    delay(999);

    /*send Function:9, sub-function:7*/
    USART_Command_TX_Buffer[4]  = 7;
    USART_Command_TX_Buffer[5]  = (EEPROM_ChargeCellBalanceConfig.maxVoltThreshold >> 8);
    USART_Command_TX_Buffer[6]  = (EEPROM_ChargeCellBalanceConfig.maxVoltThreshold & 0xFF);
    USART_Command_TX_Buffer[7]  = (EEPROM_ChargeCellBalanceConfig.minVoltThreshold >> 8);
    USART_Command_TX_Buffer[8]  = (EEPROM_ChargeCellBalanceConfig.minVoltThreshold & 0xFF);
    USART_Command_TX_Buffer[9]  = EEPROM_ChargeCellBalanceConfig.startDelta;
    USART_Command_TX_Buffer[10] = EEPROM_ChargeCellBalanceConfig.stopDelta;
    USART_Command_TX_Buffer[11] = (EEPROM_ChargeCellBalanceConfig.balancingON_Time / 1000);
    USART_Command_TX_Buffer[12] = (EEPROM_ChargeCellBalanceConfig.balancingOFF_Time / 1000);

    USART_Command_TX_Buffer[13]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[5], 8);
    WEC_STD_Library_memcpy((void *)&USART_Command_TX_Buffer[14], RX_Command.endByte, 3);

    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)sizeof(USART_Command_TX_Buffer), HAL_MAX_DELAY);
    delay(999);

    /*send Function:9, sub-function:8*/
    USART_Command_TX_Buffer[4]  = 8;
    USART_Command_TX_Buffer[5]  = (EEPROM_RelaxCellBalanceConfig.maxVoltThreshold >> 8);
    USART_Command_TX_Buffer[6]  = (EEPROM_RelaxCellBalanceConfig.maxVoltThreshold & 0xFF);
    USART_Command_TX_Buffer[7]  = (EEPROM_RelaxCellBalanceConfig.minVoltThreshold >> 8);
    USART_Command_TX_Buffer[8]  = (EEPROM_RelaxCellBalanceConfig.minVoltThreshold & 0xFF);
    USART_Command_TX_Buffer[9]  = EEPROM_RelaxCellBalanceConfig.startDelta;
    USART_Command_TX_Buffer[10] = EEPROM_RelaxCellBalanceConfig.stopDelta;
    USART_Command_TX_Buffer[11] = (EEPROM_RelaxCellBalanceConfig.balancingON_Time / 1000);
    USART_Command_TX_Buffer[12] = (EEPROM_RelaxCellBalanceConfig.balancingOFF_Time / 1000);

    USART_Command_TX_Buffer[13]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[5], 8);
    WEC_STD_Library_memcpy((void *)&USART_Command_TX_Buffer[14], RX_Command.endByte, 3);

    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)sizeof(USART_Command_TX_Buffer), HAL_MAX_DELAY);
    delay(999);


    /*send Function:9, sub-function:9*/
    USART_Command_TX_Buffer[4]  = 9;
    USART_Command_TX_Buffer[5]  = ( (BMS_PresentStateConfig.chargeToIdleStateTimeoutDelay / (1000 * 60)) >> 8);
    USART_Command_TX_Buffer[6]  = ( (BMS_PresentStateConfig.chargeToIdleStateTimeoutDelay / (1000 * 60)) & 0xFF);
    USART_Command_TX_Buffer[7]  = ( (BMS_PresentStateConfig.idleAfterChargeToIdleBasedOnTimeDelay / (1000 * 60)) >> 8);
    USART_Command_TX_Buffer[8]  = ( (BMS_PresentStateConfig.idleAfterChargeToIdleBasedOnTimeDelay / (1000 * 60)) & 0xFF);
    USART_Command_TX_Buffer[9]  = (BMS_PresentStateConfig.idleAfterChargeToIdleBasedOnVoltThreshold >> 8);
    USART_Command_TX_Buffer[10] = (BMS_PresentStateConfig.idleAfterChargeToIdleBasedOnVoltThreshold & 0xFF);
    USART_Command_TX_Buffer[11] = ( (BMS_PresentStateConfig.idleAfterChargeCellBalance_OFF_TimeoutDelay / (1000 * 60)) >> 8);
    USART_Command_TX_Buffer[12] = ( (BMS_PresentStateConfig.idleAfterChargeCellBalance_OFF_TimeoutDelay / (1000 * 60)) & 0xFF);

    USART_Command_TX_Buffer[13]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[5], 8);
    WEC_STD_Library_memcpy((void *)&USART_Command_TX_Buffer[14], RX_Command.endByte, 3);

    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)sizeof(USART_Command_TX_Buffer), HAL_MAX_DELAY);
    delay(999);

    /*send Function:9, sub-function:10*/
    USART_Command_TX_Buffer[4]  = 10;
    USART_Command_TX_Buffer[5]  = ((int32_t)(cali_Current.CC_gain * 1000000) >> 24) & 0xFF;
    USART_Command_TX_Buffer[6]  = ((int32_t)(cali_Current.CC_gain * 1000000) >> 16) & 0xFF;
    USART_Command_TX_Buffer[7]  = ((int32_t)(cali_Current.CC_gain * 1000000) >> 8) & 0xFF;
    USART_Command_TX_Buffer[8]  = ((int32_t)(cali_Current.CC_gain * 1000000) & 0xFF);
    USART_Command_TX_Buffer[9]  = cali_VCellOffset.VCellOffset;
    USART_Command_TX_Buffer[10] = (EEPROM_RuntimeParameter.BMS_AccumulatedCycleCount  >> 8);
    USART_Command_TX_Buffer[11] = (EEPROM_RuntimeParameter.BMS_AccumulatedCycleCount & 0xFF);
    USART_Command_TX_Buffer[12] = 0;

    USART_Command_TX_Buffer[13]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[5], 8);
    WEC_STD_Library_memcpy((void *)&USART_Command_TX_Buffer[14], RX_Command.endByte, 3);

    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)sizeof(USART_Command_TX_Buffer), HAL_MAX_DELAY);
    delay(999);

    /*send Function:9, sub-function:11*/
    USART_Command_TX_Buffer[4]  = 11;
    USART_Command_TX_Buffer[5]  = ((POV_FaultConfig.faultThreshold / 10) >> 8) & 0xFF;
    USART_Command_TX_Buffer[6]  = (POV_FaultConfig.faultThreshold / 10) & 0xFF;
    USART_Command_TX_Buffer[7]  = ((POV_FaultConfig.recoveryThreshold_1 / 10) >> 8) & 0xFF;
    USART_Command_TX_Buffer[8]  = (POV_FaultConfig.recoveryThreshold_1 / 10) & 0xFF;
    USART_Command_TX_Buffer[9]  = ((PUV_FaultConfig.faultThreshold / 10) >> 8) & 0xFF;
    USART_Command_TX_Buffer[10] = (PUV_FaultConfig.faultThreshold / 10) & 0xFF;
    USART_Command_TX_Buffer[11] = ((PUV_FaultConfig.recoveryThreshold_1 / 10) >> 8) & 0xFF;
    USART_Command_TX_Buffer[12] = (PUV_FaultConfig.recoveryThreshold_1 / 10) & 0xFF;

    USART_Command_TX_Buffer[13]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[5], 8);
    WEC_STD_Library_memcpy((void *)&USART_Command_TX_Buffer[14], RX_Command.endByte, 3);

    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)sizeof(USART_Command_TX_Buffer), HAL_MAX_DELAY);
    delay(999);

    /*send Function:9, sub-function:12*/
    USART_Command_TX_Buffer[4]  = 12;
    USART_Command_TX_Buffer[5]  = ((int32_t)user_BMS_SerialNumber >> 24) & 0xFF;
    USART_Command_TX_Buffer[6]  = ((int32_t)user_BMS_SerialNumber >> 16) & 0xFF;
    USART_Command_TX_Buffer[7]  = ((int32_t)user_BMS_SerialNumber >> 8) & 0xFF;
    USART_Command_TX_Buffer[8]  = ((int32_t)user_BMS_SerialNumber) & 0xFF;
    USART_Command_TX_Buffer[9]  = ((BMS_ConfigUpdateAccumulator) >> 8) & 0xFF;
    USART_Command_TX_Buffer[10] = (BMS_ConfigUpdateAccumulator) & 0xFF;
    USART_Command_TX_Buffer[11] = ((BMS_SOFTWARE_UPDATE) >> 8) & 0xFF;
    USART_Command_TX_Buffer[12] = (BMS_SOFTWARE_UPDATE) & 0xFF;

    USART_Command_TX_Buffer[13]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[5], 8);
    WEC_STD_Library_memcpy((void *)&USART_Command_TX_Buffer[14], RX_Command.endByte, 3);

    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)sizeof(USART_Command_TX_Buffer), HAL_MAX_DELAY);
    delay(999);

    /*send Function:9, sub-function:13*/
    USART_Command_TX_Buffer[4]  = 13;
    USART_Command_TX_Buffer[5]  = (( -(prot_OCD3.threshold * BMS_USER_AMP) / 1000) >> 8) & 0xFF;
    USART_Command_TX_Buffer[6]  = ( -(prot_OCD3.threshold * BMS_USER_AMP) / 1000) & 0xFF;
    USART_Command_TX_Buffer[7]  = prot_OCD3.delay;
    USART_Command_TX_Buffer[8]  = ((prot_OCD1.threshold * BMS_SENS_RESISTOR_VALUE * 2/*unit of 2mVolt*/) >> 8) & 0xFF;
    USART_Command_TX_Buffer[9]  = ((prot_OCD1.threshold * BMS_SENS_RESISTOR_VALUE * 2/*unit of 2mVolt*/) & 0xFF);
    USART_Command_TX_Buffer[10] = ((prot_OCC.threshold * BMS_SENS_RESISTOR_VALUE * 2/*unit of 2mVolt*/) >> 8) & 0xFF;
    USART_Command_TX_Buffer[11] = ((prot_OCC.threshold * BMS_SENS_RESISTOR_VALUE * 2/*unit of 2mVolt*/) & 0xFF);
    USART_Command_TX_Buffer[12] = (OCC_L1_FaultConfig.faultThreshold / 1000);

    USART_Command_TX_Buffer[13]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[5], 8);
    WEC_STD_Library_memcpy((void *)&USART_Command_TX_Buffer[14], RX_Command.endByte, 3);

    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)sizeof(USART_Command_TX_Buffer), HAL_MAX_DELAY);
    delay(999);

    return 0;
}

extern volatile uint16_t BMS_RestartCounter;

extern volatile uint32_t RTC_TimeAccumulator;

extern Struct_BMS_CellVolt_And_Current cellVoltageAndCurrent;
extern volatile int16_t maxCellVoltage, minCellVoltage, cellVoltDifference;
extern volatile int32_t averageCellVoltage;

extern volatile int8_t SOC_ChargePercentage;
extern volatile uint16_t BMS_CycleCount;
extern volatile int32_t controllerAccumulatedCharge;
extern volatile int32_t BQ_AccumulatedChargeIntegralPart;

extern volatile uint16_t BQ_WriteBalanceFlagFromSubCommand;

extern volatile uint8_t IgnitionKeyStatus;

extern volatile Struct_BMS_Present_State_Status BMS_PresentStateStatus;
extern volatile uint8_t chargeTerminationStatus;
extern volatile uint8_t read_BQ_SleepStateStatus;

extern Struct_Tempearature_In_Celsius temperatureInCelsius;

extern volatile Struct_BQ769xx_Faults BQ_Faults;

extern volatile uint8_t cellDisconnectStatus;

extern volatile Struct_Power_Shutdown       	powerShutdownRead;
extern volatile Struct_Protection_OCD3 			prot_OCD3_Read;
extern volatile Struct_Protection_OCD1 			prot_OCD1_Read;
extern volatile Struct_Protection_OCC 			prot_OCC_Read;
extern volatile Struct_Permanent_Fail_SUV 		permanentFail_SUV_Read;
extern volatile Struct_Permanent_Fail_SOV 		permanentFail_SOV_Read;
extern volatile Struct_Calibration_Current 		cali_CurrentRead;
extern volatile Struct_Calibration_VCellOffset 	cali_VCellOffsetRead;

extern volatile uint8_t configSerialTransferStatus;
extern volatile uint16_t configSerialTransferTimeAccumulator;

extern volatile uint16_t charger_ACK_Status;
#if (MICRO_SD_CARD_FEATURE_STATUS == FEATURE_ENABLE)
extern volatile Struct_Config_File config_File;
#endif
extern volatile uint8_t thermalRunawayStatus;
extern volatile uint8_t temp_60_Alarm_FaultStatus;
extern volatile uint8_t changeInTemperatureDetectionStatus;
extern volatile int16_t maxCellTemperature, minCellTemperature;

int16_t sendRuntimeDataToSerialMonitor(int32_t loopSpeed)
{
	if(configSerialTransferStatus == 1)
	{
		configSerialTransferStatus = 0;
		configSerialTransferTimeAccumulator = 0;

		/*Frame : 1, Sub frame : 1*/
	    USART_Command_TX_Buffer[0]  = '<';
	    USART_Command_TX_Buffer[1]  = 1;
	    USART_Command_TX_Buffer[2]  = '+';
	    USART_Command_TX_Buffer[3]  = activeCells.totalNumberOfCellsUsed;
	    USART_Command_TX_Buffer[4]  = ((BMS_Max_Ah_Capacity / 10) >> 8);
	    USART_Command_TX_Buffer[5]  = ((BMS_Max_Ah_Capacity / 10) & 0xFF);
	    USART_Command_TX_Buffer[6]  = (COV_FaultConfig.faultThreshold >> 8);
	    USART_Command_TX_Buffer[7]  = (COV_FaultConfig.faultThreshold & 0xFF);
	    USART_Command_TX_Buffer[8]  = (COV_FaultConfig.faultTriggerDelay / CORE_RUN_MODE_LOOP_SPEED);
	    USART_Command_TX_Buffer[9]  = (COV_FaultConfig.recoveryThreshold_1 >> 8);
	    USART_Command_TX_Buffer[10] = (COV_FaultConfig.recoveryThreshold_1 & 0xFF);
	    USART_Command_TX_Buffer[11] = '+';
	    USART_Command_TX_Buffer[12] = checkSum((const uint8_t *)&USART_Command_TX_Buffer[3], 8);

	    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)13, HAL_MAX_DELAY);

	    /*Frame : 1, Sub frame : 2*/
	    USART_Command_TX_Buffer[0]  = '+';
	    USART_Command_TX_Buffer[1]  = ((COV_FaultConfig.recoveryDelay_1 / 1000) >> 8);
	    USART_Command_TX_Buffer[2]  = ((COV_FaultConfig.recoveryDelay_1 / 1000) & 0xFF);
	    USART_Command_TX_Buffer[3]  = (CUV_FaultConfig.faultThreshold >> 8);
	    USART_Command_TX_Buffer[4]  = (CUV_FaultConfig.faultThreshold & 0xFF);
	    USART_Command_TX_Buffer[5]  = (CUV_FaultConfig.faultTriggerDelay / CORE_RUN_MODE_LOOP_SPEED);
	    USART_Command_TX_Buffer[6] 	= (CUV_FaultConfig.recoveryThreshold_1 >> 8);
	    USART_Command_TX_Buffer[7] 	= (CUV_FaultConfig.recoveryThreshold_1 & 0xFF);
	    USART_Command_TX_Buffer[8]	= 0;	/*Reserved*/
	    USART_Command_TX_Buffer[9] 	= '+';
	    USART_Command_TX_Buffer[10] = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	    /*Frame : 1, Sub frame : 3*/
	    USART_Command_TX_Buffer[0]  = '+';
	    USART_Command_TX_Buffer[1]  = (powerShutdownRead.shutdownCellVoltage >> 8);
	    USART_Command_TX_Buffer[2]  = (powerShutdownRead.shutdownCellVoltage & 0xFF);
	    USART_Command_TX_Buffer[3]  = (CAN_CHG_CurrentlimitConfig.faultThreshold >> 8);
	    USART_Command_TX_Buffer[4]  = (CAN_CHG_CurrentlimitConfig.faultThreshold & 0xFF);
	    USART_Command_TX_Buffer[5]  = (OCC_L1_FaultConfig.faultTriggerDelay / CORE_RUN_MODE_LOOP_SPEED);
	    USART_Command_TX_Buffer[6] 	= (chargeTerminationConfig.minCellThreshold >> 8);
	    USART_Command_TX_Buffer[7] 	= (chargeTerminationConfig.minCellThreshold & 0xFF);
	    USART_Command_TX_Buffer[8] 	= 0;	/*Reserved*/
	    USART_Command_TX_Buffer[9] 	= '+';
	    USART_Command_TX_Buffer[10] = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	    /*Frame : 1, Sub frame : 4*/
	    USART_Command_TX_Buffer[0]  = '+';
	    USART_Command_TX_Buffer[1]  = (chargeTerminationConfig.ChargeCurrentTaperingThershold >> 8);
	    USART_Command_TX_Buffer[2]  = (chargeTerminationConfig.ChargeCurrentTaperingThershold & 0xFF);
	    USART_Command_TX_Buffer[3]  = OTC_Config.faultThreshold;
	    USART_Command_TX_Buffer[4]  = OTC_Config.recoveryThreshold_1;
	    USART_Command_TX_Buffer[5]  = (OTC_Config.faultTriggerDelay / 1000);
	    USART_Command_TX_Buffer[6]  = OTD_Config.faultThreshold;
	    USART_Command_TX_Buffer[7]  = OTD_Config.recoveryThreshold_1;
	    USART_Command_TX_Buffer[8]  = (OTD_Config.faultTriggerDelay / 1000);
	    USART_Command_TX_Buffer[9] 	= '+';
	    USART_Command_TX_Buffer[10] = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	    /*Frame : 1, Sub frame : 5*/
	    USART_Command_TX_Buffer[0]  = '+';
	    USART_Command_TX_Buffer[1]  = OTF_Config.faultThreshold;
	    USART_Command_TX_Buffer[2]  = OTF_Config.recoveryThreshold_1;
	    USART_Command_TX_Buffer[3]  = (OTF_Config.faultTriggerDelay / 1000);
	    USART_Command_TX_Buffer[4]  = UTC_Config.faultThreshold;
	    USART_Command_TX_Buffer[5]  = UTC_Config.recoveryThreshold_1;
	    USART_Command_TX_Buffer[6]  = (UTC_Config.faultTriggerDelay / 1000);
	    USART_Command_TX_Buffer[7]  = (CAN_chargerSetVolatge >> 8);
	    USART_Command_TX_Buffer[8]  = (CAN_chargerSetVolatge & 0xFF);
	    USART_Command_TX_Buffer[9] 	= '+';
	    USART_Command_TX_Buffer[10] = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	    /*Frame : 1, Sub frame : 6*/
	    USART_Command_TX_Buffer[0]  = '+';
	    USART_Command_TX_Buffer[1]  = UTD_Config.faultThreshold;
	    USART_Command_TX_Buffer[2]  = UTD_Config.recoveryThreshold_1;
	    USART_Command_TX_Buffer[3]  = (UTD_Config.faultTriggerDelay / 1000);
	    USART_Command_TX_Buffer[4]  = prot_Recovery.time;
	    USART_Command_TX_Buffer[5]  = (permanentFail_SOV_Read.threshold >> 8);
	    USART_Command_TX_Buffer[6] 	= (permanentFail_SOV_Read.threshold & 0xFF);
	    USART_Command_TX_Buffer[7] 	= (permanentFail_SUV_Read.threshold >> 8);
	    USART_Command_TX_Buffer[8] 	= (permanentFail_SUV_Read.threshold & 0xFF);
	    USART_Command_TX_Buffer[9] 	= '+';
	    USART_Command_TX_Buffer[10] = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	    /*Frame : 1, Sub frame : 7*/
	    USART_Command_TX_Buffer[0]  = '+';
	    USART_Command_TX_Buffer[1]  = (EEPROM_ChargeCellBalanceConfig.maxVoltThreshold >> 8);
	    USART_Command_TX_Buffer[2]  = (EEPROM_ChargeCellBalanceConfig.maxVoltThreshold & 0xFF);
	    USART_Command_TX_Buffer[3]  = (EEPROM_ChargeCellBalanceConfig.minVoltThreshold >> 8);
	    USART_Command_TX_Buffer[4]  = (EEPROM_ChargeCellBalanceConfig.minVoltThreshold & 0xFF);
	    USART_Command_TX_Buffer[5]  = EEPROM_ChargeCellBalanceConfig.startDelta;
	    USART_Command_TX_Buffer[6] 	= EEPROM_ChargeCellBalanceConfig.stopDelta;
	    USART_Command_TX_Buffer[7] 	= (EEPROM_ChargeCellBalanceConfig.balancingON_Time / 1000);
	    USART_Command_TX_Buffer[8] 	= (EEPROM_ChargeCellBalanceConfig.balancingOFF_Time / 1000);
	    USART_Command_TX_Buffer[9] 	= '+';
	    USART_Command_TX_Buffer[10] = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	    /*Frame : 1, Sub frame : 8*/
	    USART_Command_TX_Buffer[0]  = '+';
	    USART_Command_TX_Buffer[1]  = (EEPROM_RelaxCellBalanceConfig.maxVoltThreshold >> 8);
	    USART_Command_TX_Buffer[2]  = (EEPROM_RelaxCellBalanceConfig.maxVoltThreshold & 0xFF);
	    USART_Command_TX_Buffer[3]  = (EEPROM_RelaxCellBalanceConfig.minVoltThreshold >> 8);
	    USART_Command_TX_Buffer[4]  = (EEPROM_RelaxCellBalanceConfig.minVoltThreshold & 0xFF);
	    USART_Command_TX_Buffer[5]  = EEPROM_RelaxCellBalanceConfig.startDelta;
	    USART_Command_TX_Buffer[6] 	= EEPROM_RelaxCellBalanceConfig.stopDelta;
	    USART_Command_TX_Buffer[7] 	= (EEPROM_RelaxCellBalanceConfig.balancingON_Time / 1000);
	    USART_Command_TX_Buffer[8] 	= (EEPROM_RelaxCellBalanceConfig.balancingOFF_Time / 1000);
	    USART_Command_TX_Buffer[9] 	= '+';
	    USART_Command_TX_Buffer[10] = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	    /*Frame : 1, Sub frame : 9*/
	    USART_Command_TX_Buffer[0]  = '+';
	    USART_Command_TX_Buffer[1]  = ((BMS_PresentStateConfig.chargeToIdleStateTimeoutDelay / (1000 * 60)) >> 8);
	    USART_Command_TX_Buffer[2]  = ((BMS_PresentStateConfig.chargeToIdleStateTimeoutDelay / (1000 * 60)) & 0xFF);
	    USART_Command_TX_Buffer[3]  = ((BMS_PresentStateConfig.idleAfterChargeToIdleBasedOnTimeDelay / (1000 * 60)) >> 8);
	    USART_Command_TX_Buffer[4]  = ((BMS_PresentStateConfig.idleAfterChargeToIdleBasedOnTimeDelay / (1000 * 60)) & 0xFF);
	    USART_Command_TX_Buffer[5]  = (BMS_PresentStateConfig.idleAfterChargeToIdleBasedOnVoltThreshold >> 8);
	    USART_Command_TX_Buffer[6] 	= (BMS_PresentStateConfig.idleAfterChargeToIdleBasedOnVoltThreshold & 0xFF);
	    USART_Command_TX_Buffer[7] 	= ((BMS_PresentStateConfig.idleAfterChargeCellBalance_OFF_TimeoutDelay / (1000 * 60)) >> 8);
	    USART_Command_TX_Buffer[8] 	= ((BMS_PresentStateConfig.idleAfterChargeCellBalance_OFF_TimeoutDelay / (1000 * 60)) & 0xFF);
	    USART_Command_TX_Buffer[9] 	= '+';
	    USART_Command_TX_Buffer[10] = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	    /*Frame : 1, Sub frame : 10*/
	    USART_Command_TX_Buffer[0]  = '+';
	    USART_Command_TX_Buffer[1]  = ((int32_t)(cali_CurrentRead.CC_gain * 1000000) >> 24) & 0xFF;
	    USART_Command_TX_Buffer[2]  = ((int32_t)(cali_CurrentRead.CC_gain * 1000000) >> 16) & 0xFF;
	    USART_Command_TX_Buffer[3]  = ((int32_t)(cali_CurrentRead.CC_gain * 1000000) >> 8) & 0xFF;
	    USART_Command_TX_Buffer[4]  = ((int32_t)(cali_CurrentRead.CC_gain * 1000000) & 0xFF);
	    USART_Command_TX_Buffer[5]  = cali_VCellOffsetRead.VCellOffset;
	    USART_Command_TX_Buffer[6] 	= (EEPROM_RuntimeParameter.BMS_AccumulatedCycleCount  >> 8);
	    USART_Command_TX_Buffer[7] 	= (EEPROM_RuntimeParameter.BMS_AccumulatedCycleCount & 0xFF);
	    USART_Command_TX_Buffer[8] 	= 0;	/*Reserved*/
	    USART_Command_TX_Buffer[9] 	= '+';
	    USART_Command_TX_Buffer[10] = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	    /*Frame : 1, Sub frame : 11*/
	    USART_Command_TX_Buffer[0]  = '+';
	    USART_Command_TX_Buffer[1]  = ((POV_FaultConfig.faultThreshold / 10) >> 8) & 0xFF;
	    USART_Command_TX_Buffer[2]  = (POV_FaultConfig.faultThreshold / 10) & 0xFF;
	    USART_Command_TX_Buffer[3]  = ((POV_FaultConfig.recoveryThreshold_1 / 10) >> 8) & 0xFF;
	    USART_Command_TX_Buffer[4]  = (POV_FaultConfig.recoveryThreshold_1 / 10) & 0xFF;
	    USART_Command_TX_Buffer[5]  = ((PUV_FaultConfig.faultThreshold / 10) >> 8) & 0xFF;
	    USART_Command_TX_Buffer[6] 	= (PUV_FaultConfig.faultThreshold / 10) & 0xFF;
	    USART_Command_TX_Buffer[7] 	= ((PUV_FaultConfig.recoveryThreshold_1 / 10) >> 8) & 0xFF;
	    USART_Command_TX_Buffer[8] 	= (PUV_FaultConfig.recoveryThreshold_1 / 10) & 0xFF;
	    USART_Command_TX_Buffer[9] 	= '+';
	    USART_Command_TX_Buffer[10] = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	    /*Frame : 1, Sub frame : 12*/
	    USART_Command_TX_Buffer[0]  = '+';
	    USART_Command_TX_Buffer[1]  = ((int32_t)user_BMS_SerialNumber >> 24) & 0xFF;
	    USART_Command_TX_Buffer[2]  = ((int32_t)user_BMS_SerialNumber >> 16) & 0xFF;
	    USART_Command_TX_Buffer[3]  = ((int32_t)user_BMS_SerialNumber >> 8) & 0xFF;
	    USART_Command_TX_Buffer[4]  = ((int32_t)user_BMS_SerialNumber) & 0xFF;
	    USART_Command_TX_Buffer[5]  = ((BMS_ConfigUpdateAccumulator) >> 8) & 0xFF;
	    USART_Command_TX_Buffer[6] 	= (BMS_ConfigUpdateAccumulator) & 0xFF;
	    USART_Command_TX_Buffer[7] 	= ((BMS_SOFTWARE_UPDATE) >> 8) & 0xFF;
	    USART_Command_TX_Buffer[8] 	= (BMS_SOFTWARE_UPDATE) & 0xFF;
	    USART_Command_TX_Buffer[9] 	= '+';
	    USART_Command_TX_Buffer[10] = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	    /*Frame : 1, Sub frame : 13*/
	    USART_Command_TX_Buffer[0]  = '+';
	    USART_Command_TX_Buffer[1]  = (( -(prot_OCD3_Read.threshold * BMS_USER_AMP) / 1000) >> 8) & 0xFF;
	    USART_Command_TX_Buffer[2]  = ( -(prot_OCD3_Read.threshold * BMS_USER_AMP) / 1000) & 0xFF;
	    USART_Command_TX_Buffer[3]  = prot_OCD3_Read.delay;
	    USART_Command_TX_Buffer[4]  = ((prot_OCD1_Read.threshold * BMS_SENS_RESISTOR_VALUE * 2/*unit of 2mVolt*/) >> 8) & 0xFF;
	    USART_Command_TX_Buffer[5]  = (prot_OCD1_Read.threshold * BMS_SENS_RESISTOR_VALUE * 2/*unit of 2mVolt*/) & 0xFF;
	    USART_Command_TX_Buffer[6] 	= ((prot_OCC_Read.threshold * BMS_SENS_RESISTOR_VALUE * 2/*unit of 2mVolt*/) >> 8) & 0xFF;
	    USART_Command_TX_Buffer[7] 	= (prot_OCC_Read.threshold * BMS_SENS_RESISTOR_VALUE * 2/*unit of 2mVolt*/) & 0xFF;
	    USART_Command_TX_Buffer[8] 	= (OCC_L1_FaultConfig.faultThreshold / 1000);
	    USART_Command_TX_Buffer[9] 	= '+';
	    USART_Command_TX_Buffer[10] = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);
	    USART_Command_TX_Buffer[11] = '>';
	    USART_Command_TX_Buffer[12] = '\r';
	    USART_Command_TX_Buffer[13] = '\n';

	    USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)14, HAL_MAX_DELAY);
	}

	/*Frame : 2, Sub frame : 1*/
	USART_Command_TX_Buffer[0]  = '<';
	USART_Command_TX_Buffer[1]  = 2;
	USART_Command_TX_Buffer[2]  = '+';
	USART_Command_TX_Buffer[3] 	= (uint8_t)(CLIENT_UNQ_NUMBER >> 8) & 0xff;
	USART_Command_TX_Buffer[4] 	= (uint8_t)(CLIENT_UNQ_NUMBER) & 0xff;
	USART_Command_TX_Buffer[5] 	= (uint8_t)BMS_SERIES;
	USART_Command_TX_Buffer[6] 	= (uint8_t)BMS_HW_VERSION;
	USART_Command_TX_Buffer[7] 	= (uint8_t)BMS_CONFIG_MODIFY_COUNT;
	USART_Command_TX_Buffer[8] 	= (uint8_t)BMS_SW_VERSION_MAJOR;
	USART_Command_TX_Buffer[9] 	= (uint8_t)BMS_SW_VERSION_MINOR;
	USART_Command_TX_Buffer[10] = (uint8_t)BMS_SW_VERSION_FEATURE;
	USART_Command_TX_Buffer[11] = '+';
	USART_Command_TX_Buffer[12] = checkSum((const uint8_t *)&USART_Command_TX_Buffer[3], 8);

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)13, HAL_MAX_DELAY);

	/*Frame : 2, Sub frame : 2*/
	USART_Command_TX_Buffer[0]  = '+';
	USART_Command_TX_Buffer[1] = ((BMS_RestartCounter >> 8) & 0xFF);
	USART_Command_TX_Buffer[2] = (BMS_RestartCounter & 0xFF);
	USART_Command_TX_Buffer[3] = ((RTC_TimeAccumulator >> 24) & 0xFF);
	USART_Command_TX_Buffer[4] = ((RTC_TimeAccumulator >> 16) & 0xFF);
	USART_Command_TX_Buffer[5] = ((RTC_TimeAccumulator >> 8) & 0xFF);
	USART_Command_TX_Buffer[6] = (RTC_TimeAccumulator & 0xFF);
	USART_Command_TX_Buffer[7] = ((loopSpeed >> 8) & 0xFF);
	USART_Command_TX_Buffer[8] = (loopSpeed & 0xFF);
	USART_Command_TX_Buffer[9] 	= '+';
	USART_Command_TX_Buffer[10]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	/*Frame : 2, Sub frame : 3*/
	USART_Command_TX_Buffer[0]  = '+';
	USART_Command_TX_Buffer[1] = ((controllerAccumulatedCharge >> 24) & 0xFF);
	USART_Command_TX_Buffer[2] = ((controllerAccumulatedCharge >> 16) & 0xFF);
	USART_Command_TX_Buffer[3] = ((controllerAccumulatedCharge >> 8) & 0xFF);
	USART_Command_TX_Buffer[4] = (controllerAccumulatedCharge & 0xFF);
	USART_Command_TX_Buffer[5] = ((BMS_SW_VERSION_PATCH >> 8) & 0xFF);
	USART_Command_TX_Buffer[6] = (BMS_SW_VERSION_PATCH & 0xFF);
	USART_Command_TX_Buffer[7] = BMS_SW_VERSION_STATUS;
	USART_Command_TX_Buffer[8] = charger_ACK_Status;
	USART_Command_TX_Buffer[9] 	= '+';
	USART_Command_TX_Buffer[10]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	/*Frame : 2, Sub frame : 4*/
	USART_Command_TX_Buffer[0]  = '+';
	USART_Command_TX_Buffer[1] = ((cellVoltageAndCurrent.cellVoltage[0] >> 8) & 0xFF);
	USART_Command_TX_Buffer[2] = (cellVoltageAndCurrent.cellVoltage[0] & 0xFF);
	USART_Command_TX_Buffer[3] = ((cellVoltageAndCurrent.cellVoltage[1] >> 8) & 0xFF);
	USART_Command_TX_Buffer[4] = (cellVoltageAndCurrent.cellVoltage[1] & 0xFF);
	USART_Command_TX_Buffer[5] = ((cellVoltageAndCurrent.cellVoltage[2] >> 8) & 0xFF);
	USART_Command_TX_Buffer[6] = (cellVoltageAndCurrent.cellVoltage[2] & 0xFF);
	USART_Command_TX_Buffer[7] = ((cellVoltageAndCurrent.cellVoltage[3] >> 8) & 0xFF);
	USART_Command_TX_Buffer[8] = (cellVoltageAndCurrent.cellVoltage[3] & 0xFF);
	USART_Command_TX_Buffer[9] 	= '+';
	USART_Command_TX_Buffer[10]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	/*Frame : 2, Sub frame : 5*/
	USART_Command_TX_Buffer[0]  = '+';
	USART_Command_TX_Buffer[1] = ((cellVoltageAndCurrent.cellVoltage[4] >> 8) & 0xFF);
	USART_Command_TX_Buffer[2] = (cellVoltageAndCurrent.cellVoltage[4] & 0xFF);
	USART_Command_TX_Buffer[3] = ((cellVoltageAndCurrent.cellVoltage[5] >> 8) & 0xFF);
	USART_Command_TX_Buffer[4] = (cellVoltageAndCurrent.cellVoltage[5] & 0xFF);
	USART_Command_TX_Buffer[5] = ((cellVoltageAndCurrent.cellVoltage[6] >> 8) & 0xFF);
	USART_Command_TX_Buffer[6] = (cellVoltageAndCurrent.cellVoltage[6] & 0xFF);
	USART_Command_TX_Buffer[7] = ((cellVoltageAndCurrent.cellVoltage[7] >> 8) & 0xFF);
	USART_Command_TX_Buffer[8] = (cellVoltageAndCurrent.cellVoltage[7] & 0xFF);
	USART_Command_TX_Buffer[9] 	= '+';
	USART_Command_TX_Buffer[10]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	/*Frame : 2, Sub frame : 6*/
	USART_Command_TX_Buffer[0]  = '+';
	USART_Command_TX_Buffer[1] = ((cellVoltageAndCurrent.cellVoltage[8] >> 8) & 0xFF);
	USART_Command_TX_Buffer[2] = (cellVoltageAndCurrent.cellVoltage[8] & 0xFF);
	USART_Command_TX_Buffer[3] = ((cellVoltageAndCurrent.cellVoltage[9] >> 8) & 0xFF);
	USART_Command_TX_Buffer[4] = (cellVoltageAndCurrent.cellVoltage[9] & 0xFF);
	USART_Command_TX_Buffer[5] = ((cellVoltageAndCurrent.cellVoltage[10] >> 8) & 0xFF);
	USART_Command_TX_Buffer[6] = (cellVoltageAndCurrent.cellVoltage[10] & 0xFF);
	USART_Command_TX_Buffer[7] = ((cellVoltageAndCurrent.cellVoltage[11] >> 8) & 0xFF);
	USART_Command_TX_Buffer[8] = (cellVoltageAndCurrent.cellVoltage[11] & 0xFF);
	USART_Command_TX_Buffer[9] 	= '+';
	USART_Command_TX_Buffer[10]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	/*Frame : 2, Sub frame : 7*/
	USART_Command_TX_Buffer[0]  = '+';
	USART_Command_TX_Buffer[1] = ((cellVoltageAndCurrent.cellVoltage[12] >> 8) & 0xFF);
	USART_Command_TX_Buffer[2] = (cellVoltageAndCurrent.cellVoltage[12] & 0xFF);
	USART_Command_TX_Buffer[3] = ((cellVoltageAndCurrent.cellVoltage[13] >> 8) & 0xFF);
	USART_Command_TX_Buffer[4] = (cellVoltageAndCurrent.cellVoltage[13] & 0xFF);
	USART_Command_TX_Buffer[5] = ((cellVoltageAndCurrent.cellVoltage[14] >> 8) & 0xFF);
	USART_Command_TX_Buffer[6] = (cellVoltageAndCurrent.cellVoltage[14] & 0xFF);
	USART_Command_TX_Buffer[7] = ((cellVoltageAndCurrent.cellVoltage[15] >> 8) & 0xFF);
	USART_Command_TX_Buffer[8] = (cellVoltageAndCurrent.cellVoltage[15] & 0xFF);
	USART_Command_TX_Buffer[9] 	= '+';
	USART_Command_TX_Buffer[10]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	/*Frame : 2, Sub frame : 8*/
	USART_Command_TX_Buffer[0]  = '+';
	USART_Command_TX_Buffer[1] = 0;
	USART_Command_TX_Buffer[2] = 0;
	USART_Command_TX_Buffer[3] = 0;
	USART_Command_TX_Buffer[4] = 0;
	USART_Command_TX_Buffer[5] = 0;
	USART_Command_TX_Buffer[6] = 0;
	USART_Command_TX_Buffer[7] = 0;
	USART_Command_TX_Buffer[8] = 0;
	USART_Command_TX_Buffer[9] 	= '+';
	USART_Command_TX_Buffer[10]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	/*Frame : 2, Sub frame : 9*/
	USART_Command_TX_Buffer[0]  = '+';
	USART_Command_TX_Buffer[1] = 0;
	USART_Command_TX_Buffer[2] = 0;
	USART_Command_TX_Buffer[3] = 0;
	USART_Command_TX_Buffer[4] = 0;
	USART_Command_TX_Buffer[5] = 0;
	USART_Command_TX_Buffer[6] = 0;
	USART_Command_TX_Buffer[7] = 0;
	USART_Command_TX_Buffer[8] = 0;
	USART_Command_TX_Buffer[9] 	= '+';
	USART_Command_TX_Buffer[10]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	/*Frame : 2, Sub frame : 10*/
	USART_Command_TX_Buffer[0]  = '+';
	USART_Command_TX_Buffer[1] = ((cellVoltageAndCurrent.stackVoltage / 10) >> 8) & 0xff;
	USART_Command_TX_Buffer[2] = (cellVoltageAndCurrent.stackVoltage / 10) & 0xff;
	USART_Command_TX_Buffer[3] = *( (char *)( &cellVoltageAndCurrent.CC2_Current) + 3 );
	USART_Command_TX_Buffer[4] = *( (char *)( &cellVoltageAndCurrent.CC2_Current) + 2 );
	USART_Command_TX_Buffer[5] = *( (char *)( &cellVoltageAndCurrent.CC2_Current) + 1 );
	USART_Command_TX_Buffer[6] = *( (char *)( &cellVoltageAndCurrent.CC2_Current));
	USART_Command_TX_Buffer[7] = 0;
#if (MICRO_SD_CARD_FEATURE_STATUS == FEATURE_ENABLE)
	USART_Command_TX_Buffer[8] = config_File.SD_CardStatus;
#else
	USART_Command_TX_Buffer[8] = 0;
#endif

	USART_Command_TX_Buffer[9] 	= '+';
	USART_Command_TX_Buffer[10]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	/*Frame : 2, Sub frame : 11*/
	USART_Command_TX_Buffer[0]  = '+';
	USART_Command_TX_Buffer[1] = (maxCellVoltage >> 8);
	USART_Command_TX_Buffer[2] = (maxCellVoltage & 0xFF);
	USART_Command_TX_Buffer[3] = (minCellVoltage >> 8);
	USART_Command_TX_Buffer[4] = (minCellVoltage & 0xFF);
	USART_Command_TX_Buffer[5] = (cellVoltDifference >> 8);
	USART_Command_TX_Buffer[6] = (cellVoltDifference & 0xFF);
	USART_Command_TX_Buffer[7] = (averageCellVoltage >> 8);
	USART_Command_TX_Buffer[8] = (averageCellVoltage & 0xFF);
	USART_Command_TX_Buffer[9] 	= '+';
	USART_Command_TX_Buffer[10]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	/*Frame : 2, Sub frame : 12*/
	USART_Command_TX_Buffer[0]  = '+';
	USART_Command_TX_Buffer[1] = ((maxCellTemperature >= THERMAL_RUNAWAY_LEVEL_2_TEMP_THRSHLD) || thermalRunawayStatus || changeInTemperatureDetectionStatus || ((maxCellTemperature - minCellTemperature) >= (int16_t)THERMAL_RUNAWAY_FAULT_DELTA_TEMP_THR));
	USART_Command_TX_Buffer[2] = temp_60_Alarm_FaultStatus;
	USART_Command_TX_Buffer[3] = ((BQ_WriteBalanceFlagFromSubCommand >> 8) & 0xFF);
	USART_Command_TX_Buffer[4] = (BQ_WriteBalanceFlagFromSubCommand & 0xFF);
	USART_Command_TX_Buffer[5] = (uint8_t)SOC_ChargePercentage & 0xFF;
	USART_Command_TX_Buffer[6] = 100;		/*SOH is not implemented so default value is 100%*/
	USART_Command_TX_Buffer[7] = (BMS_CycleCount >> 0x8);
	USART_Command_TX_Buffer[8] = (BMS_CycleCount & 0xFF);
	USART_Command_TX_Buffer[9] 	= '+';
	USART_Command_TX_Buffer[10]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	/*Frame : 2, Sub frame : 13*/
	USART_Command_TX_Buffer[0]  = '+';
	USART_Command_TX_Buffer[1] = IgnitionKeyStatus;

	USART_Command_TX_Buffer[2] =  ((cellVoltageAndCurrent.CC2_Current > DISCHARGE_CURRENT_THRESHOLD ) && (cellVoltageAndCurrent.CC2_Current < CHARGE_CURRENT_THRESHOLD)) ?
						0x00 : ((cellVoltageAndCurrent.CC2_Current <= DISCHARGE_CURRENT_THRESHOLD ) ? 0x01 : 0x02);

	USART_Command_TX_Buffer[3] = BMS_PresentStateStatus.presentStateStatus;
	USART_Command_TX_Buffer[4] = chargeTerminationStatus;
	USART_Command_TX_Buffer[5] = BMS_PresentStateStatus.idleAfterChargeBalancingTimeoutStatus;
	USART_Command_TX_Buffer[6] = read_BQ_SleepStateStatus;
	USART_Command_TX_Buffer[7] = 0;
	USART_Command_TX_Buffer[8] = 0;
	USART_Command_TX_Buffer[9] 	= '+';
	USART_Command_TX_Buffer[10]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	/*Frame : 2, Sub frame : 14*/
	USART_Command_TX_Buffer[0]  = '+';
	USART_Command_TX_Buffer[1] = temperatureInCelsius.BQ_HDQ_Temp;
	USART_Command_TX_Buffer[2] = temperatureInCelsius.BQ_CFETOFF_Temp;
	USART_Command_TX_Buffer[3] = temperatureInCelsius.BQ_TS1_Temp;
	USART_Command_TX_Buffer[4] = temperatureInCelsius.controller_TS1_Temp;
	USART_Command_TX_Buffer[5] = temperatureInCelsius.controller_TS2_Temp;
	USART_Command_TX_Buffer[6] = temperatureInCelsius.controller_TS3_Temp;
	USART_Command_TX_Buffer[7] = temperatureInCelsius.BQ_InternalTemp;
	USART_Command_TX_Buffer[8] = temperatureInCelsius.BQ_TS3_Temp;
	USART_Command_TX_Buffer[9] 	= '+';
	USART_Command_TX_Buffer[10]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	/*Frame : 2, Sub frame : 15*/
	USART_Command_TX_Buffer[0]  = '+';
	USART_Command_TX_Buffer[1] = BQ_ReedBack_CHGFET_Status;
	USART_Command_TX_Buffer[2] = BQ_ReedBack_DSGFET_Status;
	USART_Command_TX_Buffer[3] = BQ_Faults.SafetyStatus;
	USART_Command_TX_Buffer[4] = BQ_Faults.PermanentFail;
	USART_Command_TX_Buffer[5] = ( (BQ_Faults.reverseCurrentFault << 7) | (BQ_Faults.UTF_Fault << 6) | (0 << 5) |  (BQ_Faults.UTD_Fault << 4) | (BQ_Faults.UTC_Fault << 3) | (BQ_Faults.OTINT_Fault << 2) | (BQ_Faults.OTF_Fault << 1) | BQ_Faults.OTD_Fault);
	USART_Command_TX_Buffer[6] = ((BQ_Faults.OTC_Fault << 7) | (BQ_Faults.SCD_Fault << 6) |  (BQ_Faults.OCD_Fault << 5) |  (BQ_Faults.OCC_Fault << 4) | (BQ_Faults.PUV_Fault << 3) | (BQ_Faults.POV_Fault << 2) | (BQ_Faults.CUV_Fault << 1) | BQ_Faults.COV_Fault);
	USART_Command_TX_Buffer[7] = 0;

	/*Beyond BQ cell voltage reading limit, the cell voltage is converted to negative as BQ cell voltage reading limit ranges from -0.2 V to 5.5 V*/
	cellDisconnectStatus = ((minCellVoltage < -5800) || (BQ_Faults.SOV_PF == 1)) ? 1 : 0;

	USART_Command_TX_Buffer[8] = ((BQ_Faults.OCDL_PF << 6) |  (BQ_Faults.SCDL_PF << 5) |  (cellDisconnectStatus << 4) | (BQ_Faults.SUV_PF << 3) | (BQ_Faults.SOV_PF << 2) | (BQ_Faults.DFETF_PF << 1) | BQ_Faults.CFETF_PF);
	USART_Command_TX_Buffer[9] 	= '+';
	USART_Command_TX_Buffer[10]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)11, HAL_MAX_DELAY);

	/*Frame : 2, Sub frame : 16*/
	USART_Command_TX_Buffer[0]  = '+';
	USART_Command_TX_Buffer[1] = *( (char *)( &BQ_AccumulatedChargeIntegralPart) + 3 );
	USART_Command_TX_Buffer[2] = *( (char *)( &BQ_AccumulatedChargeIntegralPart) + 2 );
	USART_Command_TX_Buffer[3] = *( (char *)( &BQ_AccumulatedChargeIntegralPart) + 1 );
	USART_Command_TX_Buffer[4] = *( (char *)( &BQ_AccumulatedChargeIntegralPart));
	USART_Command_TX_Buffer[5] = 0;
	USART_Command_TX_Buffer[6] = 0;
	USART_Command_TX_Buffer[7] = 0;
	USART_Command_TX_Buffer[8] = 0;
	USART_Command_TX_Buffer[9] 	= '+';
	USART_Command_TX_Buffer[10]  = checkSum((const uint8_t *)&USART_Command_TX_Buffer[1], 8);
	USART_Command_TX_Buffer[11] = '>';
	USART_Command_TX_Buffer[12] = '\r';
	USART_Command_TX_Buffer[13] = '\n';

	USART_TRANSMIT(&huart2, (uint8_t *)USART_Command_TX_Buffer, (uint16_t)14, HAL_MAX_DELAY);

    return 0;
}
