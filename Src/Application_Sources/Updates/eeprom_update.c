/*
 * eeprom_update.c
 *
 *  Created on: Jan 31, 2022
 *      Author: Admin
 */

#include "main.h"
#include "wec_std_library.h"

#include "eeprom_update.h"

#include "fault_and_recovery.h"
#include "status.h"
#include "board_defines.h"

#include "state_update.h"
#include "charge_termination_update.h"
#include "bq769xx_data_memory_config_update.h"

uint8_t CRC8(uint8_t *ptr, uint8_t len);

static uint8_t eepromWriteBuffer[256];
static uint64_t eepromReadBuffer[32];

/*read by @userCommandProcess, written by @userCommandProcess, @start_BMS*/
volatile Struct_EEPROM_User_Config_Data userConfig;

/*read by @powerRetartParameterUpdate and @userConfigChangeRequestUpdate
 *  , written by @userConfigChangeRequestUpdate and @powerRetartParameterUpdate*/
static Struct_EEPROM_User_Config_MetaData userConfigMetadata;

/*written by @BMS_SOC_Update, @runtimeParamterUpdate and read by @runtimeParamterUpdate, @userCommandProcess */
volatile Struct_EEPROM_Runtime_Parameter_Data EEPROM_RuntimeParameter;

static Struct_EEPROM_Runtime_Parameter_Metadata EEPROM_RuntimeParameterMetadata;

FLASH_EraseInitTypeDef flashEraseStruct =
{
		.Banks 		= FLASH_BANK_1,
		.NbPages 	= 1,
		.TypeErase 	= FLASH_TYPEERASE_PAGES
};
uint32_t PageError;

extern volatile Struct_Present_Active_Cells activeCells;
extern volatile Struct_Settings_Configuration configuration;

extern volatile int32_t BMS_Max_Ah_Capacity;
extern volatile Struct_Fault_Parameters COV_FaultConfig;
extern volatile Struct_Protection_COV prot_COV;

extern volatile Struct_Fault_Parameters CUV_FaultConfig;
extern volatile Struct_Protection_CUV prot_CUV;
extern volatile Struct_Protection_OCC prot_OCC;
extern volatile Struct_Power_Shutdown powerShutdown;
extern volatile Struct_Fault_Parameters CAN_CHG_CurrentlimitConfig;
extern volatile Struct_Fault_Parameters OCC_L1_FaultConfig;
extern volatile uint16_t CAN_chargerSetVolatge;
extern volatile Struct_Protection_OCD1 prot_OCD1;
extern volatile Struct_Protection_OCD3 prot_OCD3;

extern volatile Struct_Charge_Termination_Config chargeTerminationConfig;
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
extern volatile Struct_Cell_Balance_Status  cellBalanceStatus;

extern volatile Struct_Calibration_Current cali_Current;
extern volatile Struct_Calibration_VCellOffset cali_VCellOffset;
extern volatile uint16_t BMS_CycleCount;
extern volatile uint32_t cycleCount_PresentAccumulatedDischarge;

extern volatile Struct_Fault_Parameters POV_FaultConfig;
extern volatile Struct_Fault_Parameters PUV_FaultConfig;

extern volatile uint16_t BMS_RestartCounter;
extern volatile uint8_t cycleCount_EEPROM_UpdateStatus;

extern volatile uint32_t user_BMS_SerialNumber;
extern volatile uint16_t BMS_ConfigUpdateAccumulator;

static void updateUserConfigFrom_EEPROM(Struct_EEPROM_User_Config_Data *userConfig)
{
    HAL_FLASH_Unlock();
    FLASH_WaitForLastOperation(HAL_MAX_DELAY);

    /*Read @userConfig structure data from Emulated EEPROM*/
	for(int counter = 0; counter <= (sizeof(Struct_EEPROM_User_Config_Data) / EEEPROM_READ_SIZE); counter  ++)
	{
		eepromReadBuffer[counter] = *(uint64_t *)(EEEPROM_USER_CONFIG_SECTION_START + (EEEPROM_READ_SIZE * counter));
		FLASH_WaitForLastOperation(HAL_MAX_DELAY);
	}

	WEC_STD_Library_memcpy((uint8_t *)userConfig,  (uint8_t *)eepromReadBuffer, sizeof(Struct_EEPROM_User_Config_Data));
	WEC_STD_Library_memset(eepromReadBuffer, 0, sizeof(Struct_EEPROM_User_Config_Data));

	HAL_FLASH_Lock();
}

static void updateUserConfigMetadataFrom_EEPROM(Struct_EEPROM_User_Config_MetaData *userConfigMetadata)
{
    HAL_FLASH_Unlock();
    FLASH_WaitForLastOperation(HAL_MAX_DELAY);

    /*Read @Struct_EEPROM_User_Config_MetaData structure data from Emulated EEPROM*/
	for(int counter = 0; counter <= (sizeof(Struct_EEPROM_User_Config_MetaData) / EEEPROM_READ_SIZE); counter  ++)
	{
		eepromReadBuffer[counter] = *(uint64_t *)(EEEPROM_USER_CONFIG_META_DATA_SECTION_START + (EEEPROM_READ_SIZE * counter));
		FLASH_WaitForLastOperation(HAL_MAX_DELAY);
	}

	WEC_STD_Library_memcpy((uint8_t *)userConfigMetadata,  (uint8_t *)eepromReadBuffer, sizeof(Struct_EEPROM_User_Config_MetaData));
	WEC_STD_Library_memset(eepromReadBuffer, 0, sizeof(Struct_EEPROM_User_Config_MetaData));

	HAL_FLASH_Lock();
}

static void updateRuntimeParameterFrom_EEPROM(Struct_EEPROM_Runtime_Parameter_Data *EEPROM_RuntimeParameter)
{
    HAL_FLASH_Unlock();
    FLASH_WaitForLastOperation(HAL_MAX_DELAY);

    /*Read @Struct_EEPROM_Runtime_Parameter_Data structure data from Emulated EEPROM*/
	for(int counter = 0; counter <= (sizeof(Struct_EEPROM_Runtime_Parameter_Data) / EEEPROM_READ_SIZE); counter  ++)
	{
		eepromReadBuffer[counter] = *(uint64_t *)(EEEPROM_RUNTIME_PARAM_UPDATE_SECTION_START + (EEEPROM_READ_SIZE * counter));
		FLASH_WaitForLastOperation(HAL_MAX_DELAY);
	}

	WEC_STD_Library_memcpy((uint8_t *)EEPROM_RuntimeParameter,  (uint8_t *)eepromReadBuffer, sizeof(Struct_EEPROM_Runtime_Parameter_Data));
	WEC_STD_Library_memset(eepromReadBuffer, 0, sizeof(Struct_EEPROM_Runtime_Parameter_Data));

	HAL_FLASH_Lock();
}

static void updateRuntimeParameterMetaDataFrom_EEPROM(Struct_EEPROM_Runtime_Parameter_Metadata *EEPROM_RuntimeParameterMetadata)
{
    HAL_FLASH_Unlock();
    FLASH_WaitForLastOperation(HAL_MAX_DELAY);

    /*Read @Struct_EEPROM_Runtime_Parameter_Metadata structure data from Emulated EEPROM*/
	for(int counter = 0; counter <= (sizeof(Struct_EEPROM_Runtime_Parameter_Metadata) / EEEPROM_READ_SIZE); counter  ++)
	{
		eepromReadBuffer[counter] = *(uint64_t *)(EEEPROM_RUNTIME_PARAM_META_DATA_SECTION_START + (EEEPROM_READ_SIZE * counter));
		FLASH_WaitForLastOperation(HAL_MAX_DELAY);
	}

	WEC_STD_Library_memcpy((uint8_t *)EEPROM_RuntimeParameterMetadata,  (uint8_t *)eepromReadBuffer, sizeof(Struct_EEPROM_Runtime_Parameter_Metadata));
	WEC_STD_Library_memset(eepromReadBuffer, 0, sizeof(Struct_EEPROM_Runtime_Parameter_Metadata));

	HAL_FLASH_Lock();
}

static void updateUserConfigTo_EEPROM(Struct_EEPROM_User_Config_Data *userConfig)
{
    HAL_FLASH_Unlock();
    FLASH_WaitForLastOperation(HAL_MAX_DELAY);

    WEC_STD_Library_memcpy(eepromWriteBuffer, (uint8_t *)userConfig, sizeof(Struct_EEPROM_User_Config_Data));

	/*write @Struct_EEPROM_User_Config_Data structure data to Emulated EEPROM*/
 	for(uint8_t counter = 0; counter <= sizeof(Struct_EEPROM_User_Config_Data); counter += EEEPROM_WRITE_SIZE)
 	{
 	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, (uint32_t)(EEEPROM_USER_CONFIG_SECTION_START + counter), *(uint64_t *)((uint8_t *)eepromWriteBuffer + counter));
 	  FLASH_WaitForLastOperation(HAL_MAX_DELAY);
 	}

	HAL_FLASH_Lock();

	WEC_STD_Library_memset(eepromWriteBuffer, 0, sizeof(Struct_EEPROM_User_Config_Data));
}

static void updateUserConfigMetadataTo_EEPROM(Struct_EEPROM_User_Config_MetaData *userConfigMetadata)
{
    HAL_FLASH_Unlock();
    FLASH_WaitForLastOperation(HAL_MAX_DELAY);

    /*write @Struct_EEPROM_User_Config_MetaData structure data to Emulated EEPROM*/
	for(uint8_t counter = 0; counter <= sizeof(Struct_EEPROM_User_Config_MetaData); counter += EEEPROM_WRITE_SIZE)
	{
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, (uint32_t)(EEEPROM_USER_CONFIG_META_DATA_SECTION_START + counter), *(uint64_t *)((uint8_t *)userConfigMetadata + counter));
	  FLASH_WaitForLastOperation(HAL_MAX_DELAY);
	}

	HAL_FLASH_Lock();
}

static void updateRuntimeParameterTo_EEPROM(Struct_EEPROM_Runtime_Parameter_Data *EEPROM_RuntimeParameter)
{
    HAL_FLASH_Unlock();
    FLASH_WaitForLastOperation(HAL_MAX_DELAY);

    /*write @Struct_EEPROM_Runtime_Parameter_Data structure data to Emulated EEPROM*/
	for(uint8_t counter = 0; counter <= sizeof(Struct_EEPROM_Runtime_Parameter_Data); counter += EEEPROM_WRITE_SIZE)
	{
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, (uint32_t)(EEEPROM_RUNTIME_PARAM_UPDATE_SECTION_START + counter), *(uint64_t *)((uint8_t *)EEPROM_RuntimeParameter + counter));
	  FLASH_WaitForLastOperation(HAL_MAX_DELAY);
	}

	HAL_FLASH_Lock();
}

static void updateRuntimeParameterMetaDataTo_EEPROM(Struct_EEPROM_Runtime_Parameter_Metadata *EEPROM_RuntimeParameterMetadata)
{
    HAL_FLASH_Unlock();
    FLASH_WaitForLastOperation(HAL_MAX_DELAY);

    /*write @Struct_EEPROM_Runtime_Parameter_Metadata structure data to Emulated EEPROM*/
	for(uint8_t counter = 0; counter <= sizeof(Struct_EEPROM_Runtime_Parameter_Metadata); counter += EEEPROM_WRITE_SIZE)
	{
	  HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, (uint32_t)(EEEPROM_RUNTIME_PARAM_META_DATA_SECTION_START + counter), *(uint64_t *)((uint8_t *)EEPROM_RuntimeParameterMetadata + counter));
	  FLASH_WaitForLastOperation(HAL_MAX_DELAY);
	}

	HAL_FLASH_Lock();
}

static void erase_EEPROM_Page(uint8_t pageNumber)
{
	if((pageNumber != EEEPROM_SEC_1) && (pageNumber != EEEPROM_SEC_2))
	{
		return;
	}

	flashEraseStruct.Page = (uint32_t)(FLASH_PAGE_NB - pageNumber);	/*Select which page to Erase*/

    HAL_FLASH_Unlock();
    FLASH_WaitForLastOperation(HAL_MAX_DELAY);

    HAL_FLASHEx_Erase(&flashEraseStruct, &PageError);
    FLASH_WaitForLastOperation(HAL_MAX_DELAY);

    HAL_FLASH_Lock();
}

int16_t powerRestartParameterUpdate(Struct_EEPROM_Runtime_Parameter_Data *EEPROM_RuntimeParameter, Struct_EEPROM_User_Config_Data *userConfig)
{
	uint8_t temp_CRC8 = 0;

	updateRuntimeParameterFrom_EEPROM(EEPROM_RuntimeParameter);
	updateRuntimeParameterMetaDataFrom_EEPROM(&EEPROM_RuntimeParameterMetadata);

	/*Calculate CRC of @EEPROM_RuntimeParameter*/
	temp_CRC8 = CRC8((uint8_t *)EEPROM_RuntimeParameter, sizeof(Struct_EEPROM_Runtime_Parameter_Data));

	/*If Data integrity don't matched with EEPROM data or BMS gets start for the first time*/
	if(temp_CRC8 != EEPROM_RuntimeParameterMetadata.runtimeParameter_CRC8)
	{
		WEC_STD_Library_memset(EEPROM_RuntimeParameter, 0, sizeof(Struct_EEPROM_Runtime_Parameter_Data));
	}

	(EEPROM_RuntimeParameter->BMS_restartCount == 0xFFFFFFFF)? (EEPROM_RuntimeParameter->BMS_restartCount = 1): (EEPROM_RuntimeParameter->BMS_restartCount ++);

	/*Update the CRC of @EEPROM_RuntimeParameter*/
	EEPROM_RuntimeParameterMetadata.runtimeParameter_CRC8 = CRC8((uint8_t *)EEPROM_RuntimeParameter, sizeof(Struct_EEPROM_Runtime_Parameter_Data));

	erase_EEPROM_Page(EEEPROM_SEC_2);

	updateRuntimeParameterTo_EEPROM(EEPROM_RuntimeParameter);
	updateRuntimeParameterMetaDataTo_EEPROM(&EEPROM_RuntimeParameterMetadata);

	WEC_STD_Library_memset((uint8_t *)EEPROM_RuntimeParameter, 0, sizeof(Struct_EEPROM_Runtime_Parameter_Data));
	WEC_STD_Library_memset((uint8_t *)&EEPROM_RuntimeParameterMetadata, 0, sizeof(Struct_EEPROM_Runtime_Parameter_Metadata));

	updateRuntimeParameterFrom_EEPROM(EEPROM_RuntimeParameter);
	updateRuntimeParameterMetaDataFrom_EEPROM(&EEPROM_RuntimeParameterMetadata);

	/*Calculate CRC of @EEPROM_RuntimeParameter*/
	temp_CRC8 = CRC8((uint8_t *)EEPROM_RuntimeParameter, sizeof(Struct_EEPROM_Runtime_Parameter_Data));

	/*If Data integrity matched with EEPROM data update all related global symbols*/
	if(temp_CRC8 == EEPROM_RuntimeParameterMetadata.runtimeParameter_CRC8)
	{
		BMS_RestartCounter 	= EEPROM_RuntimeParameter->BMS_restartCount;
		BMS_CycleCount 		= EEPROM_RuntimeParameter->BMS_AccumulatedCycleCount;
	}
	else
	{
		/*Print error message*/

		/*Restart*/
		while(1)
		{
			;
		}
	}

	readUserConfigAndUpdateTo_BMS_Configuration(userConfig);

	return 0;
}

int16_t readUserConfigAndUpdateTo_BMS_Configuration(Struct_EEPROM_User_Config_Data *userConfig)
{
	uint8_t temp_CRC8_1 = 0, temp_CRC8_2 = 0;
	int16_t errorStatus = 0;

	updateUserConfigFrom_EEPROM(userConfig);
	updateUserConfigMetadataFrom_EEPROM(&userConfigMetadata);

	if(userConfigMetadata.userConfigUpdateStatus == 1)
	{
		/*Check data integrity*/
        eepromWriteBuffer[0]  = userConfigMetadata.userConfigUpdateStatus;
        eepromWriteBuffer[1]  = userConfigMetadata.userConfigData_CRC8;
        eepromWriteBuffer[2]  = (userConfigMetadata.userConfigUpdateAccumulator >> 8);
        eepromWriteBuffer[3]  = (userConfigMetadata.userConfigUpdateAccumulator & 0xFF);
        temp_CRC8_1           = CRC8(eepromWriteBuffer, 4);

        temp_CRC8_2 		  = CRC8((uint8_t *)userConfig, sizeof(Struct_EEPROM_User_Config_Data));

        if((temp_CRC8_1 == userConfigMetadata.userConfigMetadata_CRC8) && (temp_CRC8_2 == userConfigMetadata.userConfigData_CRC8))
        {
        	/*Finally update all data to global symbols of BMS*/

            activeCells.totalNumberOfCellsUsed  = userConfig->numberOfCell;

            for(uint8_t counter = 0; counter < activeCells.maxCellCapacity; counter++)
            {
                if(counter < (activeCells.totalNumberOfCellsUsed - 1))
                {
                    activeCells.activeCells |= (1 << counter);
                }
                else if(counter < (activeCells.maxCellCapacity - 1))
                {
                    activeCells.activeCells &= ~(1 << counter);
                }
                else if(counter == (activeCells.maxCellCapacity - 1))
                {
                    activeCells.activeCells |= (1 << counter);
                }
            }

            configuration.vCell_Mode 			= activeCells.activeCells;

            BMS_Max_Ah_Capacity                 = (userConfig->bms_Ah_Capacity * 10);
            COV_FaultConfig.faultThreshold      = userConfig->COV_Threshold ; /*Dependency: @prot_COV*/
            prot_COV.threshold					= ( (int)(((float)COV_FaultConfig.faultThreshold + 20/*Constant Offset*/) / 50.6/*AFE specific multiplication factor*/) + 1  );
            /*every single loop speed is at least 512mSec, convert loop count to loop speed */
            COV_FaultConfig.faultTriggerDelay   = (userConfig->COV_TriggerDelay * CORE_RUN_MODE_LOOP_SPEED);	/*Dependency: @POV_FaultConfig.faultTriggerDelay*/
            COV_FaultConfig.recoveryThreshold_1 = userConfig->COV_RecoveryThreshold;
            COV_FaultConfig.recoveryThreshold_2 = userConfig->COV_RecoveryThreshold;

            COV_FaultConfig.recoveryDelay_1     = userConfig->COV_RecoveryDelay * 1000;
            COV_FaultConfig.recoveryDelay_2     = userConfig->COV_RecoveryDelay * 1000;
            CUV_FaultConfig.faultThreshold      = userConfig->CUV_Threshold;
            prot_CUV.threshold					= ((CUV_FaultConfig.faultThreshold / 50.6) - 2);
            /*every single loop speed is at least 512mSec, convert loop count to loop speed */
            CUV_FaultConfig.faultTriggerDelay   = (userConfig->CUV_TriggerDelay * CORE_RUN_MODE_LOOP_SPEED);	/*Dependency: @PUV_FaultConfig.faultTriggerDelay*/
            CUV_FaultConfig.recoveryThreshold_1 = userConfig->CUV_RecoveryThreshold;
            CUV_FaultConfig.recoveryThreshold_2 = userConfig->CUV_RecoveryThreshold;

            powerShutdown.shutdownCellVoltage 	= userConfig->cellDeepDischargeThreshold;
#if 0
            CAN_CHG_CurrentlimitConfig.faultThreshold = userConfig->chargerCurrentLimitMaxCellThreshold;
            CAN_CHG_CurrentlimitConfig.recoveryThreshold_1 = (CAN_CHG_CurrentlimitConfig.faultThreshold - 15);
            OCC_L1_FaultConfig.faultTriggerDelay = (userConfig->chargeOverCurrentTriggerDelayLevel_1 * CORE_RUN_MODE_LOOP_SPEED);
#endif

            chargeTerminationConfig.minCellThreshold = userConfig->chargeTerminationMinCellThreshold;

            chargeTerminationConfig.ChargeCurrentTaperingThershold
                                                = userConfig->chargeTerminationCurrent;
            OTC_Config.faultThreshold           = userConfig->OTC_Threshold;
            OTC_Config.recoveryThreshold_1      = userConfig->OTC_RecoveryThreshold;
            OTC_Config.recoveryThreshold_2      = userConfig->OTC_RecoveryThreshold;
            OTC_Config.faultTriggerDelay        = (userConfig->OTC_TriggerDelay * 1000);
            OTD_Config.faultThreshold           = userConfig->OTD_Threshold;
            OTD_Config.recoveryThreshold_1      = userConfig->OTD_RecoveryThreshold;
            OTD_Config.recoveryThreshold_2      = userConfig->OTD_RecoveryThreshold;
            OTD_Config.faultTriggerDelay        = (userConfig->OTD_TriggerDelay * 1000);

            OTF_Config.faultThreshold           = userConfig->OTM_Threshold ;
            OTF_Config.recoveryThreshold_1      = userConfig->OTM_RecoveryThreshold;
            OTF_Config.recoveryThreshold_2      = userConfig->OTM_RecoveryThreshold;
            OTF_Config.faultTriggerDelay        = (userConfig->OTM_TriggerDelay * 1000);
            UTC_Config.faultThreshold           = userConfig->UTC_Threshold;
            UTC_Config.recoveryThreshold_1      = userConfig->UTC_RecoveryThreshold;
            UTC_Config.recoveryThreshold_2      = userConfig->UTC_RecoveryThreshold;
            UTC_Config.faultTriggerDelay        = (userConfig->UTC_TriggerDelay * 1000);
#if 0
            CAN_chargerSetVolatge				= userConfig->CAN_BasedChargerSetVoltage;
#endif
            UTD_Config.faultThreshold           = userConfig->UTD_Threshold ;
            UTD_Config.recoveryThreshold_1      = userConfig->UTD_RecoveryThreshold;
            UTD_Config.recoveryThreshold_2      = userConfig->UTD_RecoveryThreshold;
            UTD_Config.faultTriggerDelay        = (userConfig->UTD_TriggerDelay * 1000);
            prot_Recovery.time                  = userConfig->faultRecoveryDelay;
            permanentFail_SOV.threshold         = userConfig->SOV_Threshold;
            permanentFail_SUV.threshold         = userConfig->SUV_Threshold;

            OTC_Config.recoveryDelay_1          = prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            OTC_Config.recoveryDelay_2          = prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            OTD_Config.recoveryDelay_1          = prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            OTD_Config.recoveryDelay_2          = prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            OTF_Config.recoveryDelay_1          = prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            OTF_Config.recoveryDelay_2          = prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            UTC_Config.recoveryDelay_1          = prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            UTC_Config.recoveryDelay_2          = prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            UTD_Config.recoveryDelay_1          = prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            UTD_Config.recoveryDelay_2          = prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            POV_FaultConfig.recoveryDelay_1		= prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            POV_FaultConfig.recoveryDelay_2		= prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            PUV_FaultConfig.recoveryDelay_1		= prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            PUV_FaultConfig.recoveryDelay_2		= prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            CUV_FaultConfig.recoveryDelay_1		= prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            CUV_FaultConfig.recoveryDelay_2		= prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            OCC_L1_FaultConfig.recoveryDelay_1	= prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/
            OCC_L1_FaultConfig.recoveryDelay_2	= prot_Recovery.time * 1000;       /*dependency on: @prot_Recovery.time*/

            EEPROM_ChargeCellBalanceConfig.maxVoltThreshold  = userConfig->charge_CB_maxVoltThreshold;
            EEPROM_ChargeCellBalanceConfig.minVoltThreshold  = userConfig->charge_CB_minVoltThreshold;
            EEPROM_ChargeCellBalanceConfig.startDelta        = userConfig->charge_CB_startDelta;
            EEPROM_ChargeCellBalanceConfig.stopDelta         = userConfig->charge_CB_stopDelta;
            EEPROM_ChargeCellBalanceConfig.balancingON_Time  = (userConfig->charge_CB_balancingON_Time * 1000);
            EEPROM_ChargeCellBalanceConfig.balancingOFF_Time = (userConfig->charge_CB_balancingOFF_Time * 1000);

            EEPROM_RelaxCellBalanceConfig.maxVoltThreshold   = userConfig->relax_CB_maxVoltThreshold;
            EEPROM_RelaxCellBalanceConfig.minVoltThreshold   = userConfig->relax_CB_minVoltThreshold;
            EEPROM_RelaxCellBalanceConfig.startDelta         = userConfig->relax_CB_startDelta;
            EEPROM_RelaxCellBalanceConfig.stopDelta          = userConfig->relax_CB_stopDelta;
            EEPROM_RelaxCellBalanceConfig.balancingON_Time   = (userConfig->relax_CB_balancingON_Time * 1000);
            EEPROM_RelaxCellBalanceConfig.balancingOFF_Time  = (userConfig->relax_CB_balancingOFF_Time * 1000);

            /*Clear all present cell balance accumulator and status as configuration is updated , BMS should start cell balance with new parameter*/
            WEC_STD_Library_memset((void *)cellBalanceStatus.balanceFlag, 0, sizeof(cellBalanceStatus.balanceFlag));
            cellBalanceStatus.balanceOFF_PeriodFlag = 0;
            cellBalanceStatus.balanceON_PeriodFlag = 0;
            cellBalanceStatus.cellBalanceActiveFlag = 0;
            cellBalanceStatus.dutyCycleCurrentValue = 0;

            /*change balancing config*/
            if( BMS_PresentStateStatus.presentStateStatus == CHARGE_STATE )
            {
                cellBalanceConfig.maxVoltThreshold 	= EEPROM_ChargeCellBalanceConfig.maxVoltThreshold;
                cellBalanceConfig.balancingON_Time 	= EEPROM_ChargeCellBalanceConfig.balancingON_Time;
                cellBalanceConfig.balancingOFF_Time	= EEPROM_ChargeCellBalanceConfig.balancingOFF_Time;
                cellBalanceConfig.startDelta		= EEPROM_ChargeCellBalanceConfig.startDelta;
                cellBalanceConfig.stopDelta			= EEPROM_ChargeCellBalanceConfig.stopDelta;
            }
            /*After charge termination condition*/
            else if(BMS_PresentStateStatus.presentStateStatus == IDLE_AFTER_CHG_STATE)
            {
                cellBalanceConfig.maxVoltThreshold 	= EEPROM_RelaxCellBalanceConfig.maxVoltThreshold;
                cellBalanceConfig.balancingON_Time 	= EEPROM_RelaxCellBalanceConfig.balancingON_Time;
                cellBalanceConfig.balancingOFF_Time	= EEPROM_RelaxCellBalanceConfig.balancingOFF_Time;
                cellBalanceConfig.startDelta		= EEPROM_RelaxCellBalanceConfig.startDelta;
                cellBalanceConfig.stopDelta			= EEPROM_RelaxCellBalanceConfig.stopDelta;
            }

            BMS_PresentStateConfig.chargeToIdleStateTimeoutDelay
                                                = userConfig->chargeToIdleTimeout * (1000 * 60);
            BMS_PresentStateConfig.idleAfterChargeToIdleBasedOnTimeDelay
                                                = userConfig->idleafterChargeToIdleTimeout * (1000 *60);
            BMS_PresentStateConfig.idleAfterChargeToIdleBasedOnVoltThreshold
                                                = userConfig->idleAfterChargeToidleVoltageSwitch;
            BMS_PresentStateConfig.idleAfterChargeCellBalance_OFF_TimeoutDelay
                                                = userConfig->idleAfterChargebalancingTimeout * (1000 *60);

            cali_Current.CC_gain                = (float)userConfig->currentgain / 1000000;
            cali_Current.capacityGain           = cali_Current.CC_gain * 298261.6178;   /*dependency on: @currentgain*/
            cali_VCellOffset.VCellOffset        = userConfig->cellVoltageOffset;

            POV_FaultConfig.faultThreshold 		= userConfig->POV_Threshold * 10;
            POV_FaultConfig.recoveryThreshold_1	= userConfig->POV_RecoveryThreshold * 10;
            POV_FaultConfig.recoveryThreshold_2	= userConfig->POV_RecoveryThreshold * 10;
            POV_FaultConfig.faultTriggerDelay	= COV_FaultConfig.faultTriggerDelay;
            PUV_FaultConfig.faultThreshold 		= userConfig->PUV_Threshold * 10;
            PUV_FaultConfig.recoveryThreshold_1	= userConfig->PUV_RecoveryThreshold * 10;
            PUV_FaultConfig.recoveryThreshold_2	= userConfig->PUV_RecoveryThreshold * 10;
            PUV_FaultConfig.faultTriggerDelay	= CUV_FaultConfig.faultTriggerDelay;

            user_BMS_SerialNumber 				= userConfig->BMS_SerialNumber;
            BMS_ConfigUpdateAccumulator 		= userConfigMetadata.userConfigUpdateAccumulator;

            prot_OCD3.threshold                 = (-(userConfig->OCD_1_Threshold * 1000) / BMS_USER_AMP);
            prot_OCD3.delay                     = userConfig->OCD_1_TriggerDelay;
            prot_OCD1.threshold                 = (userConfig->OCD_2_Threshold / (BMS_SENS_RESISTOR_VALUE * 2) );
            prot_OCC.threshold					= (userConfig->chargeOverCurrent / (2/*unit of 2mVolt*/ * BMS_SENS_RESISTOR_VALUE));
#if 0
            OCC_L1_FaultConfig.faultThreshold	= (userConfig->chargeOverCurrentThresholdLevel_1 * 1000);
#endif
        	errorStatus = 0;
        }
        else
        {
        	erase_EEPROM_Page(EEEPROM_SEC_1);
        	errorStatus = -1;
        }
	}

	return errorStatus;
}

int16_t userConfigChangeRequestUpdate(Struct_EEPROM_Runtime_Parameter_Data *EEPROM_RuntimeParameter, Struct_EEPROM_User_Config_Data *userConfig)
{

	updateUserConfigMetadataFrom_EEPROM(&userConfigMetadata);

	(userConfigMetadata.userConfigUpdateStatus == 1) ?
			(userConfigMetadata.userConfigUpdateAccumulator++) : ((userConfigMetadata.userConfigUpdateAccumulator = 1), (userConfigMetadata.userConfigUpdateStatus = 1));

	/*Update CRC for both @userConfigData_CRC8 and @userConfigMetadata_CRC8*/
	userConfigMetadata.userConfigData_CRC8 = CRC8((uint8_t *)userConfig, sizeof(Struct_EEPROM_User_Config_Data));

    eepromWriteBuffer[0]  = userConfigMetadata.userConfigUpdateStatus;
    eepromWriteBuffer[1]  = userConfigMetadata.userConfigData_CRC8;
    eepromWriteBuffer[2]  = (userConfigMetadata.userConfigUpdateAccumulator >> 8);
    eepromWriteBuffer[3]  = (userConfigMetadata.userConfigUpdateAccumulator & 0xFF);

    userConfigMetadata.userConfigMetadata_CRC8 = CRC8(eepromWriteBuffer, 4);

    /*update cycle count start*/
    BMS_CycleCount += userConfig->cycleCountOffset;
    EEPROM_RuntimeParameter->BMS_AccumulatedCycleCount = BMS_CycleCount;
    EEPROM_RuntimeParameter->BMS_restartCount = BMS_RestartCounter;

	/*Update the CRC of @EEPROM_RuntimeParameter*/
	EEPROM_RuntimeParameterMetadata.runtimeParameter_CRC8 = CRC8((uint8_t *)EEPROM_RuntimeParameter, sizeof(Struct_EEPROM_Runtime_Parameter_Data));

    erase_EEPROM_Page(EEEPROM_SEC_2);

	updateRuntimeParameterTo_EEPROM(EEPROM_RuntimeParameter);
	updateRuntimeParameterMetaDataTo_EEPROM(&EEPROM_RuntimeParameterMetadata);
    /*update cycle count end*/

    erase_EEPROM_Page(EEEPROM_SEC_1);

    updateUserConfigTo_EEPROM(userConfig);
    updateUserConfigMetadataTo_EEPROM(&userConfigMetadata);

    WEC_STD_Library_memset((uint8_t *)userConfig, 0, sizeof(Struct_EEPROM_User_Config_Data));
    WEC_STD_Library_memset((uint8_t *)&userConfigMetadata, 0, sizeof(Struct_EEPROM_User_Config_MetaData));

    return readUserConfigAndUpdateTo_BMS_Configuration(userConfig);
}

int16_t runtimeParamterUpdate(Struct_EEPROM_Runtime_Parameter_Data *EEPROM_RuntimeParameter)
{
	uint8_t temp_CRC8 = 0;

	EEPROM_RuntimeParameter->BMS_restartCount = BMS_RestartCounter;
	EEPROM_RuntimeParameter->BMS_AccumulatedCycleCount = BMS_CycleCount;

	/*Update the CRC of @EEPROM_RuntimeParameter*/
	EEPROM_RuntimeParameterMetadata.runtimeParameter_CRC8 = CRC8((uint8_t *)EEPROM_RuntimeParameter, sizeof(Struct_EEPROM_Runtime_Parameter_Data));

	erase_EEPROM_Page(EEEPROM_SEC_2);

	updateRuntimeParameterTo_EEPROM(EEPROM_RuntimeParameter);
	updateRuntimeParameterMetaDataTo_EEPROM(&EEPROM_RuntimeParameterMetadata);

	WEC_STD_Library_memset((uint8_t *)EEPROM_RuntimeParameter, 0, sizeof(Struct_EEPROM_Runtime_Parameter_Data));
	WEC_STD_Library_memset((uint8_t *)&EEPROM_RuntimeParameterMetadata, 0, sizeof(Struct_EEPROM_Runtime_Parameter_Metadata));

	updateRuntimeParameterFrom_EEPROM(EEPROM_RuntimeParameter);
	updateRuntimeParameterMetaDataFrom_EEPROM(&EEPROM_RuntimeParameterMetadata);

	/*Calculate CRC of @EEPROM_RuntimeParameter*/
	temp_CRC8 = CRC8((uint8_t *)EEPROM_RuntimeParameter, sizeof(Struct_EEPROM_Runtime_Parameter_Data));

	/*If Data integrity matched with EEPROM data update all related global symbols*/
	if(temp_CRC8 == EEPROM_RuntimeParameterMetadata.runtimeParameter_CRC8)
	{
		return 0;
	}
	else
	{
		erase_EEPROM_Page(EEEPROM_SEC_2);
		return -1;
	}
}

