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

int16_t userCommandProcess(void);

int16_t sendConfigurationData(void);

int16_t sendRuntimeDataToSerialMonitor(int32_t);

uint8_t checkSum(const uint8_t *, uint8_t);

void BLE_Restart_Sequence(int32_t loopSpeed);

#endif /* INC_APPLICATION_HEADERS_UPDATES_USER_COMMAND_PROCESS_UPDATE_H_ */
