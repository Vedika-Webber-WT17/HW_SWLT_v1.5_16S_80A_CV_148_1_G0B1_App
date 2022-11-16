/*
 * sd_card_update.h
 *
 *  Created on: Oct 25, 2022
 *      Author: Admin
 */

#ifndef INC_APPLICATION_HEADERS_UPDATES_SD_CARD_UPDATE_H_
#define INC_APPLICATION_HEADERS_UPDATES_SD_CARD_UPDATE_H_

#include "bms_config.h"

#if (MICRO_SD_CARD_FEATURE_STATUS == FEATURE_ENABLE)
#include "app_fatfs.h"
#include "board_defines.h"
#include "peripherals.h"

#include "fault_and_recovery.h"
#include "bq769xx.h"

#include "state_update.h"
#include "charge_termination_update.h"

#include "bq769xx_temperature_sensor_update.h"

typedef enum
{
	POWER_RESTART,
	WDG_RESTART,
	RUNNING,
}Enum_BMS_Restart_Status;

typedef enum
{
	FILE_ERASE,
	FILE_APPEND
}Enum_BMS_FILE_Status;

typedef struct
{
	FIL 	fil;
	uint8_t eraseDataFileStatus;
	uint16_t presentFileNumber;
	uint8_t fileOpenStatus;
	uint8_t fileUpdateStatus;	/*Add a file of new date*/
	FRESULT SD_CardStatus;
}Struct_Config_File;

typedef struct
{
	FIL 	fil;
	uint8_t fileOpenStatus;
}Struct_Data_File;

FRESULT SD_Card_Initialize(void);

FRESULT SD_Card_DataUpdate(void);

FRESULT SD_Card_ConfigUpdate(void);

#endif /*MICRO_SD_CARD_FEATURE_STATUS*/

#endif /* INC_APPLICATION_HEADERS_UPDATES_SD_CARD_UPDATE_H_ */
