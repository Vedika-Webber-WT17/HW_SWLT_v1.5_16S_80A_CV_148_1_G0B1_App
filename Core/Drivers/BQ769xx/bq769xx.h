/*
 * BQ769xx_Drivers.h
 *
 *  Created on: 07-Dec-2020
 *      Author: Admin
 */

#ifndef BQ769xx_H_
#define BQ769xx_H_

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "status.h"
#include "bms_config.h"

#ifndef BMS_MAX_CELL_CAPACITY
#define BMS_MAX_CELL_CAPACITY                    16			/*For SWLT16 or SW16 BMS*/
#endif

#define I2C_DIRTY_DELAY_COUNTS 					500U
#define I2C_DIRTY_DELAY_WAIT_COUNT 				200U
#ifndef SLAVE_ADDRESS
#define SLAVE_ADDRESS 							0x10
#endif
#ifndef I2C_INSTANCE
#define I2C_INSTANCE 							0U
#endif

#include "bq769xx_commands.h"
#include "bq769xx_data_memory_addresses.h"
#include "bq769xx_data_memory_structure_templates.h"
#include "bq769xx_subcommands.h"

typedef struct
{
	int16_t cellVoltage[BMS_MAX_CELL_CAPACITY];		/*Type:I2 , store voltages range from 1 to 16 */
	int32_t stackVoltage;							/*Type:I2 */
	int32_t PACK_PinVoltage;						/*Type:I2 */
	int32_t LD_PinVoltage;							/*Type:I2 */
	int32_t CC2_Current;							/*Type:I2 */

}Struct_BMS_CellVolt_And_Current;

/*delay function*/
void delay(volatile uint32_t);

/*#########################################functions can used by user application################################################3*/
/*FUNCTION**********************************************************************
 * Function Name : enter_CONFIG_UPDATE_Mode
 * Description   : send subcommand to enter into config update mode
 *END**************************************************************************/
status_t enter_CONFIG_UPDATE_Mode(void);

/*FUNCTION**********************************************************************
 * Function Name : exit_CONFIG_UPDATE_Mode
 * Description   : send subcommand to exit from config update mode
 *END**************************************************************************/
status_t exit_CONFIG_UPDATE_Mode(void);

/*FUNCTION**********************************************************************
 * Function Name : readWithDirectCommand
 * Description   : Receive data by direct command
 * @command		 : command to send
 * @rxBuffer	 : buffer return data
 * @dataLength	 : length of data to read from command
 *END**************************************************************************/
uint16_t readWithDirectCommand(uint8_t command, uint8_t * rxBuffer, uint8_t dataLength);

/*FUNCTION**********************************************************************
 * Function Name : writeWithDirectCommand
 * Description   : send data by direct command
 * @commandWithData		 : command and data to write in BQ769xx
 * ##Procedure	 : 1.set slave address
 * 				 : 2.send command with data appended to it in little endian format to slave with  stop bit
 * 				 : 3.wait for some time(dirty delay)
 *END**************************************************************************/
uint16_t writeWithDirectCommand(uint8_t command, uint16_t  data);

/*FUNCTION**********************************************************************
 * Function Name : readFromDataMemory
 * Description   : read data memory by data memory resistor address
 * @dataMemoryAddress		 : data memory address
 * @rxBuffer	 : buffer to receive data
 * @dataLength	 : length of data to be read
 * ##Procedure	 : Write the lower byte of address to 0x3E , write the upper
 * 								byte of address to 0x3F .
 * 				 : Read the length of response from 0x61. The transfer buffer is populated with a
 * 				 				32-byte block of data, so length is 36-bytes, or 0x24 for this example.
 * 				 : Read buffer start at 0x40 for the length of data. The new value for
 * 				 				Calibration:Voltage:Cell 1 Gain is seen in 0x40  and 0x41.
 * 				 : Read the checksum at 0x60 and verify it matches the data read for the full transfer buffer.
 *END**************************************************************************/
uint16_t readFromDataMemory(uint16_t dataMemoryAddress, uint8_t * rxBuffer, uint8_t dataLength);

/*FUNCTION**********************************************************************
 * Function Name : writeToDataMemory
 * Description   : write data memory by data memory resister address
 * @dataMemoryAddress		 : data memory address
 * @txBuffer	 : data to write
 * @dataLength	 : length of txBuffer
 * ##procedure	 : Write lower byte of address to 0x3E & Write upper byte of address to 0x3F.
 * 				 : Write the data memory value in little endian format into the transfer buffer (0x40 to 0x5F). Note: up to 32
 *																		bytes of data memory can be written in one block write.
 *				 : Write the checksum of data written into 0x60, and the length of data  into 0x61.
 *END**************************************************************************/
uint16_t writeToDataMemory( uint16_t dataMemoryAddress, uint8_t * txBuffer, uint8_t dataLength);

/*FUNCTION**********************************************************************
 * Function Name : sendCommandOnlySubCommand
 * Description   : send sub-command to  BQ769xx
 * @subCommand	 : sub-command
 * ##procedure	 : 1.set slave address
 * 				 : 2.send command only sub-command
 *END**************************************************************************/
uint16_t sendCommandOnlySubCommand( uint16_t subCommand);

/*FUNCTION**********************************************************************
 * Function Name : getDataFromSubCommand
 * Description   : send sub-command to  receive data
 * @subCommand   : sub-command  number
 * @rxBuffer	 : buffer return data
 * @bufferLength : length of data to read from command
 * ##procedure	 : Write lower byte of sub-command to 0x3E & Write upper byte of sub-command to 0x3F.
 * 				 : Read 0x3E and 0x3F. If this returns 0xFF, this indicates the sub-command has not completed operation yet.
							When the sub-command has completed, the read back returns what was originally written. Continue read
							0x3E and 0x3F until it returns what was written originally. Note: this response only applies to sub-commands
							that return data to be read back.
				 : Read the length of response from 0x61.
				 : Read buffer start at 0x40 for the expected length.
				 : Read the checksum at 0x60 and verify it matches the data read.
 *END**************************************************************************/
uint16_t getDataFromSubCommand( uint16_t subCommand, uint8_t * rxBuffer, uint8_t bufferLength);

/*FUNCTION**********************************************************************
 * Function Name : writeDataFromSubCommand
 * Description   : send sub-command with data
 * @subCommand   : sub-command  number
 * @rxBuffer	 : buffer contain data
 * @bufferLength : length of data to write from sub-command
 * ##procedure	 : Write lower byte of sub-command to 0x3E & Write upper byte of sub-command to 0x3F.
 * 				 : After write sub-command The device initially assumes a read-back of data may be needed,
 * 				  	and auto-populates exist data into the 32-byte transfer buffer.
 *				 : the host overwrites the new data into the transfer buffer, a checksum for
 *				 	the data into address 0x60, and the data length into address 0x61.
 *				 : The checksum is the 8-bit sum of the sub-command bytes (0x3E and 0x3F) plus the number
 *				 	of bytes used in the transfer buffer
 *				 : The data length includes the two bytes in 0x3E and 0x3F, the two bytes in 0x60 and 0x61,
 *				 	and the length of the transfer buffer
 *END**************************************************************************/
uint16_t writeDataFromSubCommand( uint16_t subCommand, uint8_t * txBuffer, uint8_t dataLength);

/*FUNCTION**********************************************************************
 * Function Name : getVoltageCurrentFromDirectCommand
 * Description   : read voltages(1-16 cells, stack voltage,
 * 				   PACK pin, LD pin),current from  BQ769xx
 * voltage_Current_Status_Buffer : structure to read voltage and current
 *END**************************************************************************/
uint16_t getVoltageCurrentFromDirectCommand(Struct_BMS_CellVolt_And_Current * voltage_Current_Status_Buffer);

#endif /* BQ769xx_H_ */
