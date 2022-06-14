/************************************************
*	Developer	:Jyoti Ranjan Swain				*
*	Project		:BMS with BQ769xx				*
*	Start		:03-12-2020						*
*												*
*		 										*
*		##WEBBER ELECTRO CORP##					*
*												*
*												*
************************************************/

#ifndef BQ_769XX_COMMANDS_H_

#define BQ_769XX_COMMANDS_H_


/************DIRECT COMMANDS MACROS******************/

#define CONTROL_STATUS 			0x00	/*Type:H2, When read, this command provides device status bits*/

#define SAFETY_ALERT_A 			0x02	/*Type:H1, Provides individual alert signals when enabled safety alerts*/
#define	SAFETY_STATUS_A 		0x03	/*Type:H1, Provides individual fault signals when enabled safety faults*/

#define	SAFETY_ALERT_B 			0x04	/*Type:H1, Provides individual alert signals when enabled safety alerts*/
#define	SAFETY_STATUS_B 		0x05	/*Type:H1, Provides individual fault signals when enabled safety faults*/

#define	SAFETY_ALERT_C 			0x06	/*Type:H1, Provides individual alert signals when enabled safety alerts*/
#define	SAFETY_STATUS_C 		0x07	/*Type:H1, Provides individual fault signals when enabled safety faults*/

#define	PF_ALERT_A				0xOA	/*Type:H1, Provides individual alert signals when enabled Permanent Fail alerts*/
#define	PF_STATUS_A				0x0B	/*Type:H1, Provides individual fault signals when enabled Permanent Fail faults*/

#define	PF_ALERT_B				0xOC	/*Type:H1, Provides individual alert signals when enabled Permanent Fail alerts*/
#define	PF_STATUS_B				0x0D	/*Type:H1, Provides individual fault signals when enabled Permanent Fail faults*/

#define	PF_ALERT_C				0xOE	/*Type:H1, Provides individual alert signals when enabled Permanent Fail alerts*/
#define	PF_STATUS_C				0x0F	/*Type:H1, Provides individual fault signals when enabled Permanent Fail faults*/

#define	PF_ALERT_D				0x10	/*Type:H1, Provides individual alert signals when enabled Permanent Fail alerts*/
#define	PF_STATUS_D				0x11	/*Type:H1, Provides individual fault signals when enabled Permanent Fail faults*/

#define	BATTERY_STATUS			0x12	/*Type:H2, Flags related to battery status*/

#define CELL_1_VOLTAGE			0x14	/*Type:I2, 16-bit voltage on cell 1*/
#define CELL_2_VOLTAGE			0x16	/*Type:I2, 16-bit voltage on cell 2*/
#define CELL_3_VOLTAGE			0x18	/*Type:I2, 16-bit voltage on cell 3*/
#define CELL_4_VOLTAGE			0x1A	/*Type:I2, 16-bit voltage on cell 4*/
#define CELL_5_VOLTAGE			0x1C	/*Type:I2, 16-bit voltage on cell 5*/
#define CELL_6_VOLTAGE			0x1E	/*Type:I2, 16-bit voltage on cell 6*/
#define CELL_7_VOLTAGE			0x20	/*Type:I2, 16-bit voltage on cell 7*/
#define CELL_8_VOLTAGE			0x22	/*Type:I2, 16-bit voltage on cell 8*/
#define CELL_9_VOLTAGE			0x24	/*Type:I2, 16-bit voltage on cell 9*/
#define CELL_10_VOLTAGE			0x26	/*Type:I2, 16-bit voltage on cell 10*/
#define CELL_11_VOLTAGE			0x28	/*Type:I2, 16-bit voltage on cell 11*/
#define CELL_12_VOLTAGE			0x2A	/*Type:I2, 16-bit voltage on cell 12*/
#define CELL_13_VOLTAGE			0x2C	/*Type:I2, 16-bit voltage on cell 13*/
#define CELL_14_VOLTAGE			0x2E	/*Type:I2, 16-bit voltage on cell 14*/
#define CELL_15_VOLTAGE			0x30	/*Type:I2, 16-bit voltage on cell 15*/
#define CELL_16_VOLTAGE			0x32	/*Type:I2, 16-bit voltage on cell 16*/

#define STACK_VOLTAGE			0x34	/*Type:I2, 16-bit voltage on top of stack*/
#define PACK_PIN_VOLTAGE		0x36	/*Type:I2, 16-bit voltage on PACK pin*/
#define	LD_PIN_VOLTAGE			0x38	/*Type:I2, 16-bit voltage on LD pin*/

#define	CC2_CURRENT				0x3A	/*Type:I2, 16-bit CC2 current*/

#define ALARM_STATUS			0x62	/*Type:H2, Latched signal used to assert the ALERT pin*/
#define ALARM_RAW_STATUS		0x64	/*Type:H2, Unlatched value of flags which can be selected to be latched*/
#define ALARM_ENABLE			0x66	/*Type:H2, Mask for Alarm Status()*/

#define INT_TEMPERATURE			0x68	/*Type:I2, internal die temperature*/
#define CFETOFF_TEPERATURE		0x6A	/*Type:I2, it reports recent temperature or voltage according to configuration*/
#define DFETOFF_TEPERATURE		0x6C	/*Type:I2, it reports recent temperature or voltage according to configuration*/
#define	ALERT_TEMPERATURE		0x6E	/*Type:I2, it reports recent temperature or voltage according to configuration*/
#define TS1_TEMPERATURE			0x70	/*Type:I2, it reports recent temperature or voltage according to configuration*/
#define TS2_TEMPERATURE			0x72	/*Type:I2, it reports recent temperature or voltage according to configuration*/
#define TS3_TEMPERATURE			0x74	/*Type:I2, it reports recent temperature or voltage according to configuration*/
#define HDQ_TEMPERATURE			0x76	/*Type:I2, it reports recent temperature or voltage according to configuration*/
#define DCHG_TEMPERATURE		0x78	/*Type:I2, it reports recent temperature or voltage according to configuration*/
#define DDSG_TEMPERATURE		0x7A	/*Type:I2, it reports recent temperature or voltage according to configuration*/

#define FET_STATUS				0x7F	/*Type:H1, Provides flags shows status of FETs and ALERT pin.*/

/*************************************************/

#endif /* BQ_769XX_COMMANDS_H_ */

