/*
 * user_command_process_update.h
 *
 *  Created on: Feb 1, 2022
 *      Author: Admin
 */

#ifndef INC_APPLICATION_HEADERS_UPDATES_USER_COMMAND_PROCESS_UPDATE_H_
#define INC_APPLICATION_HEADERS_UPDATES_USER_COMMAND_PROCESS_UPDATE_H_


#include <stdint.h>
#include "wec_std_library.h"

typedef struct
{
    uint8_t startByte;
    uint8_t destinationAddress;
    uint8_t originalAddress;
    uint8_t functionCode;
    uint8_t subFunctionCode;

    uint8_t data[8];

    uint8_t checkSum;
    uint8_t endByte[3];

}Struct_User_Command;

typedef struct
{
    int32_t configUpdateModeTimeoutDelay;
}Struct_ComandProcessing_Config;

typedef struct
{
    uint8_t commandReciveVerificationStatus;
    uint8_t dataReceiveBlockStaus;

    uint8_t BMS_ConfigModeStateStatus;

    uint8_t commandProcessingError;
}Struct_ComandProcessing_Status;

typedef struct
{
    int32_t configUpdateModeTimeoutAccumulator;
}Struct_ComandProcessing_Accumulator;

/*********************Generic Command Section start*********************/
#define UART_GENERIC_FRAME_SOF_BYTE_0		'<'
#define UART_GENERIC_FRAME_SOF_BYTE_1		'+'
#define UART_GENERIC_FRAME_EOF_BYTE_14		'\r'
#define UART_GENERIC_FRAME_EOF_BYTE_15		'\n'
#define UART_GENERIC_FRAME_TOTAL_BYTE		16

#define OTA_MASTER_STATUS_ID					0x18000300U
#define OTA_MASTER_DATA_ID						0x18000301U
#define OTA_MASTER_CRC_ID						0x18000302U

#define OTA_SLAVE_STATUS_ID						0x18000200U
#define OTA_SLAVE_DATA_ID						0x18000201U
#define OTA_SLAVE_CRC_ID						0x18000202U

#define RTC_DATE_UPDATE_IDE						0x18000003
#define RTC_TIME_UPDATE_IDE						0x18000004

#define COMMAND_FROM_APP_TO_CAN_TOOL			0x18010345
#define COMMAND_RESPONSE_CAN_TOOL_TO_APP		0x18010354


/*********************Enum definition Section start*********************/
/*********************APP command Section start*********************/
typedef enum
{
	APP_CMD_NO_ACTION,
	APP_CMD_FIRMWARE_UPDATE, 					/*1*/
	APP_CMD_BMS_RESTART,						/*2*/
	APP_CMD_BMS_SHUTDOWN,						/*3*/
	APP_CMD_SOC_UPDATE,							/*4*/
	APP_CMD_CURRENT_CALIBRATION,				/*5*/
	APP_CMD_CYCLE_COUNT_UPDATE,					/*6*/
	APP_CMD_LOCAL_STORAGE_OPERATION,			/*7*/
	APP_CMD_BMS_SERIAL_NUMBER,					/*8*/
	APP_CMD_INPUT_SIGNAL_CONTROL,				/*9*/
	APP_CMD_USER_CONFIG_ERASE,					/*10*/
	APP_CMD_CAN_COMMUNICATION_SPEED,			/*11*/
	APP_CMD_GENERIC_CAN_TOOL,					/*12*/
	APP_CMD_BMS_CONFIGURATION_UPDATE,			/*13*/
	APP_CMD_BMS_DATA_FRAME,						/*14*/
	APP_CMD_LIVE_DATA_LOG,						/*15*/
	APP_CMD_CAPACITY_TEST_MODE,					/*16*/

}Enum_APP_Commands;
/*********************APP command Section end*********************/

/*********************APP sub-command Section start*********************/
typedef enum
{
	APP_SUB_CMD_IDLE,
	APP_SUB_CMD_ACTUAL_CURRENT,
	APP_SUB_CMD_BMS_READ_CURRENT
}Enum_APP_SubCommand_CURRENT_CALIBRATION;

typedef enum
{
	APP_SUB_CMD_CHECK_AVAILABLE_DAYS = 1,
	APP_SUB_CMD_SPECIFIC_DAY_DATA,
	APP_SUB_CMD_MULTIPLE_DAY_DATA,
	APP_SUB_CMD_EEPROM_DATA_ERASE
}Enum_APP_SubCommand_LOCAL_STORAGE_OPERATION;

typedef enum
{
	APP_SUB_CMD_IGNITION_CONTROL = 1,
	APP_SUB_CMD_CHARGE_DETECT_CONTROL,
}Enum_APP_SubCommand_INPUT_SIGNAL_CONTROL;

typedef enum
{
	APP_SUB_CMD_IDLE_FRAME,
	APP_SUB_CMD_STD_FRAME,
	APP_SUB_CMD_ASCII_FRAME,
}Enum_APP_SubCommand_BMS_DATA_FRAME;
/*********************APP sub-command Section start*********************/

typedef enum
{
	APP_CMD_ACK,
	APP_CMD_NACK
}Enum_APP_CMD_Response;

typedef enum
{
	APP_CMD_OK,
	APP_CMD_UNKNOWN_CMD,
	APP_CMD_BMS_ACK_TIMEOUT,
	APP_CMD_BMS_NACK,
	APP_CMD_TASK_UNDER_PROCESS,
	APP_CMD_WRONG_DATA
}Enum_APP_CMD_Failure_Cause;
/*********************Enum definition Section end*********************/

/*********************APP struct Section start*********************/
typedef struct
{
	uint32_t address;
	uint8_t response;
	uint8_t failureCause;
	int32_t data;

	uint8_t dataStatus;
}Struct_APP_UART_Command_Response;

typedef struct
{
	uint32_t address;
	uint8_t data[8];
	uint8_t dataStatus;
	int32_t timeoutAccumulator;
}Struct_APP_UART_Generic_Frame;
/*********************APP struct Section end*********************/
/*********************Generic Command Section End*********************/

/*********************function declaration Section start*********************/
int16_t userCommandProcess(void);
int16_t sendConfigurationData(void);
int16_t sendRuntimeDataToSerialMonitor(int32_t);
uint8_t checkSum(const uint8_t *, uint8_t);
void BLE_Restart_Sequence(int32_t loopSpeed);

uint8_t UART_GenericFrameProcess(int32_t loopSpeed);
uint8_t APP_UART_Tx_Data(Struct_APP_UART_Generic_Frame Struct_APP_UART_Generic_Tx_Frame);
uint8_t APP_UART_CommandResponse(Struct_APP_UART_Command_Response UART_Command_Response);
uint8_t APP_UART_CommandProcess(int32_t loopSpeed);
/*********************function declaration Section end*********************/

#endif /* INC_APPLICATION_HEADERS_UPDATES_USER_COMMAND_PROCESS_UPDATE_H_ */
