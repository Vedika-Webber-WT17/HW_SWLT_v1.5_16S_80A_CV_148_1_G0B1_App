/*
 * eeprom_update.h
 *
 *  Created on: Jan 31, 2022
 *      Author: Admin
 */

#ifndef INC_APPLICATION_HEADERS_UPDATES_EEPROM_UPDATE_H_
#define INC_APPLICATION_HEADERS_UPDATES_EEPROM_UPDATE_H_

#include <stdint.h>

/*EEEPROM: Emulated electronically erasable programmable read-only memory*/

#define EEEPROM_END_ADDRESS       					0x0801FFFFU
#define EEEPROM_START_ADDRESS     					0x0801F000U		//0x0801F800U
#define EEEPROM_TOTAL_SIZE        					4096U           /*BYTE*/

#define EEEPROM_PAGE_SIZE         					2048U           /*BYTE*/
#define EEEPROM_NUMBER_OF_PAGES						2U				/*NUMBER*/
#define EEEPROM_WRITE_SIZE							8				/*BYTE*/
#define EEEPROM_READ_SIZE							8				/*BYTE*/

#define EEEPROM_SOFTWARE_SUB_PAGE_SIZE				64				/*BYTE*/	/*To make compatible with ATSAML1x(0/1) controller*/

/*EEPROM
 * Section 1(Page 1) : It holds User Configuration, Configuration status and CRC.
 * Section 2(Page 2) : It holds Runtime BMS parameter updates, runtime parameter status and CRC
 */

#define EEEPROM_SEC_1								1
#define EEEPROM_SEC_2								2

/*EEPROM Section 1 start*/
#define EEEPROM_SEC_1_END							(EEEPROM_END_ADDRESS)
#define EEEPROM_SEC_1_START							0x0801F800U

#define EEEPROM_USER_CONFIG_SECTION_START     		(EEEPROM_SEC_1_START)    /*512 byte*/
#define EEEPROM_USER_CONFIG_SECTION_END       		(EEEPROM_USER_CONFIG_SECTION_START + (8 * EEEPROM_SOFTWARE_SUB_PAGE_SIZE) - 1)

#define EEEPROM_USER_CONFIG_META_DATA_SECTION_START	(EEEPROM_SEC_1_START + (EEEPROM_SOFTWARE_SUB_PAGE_SIZE * 9)) /*64 byte*/
#define EEEPROM_USER_CONFIG_META_DATA_SECTION_END	(EEEPROM_USER_CONFIG_META_DATA_SECTION_START + (EEEPROM_SOFTWARE_SUB_PAGE_SIZE * 1) - 1)

/*EEPROM Section 1 end*/

/*EEPROM Section 2 start*/
#define EEEPROM_SEC_2_END							(EEEPROM_SEC_1_START - 1)
#define EEEPROM_SEC_2_START							(EEEPROM_START_ADDRESS)

#define EEEPROM_RUNTIME_PARAM_UPDATE_SECTION_START	(EEEPROM_SEC_2_START) /*192 byte*/
#define EEEPROM_RUNTIME_PARAM_UPDATE_SECTION_END	(EEEPROM_RUNTIME_PARAM_UPDATE_SECTION_START + (EEEPROM_SOFTWARE_SUB_PAGE_SIZE * 3) - 1)

#define EEEPROM_RUNTIME_PARAM_META_DATA_SECTION_START	(EEEPROM_SEC_2_START + (EEEPROM_SOFTWARE_SUB_PAGE_SIZE * 4)) /*64 byte*/
#define EEEPROM_RUNTIME_PARAM_META_DATA_SECTION_END		(EEEPROM_RUNTIME_PARAM_META_DATA_SECTION_START + (EEEPROM_SOFTWARE_SUB_PAGE_SIZE * 1) - 1)
/*EEPROM Section 2 end*/


//#define EMULATED_EEPROM_FAULT_RING_BUFFER_START       	0x0801F8A0U   /*1216 byte*/
//#define EMULATED_EEPROM_FAULT_RING_BUFFER_END         	0x0801FD60U


 typedef struct
 {
	uint8_t numberOfCell;          		/*Dependency : @activeCells.activeCells*/
	int32_t bms_Ah_Capacity;
	int16_t COV_Threshold ;
	int8_t  COV_TriggerDelay;				/*Dependency : @POV_TriggerDelay*/
	int16_t COV_RecoveryThreshold;			/*Dependencies : @COV_FaultConfig.recoveryThreshold_1 and @COV_FaultConfig.recoveryThreshold_2*/

	int16_t COV_RecoveryDelay;
	int16_t CUV_Threshold;					/*Dependency : @PUV_TriggerDelay*/
	int8_t  CUV_TriggerDelay;
	int16_t CUV_RecoveryThreshold;			/*Dependencies : @CUV_FaultConfig.recoveryThreshold_1 and @CUV_FaultConfig.recoveryThreshold_2*/

	int16_t cellDeepDischargeThreshold;	/*power shutdown*/
	int16_t chargeTerminationMinCellThreshold;

	int32_t chargeTerminationCurrent;
	int8_t  OTC_Threshold;
	int8_t  OTC_RecoveryThreshold;
	int16_t OTC_TriggerDelay;
	int8_t  OTD_Threshold;
	int8_t  OTD_RecoveryThreshold;
	int16_t OTD_TriggerDelay;

	int8_t  OTM_Threshold;
	int8_t  OTM_RecoveryThreshold;
	int16_t OTM_TriggerDelay;
	int8_t  UTC_Threshold;
	int8_t  UTC_RecoveryThreshold;
	int16_t UTC_TriggerDelay;

	int8_t  UTD_Threshold ;
	int8_t  UTD_RecoveryThreshold;
	int16_t UTD_TriggerDelay;
	int16_t faultRecoveryDelay;    	/*Dependencies : @OTC_Config.recoveryDelay_1, @OTC_Config.recoveryDelay_2, @OTD_Config.recoveryDelay_1,
									 *  @OTD_Config.recoveryDelay_2, @OTF_Config.recoveryDelay_1, @OTF_Config.recoveryDelay_2, @UTC_Config.recoveryDelay_1,
									 @UTC_Config.recoveryDelay_2, @UTD_Config.recoveryDelay_1, @UTD_Config.recoveryDelay_2*/
	int16_t SOV_Threshold;
	int16_t SUV_Threshold;

	int16_t charge_CB_maxVoltThreshold;	/*dependency : @cellBalanceConfig*/
	int16_t charge_CB_minVoltThreshold;	/*dependency : @cellBalanceConfig*/
	int8_t  charge_CB_startDelta;		/*dependency : @cellBalanceConfig*/
	int8_t  charge_CB_stopDelta;		/*dependency : @cellBalanceConfig*/
	int8_t  charge_CB_balancingON_Time; /*dependency : @cellBalanceConfig*/
	int8_t  charge_CB_balancingOFF_Time;/*dependency : @cellBalanceConfig*/

	int16_t relax_CB_maxVoltThreshold;	/*dependency : @cellBalanceConfig*/
	int16_t relax_CB_minVoltThreshold;	/*dependency : @cellBalanceConfig*/
	int8_t relax_CB_startDelta;			/*dependency : @cellBalanceConfig*/
	int8_t relax_CB_stopDelta;			/*dependency : @cellBalanceConfig*/
	int8_t relax_CB_balancingON_Time;   /*dependency : @cellBalanceConfig*/
	int8_t relax_CB_balancingOFF_Time;  /*dependency : @cellBalanceConfig*/

	int32_t chargeToIdleTimeout;
	int32_t idleafterChargeToIdleTimeout;
	int16_t idleAfterChargeToidleVoltageSwitch;
	int32_t idleAfterChargebalancingTimeout;

	uint32_t currentgain;      			/*dependency : @cali_Current.capacityGain*/
	int8_t cellVoltageOffset;
	int16_t cycleCountOffset;

	int32_t POV_Threshold;
	int32_t POV_RecoveryThreshold;

	int32_t PUV_Threshold;
	int32_t PUV_RecoveryThreshold;

	uint32_t BMS_SerialNumber;
	uint16_t BMS_ConfigUpdateCount;	/*Read Only parameter*/
	uint16_t BMS_SoftwareVersion;	/*Read Only parameter*/

	uint16_t OCD_1_Threshold;
	uint8_t OCD_1_TriggerDelay;
	uint16_t OCD_2_Threshold;
	uint16_t chargeOverCurrent;

	int16_t chargerCurrentLimitMaxCellThreshold;
	uint8_t chargeOverCurrentTriggerDelayLevel_1;
	uint8_t chargeOverCurrentThresholdLevel_1;
	uint16_t CAN_BasedChargerSetVoltage;

 }Struct_EEPROM_User_Config_Data;

 typedef struct
 {
	uint8_t userConfigData_CRC8;
	uint8_t userConfigUpdateStatus;    /*255: means config is not updated, 1: means config is updated*/
	uint16_t userConfigUpdateAccumulator;
	uint8_t userConfigMetadata_CRC8;

 } Struct_EEPROM_User_Config_MetaData;

 typedef struct
 {
	uint32_t BMS_AccumulatedCycleCount;
	uint32_t BMS_restartCount;

 } Struct_EEPROM_Runtime_Parameter_Data;

 typedef struct
 {
	 uint8_t runtimeParameter_CRC8;

 } Struct_EEPROM_Runtime_Parameter_Metadata;


int16_t powerRestartParameterUpdate(Struct_EEPROM_Runtime_Parameter_Data *, Struct_EEPROM_User_Config_Data *);

int16_t userConfigChangeRequestUpdate(Struct_EEPROM_Runtime_Parameter_Data *EEPROM_RuntimeParameter, Struct_EEPROM_User_Config_Data *userConfig);

int16_t readUserConfigAndUpdateTo_BMS_Configuration(Struct_EEPROM_User_Config_Data *);

int16_t runtimeParamterUpdate(Struct_EEPROM_Runtime_Parameter_Data *);

#endif /* INC_APPLICATION_HEADERS_UPDATES_EEPROM_UPDATE_H_ */
