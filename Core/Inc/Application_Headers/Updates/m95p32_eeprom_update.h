/*
 * m95p32_eeprom_update.h
 *
 *  Created on: 29-Nov-2023
 *      Author: Admin
 */

#ifndef INC_APPLICATION_HEADERS_UPDATES_M95P32_EEPROM_UPDATE_H_
#define INC_APPLICATION_HEADERS_UPDATES_M95P32_EEPROM_UPDATE_H_
#include "m95p32_eeprom.h"

typedef struct
{
	uint8_t nodeTrackStatus;		/*1: Node contains data, 0xFF No node is available*/

	uint8_t max_SOC;				/*In %*/
	uint8_t min_SOC;				/*In %*/

	uint32_t BMS_upTime;			/*In Seconds*/
	uint16_t max_BAT_Volt;			/*In "100 * V" factor*/
	uint16_t min_BAT_Volt;			/*In "100 * V" factor*/
	uint16_t max_Pack_Volt;			/*In "100 * V" factor*/
	uint16_t min_Pack_Volt;			/*In "100 * V" factor*/
	int16_t max_BAT_Current;		/*In "100 * A" factor*/
	int16_t min_BAT_Current;		/*In "100 * A" factor*/
	int8_t maxCellTempValue;		/*In Degree*/
	uint8_t maxCellTempIndex;		/*In number*/
	int8_t minCellTempValue;		/*In Degree*/
	uint8_t minCellTempIndex;		/*In number*/
	int16_t maxCellVoltDifference;	/*In mVolt*/
	int16_t minCellVoltDifference;	/*In mVolt*/
	int8_t AFE_Temp_Max;			/*In Degree*/
	int8_t AFE_Temp_Min;			/*In Degree*/
	int8_t MOSFET_Temp_Max;			/*In Degree*/
	int8_t MOSFET_Temp_Min;			/*In Degree*/

	int16_t maxCellVolt;			/*In mVolt*/
	int16_t differenceAtMaxVolt;	/*In mVolt*/
	int16_t AverageAtMaxVolt;		/*In mVolt*/
	int16_t CurentAtMaxVolt;		/*In "100 * A" factor*/


	int16_t minCellVolt;			/*In mVolt*/
	int16_t differenceAtMinVolt;	/*In mVolt*/
	int16_t AverageAtMinVolt;		/*In mVolt*/
	int16_t CurentAtMinVolt;		/*In "100 * A" factor*/

	uint8_t maxCellVoltIndex;		/*In number*/
	uint8_t minCellVoltIndex;		/*In number*/
	uint8_t TS_FailureStatus;		/*bit wise*/
	uint8_t SOH;					/*In %*/

    int32_t BMS_AvailableCapacity;	/*In mAh*/
	uint32_t faults;				/*Bit wise*/
	uint32_t BMS_Status;			/*bit wise*/
	uint16_t balancingStatus;		/*bit wise*/
	uint16_t cycleCount;			/*In counts*/

	uint16_t clientUniqueNumber;	/*In number*/
	uint16_t SW_Updates;			/*In number*/
	uint8_t BMS_Series;				/*In number*/
	uint8_t configModifyCount;		/*In number*/
	uint8_t CV_MinorUpdates;		/*In number*/ /*Extra one byte structure padding*/

	int16_t cellVoltageSnapShot[16];		/*In mVolt*/
	int8_t temperatureSensorSnapShot[8];	/*In degree*/
	uint32_t screenshotTimeStamp;			/*In Seconds*/

	uint32_t CRC_VerificationValue;

}Struct_M95P32_EEPROM_Data_Backup;

typedef struct
{
	uint16_t presentDataPageNumber;
	uint8_t presentDataSubPageNumber;
	uint16_t totalDataPageWritten;
	uint16_t pageStartNumber;
	uint16_t unUpdatedSubPagesCount;
	uint8_t EEPROM_ConnectionStatus;
	uint32_t writeAddress;
	uint32_t readAddress;

	uint16_t traversePageInitialIndex;
	uint16_t traversesubPageCount;

}Struct_M95P32_EEPROM_MetaData;

typedef struct
{
	uint16_t lastBackupPageNumber;
	uint8_t lastBackupPageNumber_CRC;
	uint8_t lastBackupPageStatus;
}Struct_M95P32_EEPROM_Config;

uint8_t checkSum(const uint8_t * ptr, uint8_t len);
uint8_t CRC8(uint8_t *ptr, uint8_t len);

void analyzeAndUpdateDataTo_M95P32_EEPROM(int32_t loopSpeed);
void M95P32_EEPROM_Initial_Setup();
void M95P32_EEPROM_Erase_All_Pages(void);

#endif /* INC_APPLICATION_HEADERS_UPDATES_M95P32_EEPROM_UPDATE_H_ */
