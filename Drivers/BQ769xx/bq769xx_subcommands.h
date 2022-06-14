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

#ifndef BQ769xx_SUBCOMMANDS_H_
#define BQ769xx_SUBCOMMANDS_H_

/***********Command-only Sub commands**************/
#define	EXIT_DEEPSLEEP			0x000E		/*Exit DEEPSLEEP mode*/
#define	DEEPSLEEP				0x000F		/*Enter DEEPSLEEP mode*/
#define SHUTDOWN				0x0010		/*Start SHUTDOWN sequence*/
#define RST						0x0012		/*Resets the device.*/
#define	PDSGTEST				0x001C		/*In FET Test mode, toggle the PDSG FET enable*/
#define	FUSE_TOGGLE				0x001D		/*Toggle FUSE state*/
#define	PCHGTEST				0x001E		/*In FET Test mode, toggle the PCHG FET enable*/
#define	CHGTEST					0x001F		/*In FET Test mode, toggle the CHG FET enable*/
#define	DSGTEST					0x0020		/*In FET Test mode, toggle the DSG FET enable*/

#define	FET_ENABLE				0x0022		/*Toggle FET_EN in Manufacturing Status. FET_EN = 0 means FET Test Mode.
																		FET_EN = 1 means Firmware FET Control*/
#define	PF_ENABLE				0x0024		/*Toggle PF_EN in Manufacturing Status*/
#define	PF_RESET				0x0029		/*Clear PF status*/
#define	SEAL					0x0030		/*Places the device in SEALED mode*/
#define	RESET_PASSQ				0x0082		/*Resets the integrated charge and timer. Charge resets to 0.5
														userAh so that the integer portion is rounded*/
#define	PTO_RECOVER				0x008A		/*Triggers recovery from a Precharge Timeout (PTO) safety event.
												This also resets the timeout timer for an ongoing precharge cycle*/
#define	SET_CFGUPDATE			0x0090		/*Enters CONFIG_UPDATE mode*/
#define	EXIT_CFGUPDATE			0x0092		/*Exits CONFIG_UPDATE mode. This also clears the Battery Status()[POR]
																				and Battery Status()[WD] bits*/
#define DSG_PDSG_OFF			0x0093		/*Disables DSG and PDSG FET drivers*/
#define	CHG_PCHG_OFF			0x0094		/*Disables CHG and PCHG FET drivers*/

#define	ALL_FETS_OFF			0x0095		/*Disables CHG, DSG, PCHG, and PDSG FET drivers*/
#define	ALL_FETS_ON				0x0096		/*Allows all four FETs to be on if other safety conditions are met*/

#define	SLEEP_ENABLE			0x0099		/*Enable SLEEP mode. The default is loaded from data memory,
													after which this command can change the setting*/
#define	SLEEP_DISABLE			0x009A		/*Disable SLEEP mode. The default is loaded from data memory,
													after which this command can change the setting*/

#define	OCDL_RECOVER			0x009B		/*Recovers Overcurrent in Discharge Latch (OCDL) in the next
														execution of the safety engine (~1 second)*/
#define	SCDL_RECOVER			0x009C		/*Recovers Short Circuit in Discharge Latch (SCDL) in
												the next execution of the safety engine (~1 second)*/

#define	LOAD_DETECT_RESTART		0x009D		/*Restarts the timeout on the Load Detect (LD) pin
														current source if it has already triggered*/
#define	LOAD_DETECT_ON			0x009E		/*Force the Load Detect (LD) pin current source to be ON*/
#define	LOAD_DETECT_OFF			0x009F		/*Force the Load Detect (LD) pin current source to be OFF*/

#define	CFETOFF_LO				0x2800		/*Drive the CFETOFF pin to a low state if it is configured as a GPO*/
#define	DFETOFF_LO				0x2801		/*Drive the DFETOFF pin to a low state if it is configured as a GPO*/
#define	ALERT_LO				0x2802		/*Drive the ALERT pin to a low state if it is configured as a GPO*/
#define	HDQ_LO					0x2806		/*Drive the HDQ pin to a low state if it is configured as a GPO*/
#define	DCHG_LO					0x2807		/*Drive the DCHG pin to a low state if it is configured as a GPO*/
#define	DDSG_LO					0x2808		/*Drive the DDSG pin to a low state if it is configured as a GPO.*/

#define	CFETOFF_HI				0x2810		/*Drive the CFETOFF pin to a high state if it is configured as a GPO*/
#define	DFETOFF_HI				0x2811		/*Drive the DFETOFF pin to a high state if it is configured as a GPO*/
#define	ALERT_HI				0x2812		/*Drive the ALERT pin to a high state if it is configured as a GPO*/
#define	HDQ_HI					0x2816		/*Drive the HDQ pin to a high state if it is configured as a GPO*/
#define	DCHG_HI					0x2817		/*Drive the DCHG pin to a high state if it is configured as a GPO*/
#define	DDSG_HI					0x2818		/*Drive the DDSG pin to a high state if it is configured as a GPO*/

#define	PF_FORCE_A				0x2857		/*First part of two-word command to force the command-based PF*/
#define	PF_FORCE_B				0x29A3		/*Second part of two-word command to force the command-based PF*/
#define	SWAP_COMM_MODE			0x29BC		/*Change to the communications mode previously configured by changing
														Settings:Configuration:Comm Type in CONFIG_UPDATE_MODE*/
#define	SWAP_TO_I2C				0x29E7		/*Select I2C Fast mode (Settings:Configuration:Comm Type = 8) in data memory and
																							immediately start using I2C.*/
#define	SWAP_TO_SPI				0x7C35		/*Select SPI with CRC mode (Settings:Configuration:Comm Type = 16) in data
																			memory and immediately start using SPI*/
#define	SWAP_TO_HDQ				0x7C40		/*Select HDQ using ALERT pin mode (Settings:Configuration:Comm Type = 3) in
																			data memory and immediately start using HDQ*/



/*************************************************/


/****************Sub-commands with Data************/

#define	DEVICE_NUMBER			0x0001		/*Type:U2, Reports the device number that identifies the product*/
#define	FW_VERSION				0x0002		/*Type:U2, Device Number, Firmware Version, Build Number (Big-Endian format for all)*/
#define	HW_VERSION				0x0003		/*Type:U2, Reports the device hardware version number*/
#define	IROM_SIG				0x0004		/*Type:U2, Calculates and reports the device instruction ROM signature*/
#define	STATIC_CFG_SIG			0x0005		/*Type:U2, The lower 15-bits report the signature of static (noncalibration)
																		configuration data memory*/
#define	PREV_MACWRITE			0x0007		/*Type:U2, Reports the previously written MAC command*/
#define	DROM_SIG				0x0009		/*Type:U2, Calculates and reports the device data ROM signature*/
#define	SECURITY_KEYS			0x0035		/*Type:U2, */
#define	SAVED_PF_STATUS			0x0053		/*Type:U1, Saved Permanent Failure Status*/
#define	MANUFACTURING_STATUS 	0x0057		/*Type:H2, Provides flags for use during manufacturing*/
#define	MANU_DATA				0x0070		/*Type:U1, Manufacturer Data (0-31)*/
#define	DASTATUS1				0x0071		/*Type:I4, voltage & current counts */
#define	DASTATUS2				0x0072		/*Type:I4, voltage & current counts */
#define	DASTATUS3				0x0073		/*Type:I4, voltage & current counts */
#define	DASTATUS4				0x0074		/*Type:I4, voltage & current counts */
#define	DASTATUS5				0x0075		/*Type:I2, VREG18, VSS, Cell Voltage, Cell Temperature, CC Current, Cell & FET Temperature*/
#define	DASTATUS6				0x0076		/*Type:I4, */
#define	DASTATUS7				0x0077		/*Type:I4, */
#define	CUV_SNAPSHOT			0x0080		/*Type:I2, Records the cell voltage measurement made just after the latest CUV event*/
#define	COV_SNAPSHOT			0x0081		/*Type:I2, Records the cell voltage measurement made just after the latest COV event*/
#define	CB_ACTIVE_CELLS			0x0083		/*Type:U2, Cell Balancing Active Cells*/
#define	CB_SET_LVL				0x0084		/*Type:I2, Cell Balancing Set Level*/
#define	CBSTATUS1				0x0085		/*Type:U2, Cell Balancing Present Time*/
#define	CBSTATUS2				0x0086		/*Type:U4, cell total balancing time (1-8)*/
#define	CBSTATUS3				0x0087		/*Type:U4, cell total balancing time (9-16)*/
#define	FET_CONTROL				0x0097		/*Type:H1, Allows host control of individual FET drivers*/
#define	REG12_CONTROL			0x0098		/*Type:H1, Changes voltage regulator settings*/
#define	OTP_WR_CHECK			0x00a0		/*Type:H1, OTP Write Check*/
#define	OTP_WRITE				0x00a1		/*Type:H1, OTP Write*/
#define	READ_CAL1				0xf081		/*Type:I2, */
#define	CAL_CUV					0xf090		/*Type:U2, CUV Threshold Override*/
#define	CAL_COV					0xf091		/*Type:U2, COV Threshold Override*/


/*************************************************/

#endif /* BQ769xx_SUBCOMMANDS_H_ */
