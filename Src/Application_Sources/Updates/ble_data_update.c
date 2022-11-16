/*
 * ble_data_update.c
 *
 *  Created on: 07-Apr-2022
 *      Author: Admin
 */
#if 0
#include "main.h"
#include "bms_config.h"
#include "fault_and_recovery.h"

#include "state_update.h"
#include "cellbalancing_update.h"
#include "bq769xx_temperature_sensor_update.h"
#include "charge_termination_update.h"

uint8_t checkSum(const uint8_t *, uint8_t);

extern UART_HandleTypeDef huart2;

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
extern volatile uint8_t read_BQ_SleepStateStatus;
extern volatile uint8_t BQ_ReedBack_CHGFET_Status, BQ_ReedBack_DSGFET_Status;

extern volatile uint8_t cellDisconnectStatus;

static uint8_t BLE_DataFrame[17];


int16_t BLE_FrameTransfer(void)
{
	BLE_DataFrame[0]    = USER_COMMAND_START_BYTE;
	BLE_DataFrame[1]    = 20;	/*BLE address*/
	BLE_DataFrame[2]    = USER_COMMAND_BMS_ADDRESS;
	BLE_DataFrame[3]    = 10;

	BLE_DataFrame[14]    = USER_COMMAND_END_BYTE_2;
	BLE_DataFrame[15]    = USER_COMMAND_END_BYTE_1;
	BLE_DataFrame[16]    = USER_COMMAND_END_BYTE_0;

    /*1st serial frame transmit section start*/
	BLE_DataFrame[4] = 1;
	BLE_DataFrame[5] = user_BMS_SerialNumber & 0xff;
	BLE_DataFrame[6] = (user_BMS_SerialNumber >> 8) & 0xff;
	BLE_DataFrame[7] = (user_BMS_SerialNumber >> 16) & 0xff;
	BLE_DataFrame[8] = (user_BMS_SerialNumber >> 24) & 0xff;
	BLE_DataFrame[9] = BMS_ConfigUpdateAccumulator & 0xff;
	BLE_DataFrame[10] = (BMS_ConfigUpdateAccumulator >> 8) & 0xff;
	BLE_DataFrame[11] = BMS_SOFTWARE_UPDATE & 0xff;
	BLE_DataFrame[12] = (BMS_SOFTWARE_UPDATE >> 8) & 0xff;

	BLE_DataFrame[13]  = checkSum((const uint8_t *)&BLE_DataFrame[5], 8);

    USART_TRANSMIT(&huart2, (uint8_t *)BLE_DataFrame, (uint16_t)sizeof(BLE_DataFrame), HAL_MAX_DELAY);
    delay(999);

    /*2nd serial frame transmit section start*/
	BLE_DataFrame[4] = 2;
	BLE_DataFrame[5] = BMS_RestartCounter & 0xff;
	BLE_DataFrame[6] = (BMS_RestartCounter >> 8) & 0xff;
	BLE_DataFrame[7] = (RTC_TimeAccumulator >> 0) & 0xff;
	BLE_DataFrame[8] = (RTC_TimeAccumulator >> 8) & 0xff;
	BLE_DataFrame[9] = (RTC_TimeAccumulator >> 16) & 0xff;
	BLE_DataFrame[10] = (RTC_TimeAccumulator >> 24) & 0xff;
	BLE_DataFrame[11] = 0;
	BLE_DataFrame[12] = 0;

	BLE_DataFrame[13]  = checkSum((const uint8_t *)&BLE_DataFrame[5], 8);

    USART_TRANSMIT(&huart2, (uint8_t *)BLE_DataFrame, (uint16_t)sizeof(BLE_DataFrame), HAL_MAX_DELAY);
    delay(999);

    /*3nd serial frame transmit section start*/
	BLE_DataFrame[4] = 3;
	BLE_DataFrame[5] = controllerAccumulatedCharge & 0xff;
	BLE_DataFrame[6] = (controllerAccumulatedCharge >> 8) & 0xff;
	BLE_DataFrame[7] = (controllerAccumulatedCharge >> 16) & 0xff;
	BLE_DataFrame[8] = (controllerAccumulatedCharge >> 24) & 0xff;
	BLE_DataFrame[9] = 0;
	BLE_DataFrame[10] = 0;
	BLE_DataFrame[11] = 0;
	BLE_DataFrame[12] = 0;

	BLE_DataFrame[13]  = checkSum((const uint8_t *)&BLE_DataFrame[5], 8);

    USART_TRANSMIT(&huart2, (uint8_t *)BLE_DataFrame, (uint16_t)sizeof(BLE_DataFrame), HAL_MAX_DELAY);
    delay(999);

    /*4th serial frame transmit section start*/
	BLE_DataFrame[4] = 4;
	BLE_DataFrame[5] = cellVoltageAndCurrent.cellVoltage[0] & 0xff;
	BLE_DataFrame[6] = (cellVoltageAndCurrent.cellVoltage[0] >> 8) & 0xff;
	BLE_DataFrame[7] = cellVoltageAndCurrent.cellVoltage[1] & 0xff;
	BLE_DataFrame[8] = (cellVoltageAndCurrent.cellVoltage[1] >> 8) & 0xff;
	BLE_DataFrame[9] = cellVoltageAndCurrent.cellVoltage[2] & 0xff;
	BLE_DataFrame[10] = (cellVoltageAndCurrent.cellVoltage[2] >> 8) & 0xff;
	BLE_DataFrame[11] = cellVoltageAndCurrent.cellVoltage[3] & 0xff;
	BLE_DataFrame[12] = (cellVoltageAndCurrent.cellVoltage[3] >> 8) & 0xff;

	BLE_DataFrame[13]  = checkSum((const uint8_t *)&BLE_DataFrame[5], 8);

    USART_TRANSMIT(&huart2, (uint8_t *)BLE_DataFrame, (uint16_t)sizeof(BLE_DataFrame), HAL_MAX_DELAY);
    delay(999);

    /*5th serial frame transmit section start*/
	BLE_DataFrame[4] = 5;
	BLE_DataFrame[5] = cellVoltageAndCurrent.cellVoltage[4] & 0xff;
	BLE_DataFrame[6] = (cellVoltageAndCurrent.cellVoltage[4] >> 8) & 0xff;
	BLE_DataFrame[7] = cellVoltageAndCurrent.cellVoltage[5] & 0xff;
	BLE_DataFrame[8] = (cellVoltageAndCurrent.cellVoltage[5] >> 8) & 0xff;
	BLE_DataFrame[9] = cellVoltageAndCurrent.cellVoltage[6] & 0xff;
	BLE_DataFrame[10] = (cellVoltageAndCurrent.cellVoltage[6] >> 8) & 0xff;
	BLE_DataFrame[11] = cellVoltageAndCurrent.cellVoltage[7] & 0xff;
	BLE_DataFrame[12] = (cellVoltageAndCurrent.cellVoltage[7] >> 8) & 0xff;

	BLE_DataFrame[13]  = checkSum((const uint8_t *)&BLE_DataFrame[5], 8);

    USART_TRANSMIT(&huart2, (uint8_t *)BLE_DataFrame, (uint16_t)sizeof(BLE_DataFrame), HAL_MAX_DELAY);
    delay(999);

    /*6th serial frame transmit section start*/
	BLE_DataFrame[4] = 6;
	BLE_DataFrame[5] = cellVoltageAndCurrent.cellVoltage[8] & 0xff;
	BLE_DataFrame[6] = (cellVoltageAndCurrent.cellVoltage[8] >> 8) & 0xff;
	BLE_DataFrame[7] = cellVoltageAndCurrent.cellVoltage[9] & 0xff;
	BLE_DataFrame[8] = (cellVoltageAndCurrent.cellVoltage[9] >> 8) & 0xff;
	BLE_DataFrame[9] = cellVoltageAndCurrent.cellVoltage[10] & 0xff;
	BLE_DataFrame[10] = (cellVoltageAndCurrent.cellVoltage[10] >> 8) & 0xff;
	BLE_DataFrame[11] = cellVoltageAndCurrent.cellVoltage[11] & 0xff;
	BLE_DataFrame[12] = (cellVoltageAndCurrent.cellVoltage[11] >> 8) & 0xff;

	BLE_DataFrame[13]  = checkSum((const uint8_t *)&BLE_DataFrame[5], 8);

    USART_TRANSMIT(&huart2, (uint8_t *)BLE_DataFrame, (uint16_t)sizeof(BLE_DataFrame), HAL_MAX_DELAY);
    delay(999);

    /*7th serial frame transmit section start*/
	BLE_DataFrame[4] = 7;
	BLE_DataFrame[5] = cellVoltageAndCurrent.cellVoltage[12] & 0xff;
	BLE_DataFrame[6] = (cellVoltageAndCurrent.cellVoltage[12] >> 8) & 0xff;
	BLE_DataFrame[7] = cellVoltageAndCurrent.cellVoltage[13] & 0xff;
	BLE_DataFrame[8] = (cellVoltageAndCurrent.cellVoltage[13] >> 8) & 0xff;
	BLE_DataFrame[9] = cellVoltageAndCurrent.cellVoltage[14] & 0xff;
	BLE_DataFrame[10] = (cellVoltageAndCurrent.cellVoltage[14] >> 8) & 0xff;
	BLE_DataFrame[11] = cellVoltageAndCurrent.cellVoltage[15] & 0xff;
	BLE_DataFrame[12] = (cellVoltageAndCurrent.cellVoltage[15] >> 8) & 0xff;

	BLE_DataFrame[13]  = checkSum((const uint8_t *)&BLE_DataFrame[5], 8);

    USART_TRANSMIT(&huart2, (uint8_t *)BLE_DataFrame, (uint16_t)sizeof(BLE_DataFrame), HAL_MAX_DELAY);
    delay(999);

    /*8th serial frame transmit section start*/
	BLE_DataFrame[4] = 8;
	BLE_DataFrame[5] = 0;
	BLE_DataFrame[6] = 0;
	BLE_DataFrame[7] = 0;
	BLE_DataFrame[8] = 0;
	BLE_DataFrame[9] = 0;
	BLE_DataFrame[10] = 0;
	BLE_DataFrame[11] = 0;
	BLE_DataFrame[12] = 0;

	BLE_DataFrame[13]  = checkSum((const uint8_t *)&BLE_DataFrame[5], 8);

    USART_TRANSMIT(&huart2, (uint8_t *)BLE_DataFrame, (uint16_t)sizeof(BLE_DataFrame), HAL_MAX_DELAY);
    delay(999);

    /*9th serial frame transmit section start*/
	BLE_DataFrame[4] = 9;
	BLE_DataFrame[5] = 0;
	BLE_DataFrame[6] = 0;
	BLE_DataFrame[7] = 0;
	BLE_DataFrame[8] = 0;
	BLE_DataFrame[9] = 0;
	BLE_DataFrame[10] = 0;
	BLE_DataFrame[11] = 0;
	BLE_DataFrame[12] = 0;

	BLE_DataFrame[13]  = checkSum((const uint8_t *)&BLE_DataFrame[5], 8);

    USART_TRANSMIT(&huart2, (uint8_t *)BLE_DataFrame, (uint16_t)sizeof(BLE_DataFrame), HAL_MAX_DELAY);
    delay(999);

    /*10th serial frame transmit section start*/
	BLE_DataFrame[4] = 10;
	BLE_DataFrame[5] = (cellVoltageAndCurrent.stackVoltage / 10) & 0xff;
	BLE_DataFrame[6] = ((cellVoltageAndCurrent.stackVoltage / 10) >> 8) & 0xff;
	BLE_DataFrame[7] = (cellVoltageAndCurrent.CC2_Current >> 0) & 0xff;
	BLE_DataFrame[8] = (cellVoltageAndCurrent.CC2_Current >> 8) & 0xff;
	BLE_DataFrame[9] = (cellVoltageAndCurrent.CC2_Current >> 16) & 0xff;
	BLE_DataFrame[10] = (cellVoltageAndCurrent.CC2_Current >> 24) & 0xff;
	BLE_DataFrame[11] = 0;
	BLE_DataFrame[12] = 0;

	BLE_DataFrame[13]  = checkSum((const uint8_t *)&BLE_DataFrame[5], 8);

    USART_TRANSMIT(&huart2, (uint8_t *)BLE_DataFrame, (uint16_t)sizeof(BLE_DataFrame), HAL_MAX_DELAY);
    delay(999);

    /*11th serial frame transmit section start*/
	BLE_DataFrame[4] = 11;
	BLE_DataFrame[5] = maxCellVoltage & 0xff;
	BLE_DataFrame[6] = (maxCellVoltage >> 8) & 0xff;

	//	BLE_DataFrame[7] = minCellVoltage & 0xff;
	//	BLE_DataFrame[8] = (minCellVoltage >> 8) & 0xff;
	/*If @minCellVoltage is negative value then send 0*/
	(minCellVoltage < 0) ? (BLE_DataFrame[7] = 0, BLE_DataFrame[8] = 0) :
			(BLE_DataFrame[7] = (minCellVoltage & 0xFF), BLE_DataFrame[8] = (minCellVoltage >> 8));

//	BLE_DataFrame[9] = cellVoltDifference & 0xff;
//	BLE_DataFrame[10] = (cellVoltDifference >> 8) & 0xff;
	/*If @minCellVoltage is negative value then send (@maxCellVoltage - 0) i.e. @maxCellVoltage*/
	(minCellVoltage < 0) ? (BLE_DataFrame[9] = (maxCellVoltage & 0xFF), BLE_DataFrame[10] = (maxCellVoltage >> 8)) :
			(BLE_DataFrame[9] = (cellVoltDifference & 0xFF), BLE_DataFrame[10] = ((cellVoltDifference >> 8) & 0xFF));

	BLE_DataFrame[11] = (int16_t)averageCellVoltage & 0xff;
	BLE_DataFrame[12] = ((int16_t)averageCellVoltage >> 8) & 0xff;

	BLE_DataFrame[13]  = checkSum((const uint8_t *)&BLE_DataFrame[5], 8);

    USART_TRANSMIT(&huart2, (uint8_t *)BLE_DataFrame, (uint16_t)sizeof(BLE_DataFrame), HAL_MAX_DELAY);
    delay(999);

    /*12th serial frame transmit section start*/
	BLE_DataFrame[4] = 12;
	BLE_DataFrame[5] = 0;
	BLE_DataFrame[6] = 0;
	BLE_DataFrame[7] = ((BQ_WriteBalanceFlagFromSubCommand >> 8) & 0xFF) ;
	BLE_DataFrame[8] = (BQ_WriteBalanceFlagFromSubCommand & 0xFF);
	BLE_DataFrame[9] = (uint8_t)SOC_ChargePercentage & 0xFF;
	BLE_DataFrame[10] = 100;		/*SOH is not implemented so default value is 100%*/
	BLE_DataFrame[11] = BMS_CycleCount & 0xff;
	BLE_DataFrame[12] = (BMS_CycleCount >> 8) & 0xff;

	BLE_DataFrame[13]  = checkSum((const uint8_t *)&BLE_DataFrame[5], 8);

    USART_TRANSMIT(&huart2, (uint8_t *)BLE_DataFrame, (uint16_t)sizeof(BLE_DataFrame), HAL_MAX_DELAY);
    delay(999);

    /*13th serial frame transmit section start*/
	BLE_DataFrame[4] = 13;
	BLE_DataFrame[5] = IgnitionKeyStatus;

	//BLE_DataFrame[6] = 0;
	((cellVoltageAndCurrent.CC2_Current > DISCHARGE_CURRENT_THRESHOLD ) && (cellVoltageAndCurrent.CC2_Current < CHARGE_CURRENT_THRESHOLD)) ?
			(BLE_DataFrame[6] = 0x00) : ((cellVoltageAndCurrent.CC2_Current <= DISCHARGE_CURRENT_THRESHOLD ) ? (BLE_DataFrame[6] = 0x01) : (BLE_DataFrame[6] = 0x02));

	BLE_DataFrame[7] = BMS_PresentStateStatus.presentStateStatus;
	BLE_DataFrame[8] = chargeTerminationStatus;
	BLE_DataFrame[9] = BMS_PresentStateStatus.idleAfterChargeBalancingTimeoutStatus;
	BLE_DataFrame[10] = read_BQ_SleepStateStatus;
	BLE_DataFrame[11] = 0;
	BLE_DataFrame[12] = 0;

	BLE_DataFrame[13]  = checkSum((const uint8_t *)&BLE_DataFrame[5], 8);

    USART_TRANSMIT(&huart2, (uint8_t *)BLE_DataFrame, (uint16_t)sizeof(BLE_DataFrame), HAL_MAX_DELAY);
    delay(999);

    /*14th serial frame transmit section start*/
	BLE_DataFrame[4] = 14;
	BLE_DataFrame[5] = temperatureInCelsius.BQ_HDQ_Temp;
	BLE_DataFrame[6] = temperatureInCelsius.BQ_CFETOFF_Temp;
	BLE_DataFrame[7] = temperatureInCelsius.BQ_TS1_Temp;
	BLE_DataFrame[8] = temperatureInCelsius.controller_TS1_Temp;
	BLE_DataFrame[9] = temperatureInCelsius.controller_TS2_Temp;
	BLE_DataFrame[10] = temperatureInCelsius.controller_TS3_Temp;
	BLE_DataFrame[11] = temperatureInCelsius.BQ_InternalTemp;
	BLE_DataFrame[12] = temperatureInCelsius.BQ_TS3_Temp;

	BLE_DataFrame[13]  = checkSum((const uint8_t *)&BLE_DataFrame[5], 8);

    USART_TRANSMIT(&huart2, (uint8_t *)BLE_DataFrame, (uint16_t)sizeof(BLE_DataFrame), HAL_MAX_DELAY);
    delay(999);

    /*15th serial frame transmit section start*/
	BLE_DataFrame[4] = 15;
	BLE_DataFrame[5] = BQ_ReedBack_CHGFET_Status;
	BLE_DataFrame[6] = BQ_ReedBack_DSGFET_Status;
	BLE_DataFrame[7] = BQ_Faults.SafetyStatus;
	BLE_DataFrame[8] = BQ_Faults.PermanentFail;
	BLE_DataFrame[9] = ( (BQ_Faults.UTF_Fault << 5) | (BQ_Faults.CHG_UC_Fault << 5) |  (BQ_Faults.UTD_Fault << 4) | (BQ_Faults.UTC_Fault << 3) | (BQ_Faults.OTINT_Fault << 2) | (BQ_Faults.OTF_Fault << 1) | BQ_Faults.OTD_Fault);
	BLE_DataFrame[10] = ((BQ_Faults.OTC_Fault << 7) | (BQ_Faults.SCD_Fault << 6) |  (BQ_Faults.OCD_Fault << 5) |  (BQ_Faults.OCC_Fault << 4) | (BQ_Faults.PUV_Fault << 3) | (BQ_Faults.POV_Fault << 2) | (BQ_Faults.CUV_Fault << 1) | BQ_Faults.COV_Fault);
	BLE_DataFrame[11] = 0;

	/*Beyond BQ cell voltage reading limit, the cell voltage is converted to negative as BQ cell voltage reading limit ranges from -0.2 V to 5.5 V*/
	((minCellVoltage < -5800) || (BQ_Faults.SOV_PF == 1)) ? (cellDisconnectStatus = 1) : (cellDisconnectStatus = 0);

	BLE_DataFrame[12] = ((BQ_Faults.OCDL_PF << 6) |  (BQ_Faults.SCDL_PF << 5) |  (cellDisconnectStatus << 4) | (BQ_Faults.SUV_PF << 3) | (BQ_Faults.SOV_PF << 2) | (BQ_Faults.DFETF_PF << 1) | BQ_Faults.CFETF_PF);

	BLE_DataFrame[13]  = checkSum((const uint8_t *)&BLE_DataFrame[5], 8);

    USART_TRANSMIT(&huart2, (uint8_t *)BLE_DataFrame, (uint16_t)sizeof(BLE_DataFrame), HAL_MAX_DELAY);
    delay(999);

    return 0;
}

#endif
