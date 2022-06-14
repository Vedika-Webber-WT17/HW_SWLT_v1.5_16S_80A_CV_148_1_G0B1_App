/*
 * bms_serial_can_communication_update.h
 *
 *  Created on: Jan 6, 2022
 *      Author: Admin
 */

#ifndef INC_APPLICATION_HEADERS_UPDATES_BMS_SERIAL_CAN_COMMUNICATION_UPDATE_H_
#define INC_APPLICATION_HEADERS_UPDATES_BMS_SERIAL_CAN_COMMUNICATION_UPDATE_H_

#include <stdint.h>
#include "bms_config.h"

#if (CAN_PROTOCOL_FEATURE_STATUS == FEATURE_ENABLE)

#define EXTD_FILTER_ID		0x1801A1F0U
#define EXTD_TX_ID			0x1801A1F0U

#define CLIENT_DATA_LENGTH	(7U)

#define CAN_DIRTY_DELAY_COUNTS 					500U
#define CAN_DIRTY_DELAY_WAIT_COUNT 				100U


typedef struct
{
	uint32_t client_ID;
	uint8_t indexNumber;
	uint8_t rxData[CLIENT_DATA_LENGTH];

}Struct_Client_Data;

typedef enum
{
	FRAME_CYCLE_1	= 0,
	FRAME_CYCLE_2	= 1

} BMS_CAN_Frame_Cycle;

int16_t send_BMS_DataToClientThrough_CAN(void);
#endif /*CAN_PROTOCOL_FEATURE_STATUS*/

#endif /* INC_APPLICATION_HEADERS_UPDATES_BMS_SERIAL_CAN_COMMUNICATION_UPDATE_H_ */
