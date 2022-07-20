/*
 * bms_config.h
 *
 *  Created on: 14-Aug-2021
 *      Author: Admin
 *
 */
/******* 16S LFP 100Ah Base Project(0.0.15.x.x) 4 Sense Resistors **************/

#ifndef BMS_CONFIG_H_
#define BMS_CONFIG_H_

/******************BMS Version Info******************/
#define BMS_HW_VERSION							3//"3.4"
#define BMS_SW_VERION							"1.6.10.S"
#define PACK_TYPE								"NMC"
#define BMS_COMMENT								"100Ah Base Project"
#define CLIENT_UNQ_NUMBER						18U 								/*1 Byte, Each client has a unique number assigned by Webber*/
#define BMS_SERIES								2U 								/*1 Byte*/
#define BMS_SOFTWARE_UPDATE						17U								/*1 Byte*/
#define BMS_CONFIG_MODIFY_COUNT					0U 								/*1 Byte*/
#define	BMS_NUMBER								1U 								/*3 Byte*/

/******************Battery Pack Config******************/
#define BMS_MAX_CELL_CAPACITY					16
#define TOTAL_NUMBER_OF_USED_CELL 				16
#define PRESENT_ACTIVE_CELLS					0xFFFF							/*It indicates used cells, out of max cell capacity of the BMS*/

#define BMS_MAX_MILLIAMPERE_HOUR 				100000							/*In milliampere-hour*/

#define CHARGE_CURRENT_THRESHOLD 				100 							/*In mAmp*/
#define DISCHARGE_CURRENT_THRESHOLD 			-250							/*In mAmp*/

#define IDLE_AFTR_CHG_TO_IDLE_VOLT_BASED_SWITCH	3600							/*In mVolt*/ 	/*LFP = 3200, NMC = 3600*/

/******************Cell Over Voltage Macros******************/
#define	COV_FAULT_THRESHOLD						4250							/*In mVolt*/	/*LFP = 3645, NMC = 4245*/
#define	COV_FAULT_TRIGGER_DELAY					1000							/*In mSec*/
#define COV_FAULT_RECOVERY_THRSHLD_1			4230							/*In mVolt*/	/*LFP = 3630, NMC = 4230*/
#define COV_FAULT_RECOVERY_DELAY_1				420000   						/*In mSec*/		//7 min
#define COV_FAULT_RECOVERY_THRSHLD_2			4230							/*In mVolt*/	/*LFP = 3630, NMC = 4230*/
#define COV_FAULT_RECOVERY_DELAY_2				420000   						/*In mSec*/		//7 min

/******************Cell under Voltage Macros******************/
#define	CUV_FAULT_THRESHOLD						2800							/*In mVolt*/	/*LFP = 2500, NMC = 2800*/
#define	CUV_FAULT_TRIGGER_DELAY					3000							/*In mSec*/
#define CUV_FAULT_RECOVERY_THRSHLD_1			3050							/*In mVolt*/	/*LFP = 2800, NMC = 3000*/
#define CUV_FAULT_RECOVERY_DELAY_1				90000   						/*In mSec*/		//1.5 min
#define CUV_FAULT_RECOVERY_THRSHLD_2			3050							/*In mVolt*/	/*LFP = 2800, NMC = 3000*/
#define CUV_FAULT_RECOVERY_DELAY_2				90000   						/*In mSec*/		//1.5 min

/******************Pcak Over Voltage Macros******************/
#define	POV_FAULT_THRESHOLD						68000							/*In mVolt*/	/*LFP = 60000, NMC = 68000*/
#define	POV_FAULT_TRIGGER_DELAY					1000							/*In mSec*/
#define POV_FAULT_RECOVERY_THRSHLD_1			67840							/*In mVolt*/	/*LFP = 57500, NMC = 65600*/
#define POV_FAULT_RECOVERY_DELAY_1				90000   						/*In mSec*/		//1.5 min
#define POV_FAULT_RECOVERY_THRSHLD_2			67840							/*In mVolt*/	/*LFP = 57500, NMC = 65600*/
#define POV_FAULT_RECOVERY_DELAY_2				90000   						/*In mSec*/		//1.5 min

/******************Pcak under Voltage Macros******************/
#define	PUV_FAULT_THRESHOLD						43200							/*In mVolt*/	/*LFP = 40000, NMC = 43200*/
#define	PUV_FAULT_TRIGGER_DELAY					3000							/*In mSec*/
#define PUV_FAULT_RECOVERY_THRSHLD_1			46400							/*In mVolt*/	/*LFP = 41600, NMC = 46400*/
#define PUV_FAULT_RECOVERY_DELAY_1				90000   						/*In mSec*/		//1.5 min
#define PUV_FAULT_RECOVERY_THRSHLD_2			46400							/*In mVolt*/	/*LFP = 41600, NMC = 46400*/
#define PUV_FAULT_RECOVERY_DELAY_2				90000   						/*In mSec*/		//1.5 min

/******************charge termination macros********************/
#define CHG_TERMINATION_MIN_CELL_VOLT                   4170               		/*In mVolt*/	/*LFP = 3430, NMC = 4170*/
#define CHG_TERMINATION_CURRENT_TAPERING_THRSHLD		5000					/*In mAmp*/

/************Cell balancing macros*************/
#define CB_CHG_MAXTH							3600							/*In mVolt, max cell voltage should be above this threshold*/	/*LFP = 3300, NMC = 3600*/
#define CB_CHG_MINTH							3400							/*In mVolt, min cell voltage should be above this threshold*/	/*LFP = 3200, NMC = 3400*/
#define CB_CHG_START_DELTA						15								/*In mVolt, charge state*/	/*LFP = 10, NMC = 15*/
#define CB_CHG_STOP_DELTA						10								/*In mVolt, charge state*/	/*LFP = 5, NMC = 10*/
#define CHG_BALANCE_ON_TIME						6000							/*In mSec, charge state*/
#define CHG_BALANCE_OFF_TIME					1000							/*In mSec, charge state*/

#define CB_IDLE_AFTER_CHG_MAXTH					3600							/*In mVolt, max cell voltage should be above this threshold*/	/*LFP = 3350, NMC = 3600*/
#define CB_IDLE_AFTER_CHG_MINTH					3400							/*In mVolt, min cell voltage should be above this threshold*/	/*LFP = 3200, NMC = 3400*/
#define CB_IDLE_AFTER_CHG_START_DELTA			15								/*In mVolt,*/	/*LFP = 10, NMC = 15*/
#define CB_IDLE_AFTER_CHG_STOP_DELTA			10								/*In mVolt, */	/*LFP = 5, NMC = 10*/
#define IDLE_AFTER_CHG_BALANCE_ON_TIME			6000							/*In mSec, */
#define IDLE_AFTER_CHG_BALANCE_OFF_TIME			1000							/*In mSec, */

/*************Charge under Current Fault Macros***********/
#define CHG_UNDER_CURRENT_MAX_THRSHLD			80								/*In mAmp*/ //NOTE: This should be slightly greater than balance current
#define CHG_UNDER_CURRENT_MIN_THRSHLD			60								/*In mAmp*/
#define CHG_UNDER_CURRENT_FAULT_TRIGGER_DELAY	21000							/*In mSec*/
#define CHG_UNDER_CURRENT_FAULT_RECOVER_DELAY	100000							/*In mSec*/	//This value should be equal to @COV_FAULT_RECOVERY_THRSHLD_1

/*****************Temperature sensor Macros******************/
#define TOTAL_TEMP_SENSOR						7								/*number*/

#define BQ_ADC_LSB_COUNT_ADCIN_MEASUREMENT      0.241   						/*uV*/

#define EXTERNAL_REF_VOLTAGE                 	2481							/*mVolt*/
#define PULL_UP_RESISTOR                        30000							/*ohm*/

#define OTC_FAULT_TRIGGER_THRESHOLD				50								/*In celsius*/
#define OTC_FAULT_TRIGGER_DELAY					5000							/*In mSec*/
#define OTC_FAULT_RECOVERY_THRESHOLD_1			45								/*In celsius*/
#define OTC_FAULT_RECOVERY_THRESHOLD_2			45								/*In celsius*/

#define OTD_FAULT_TRIGGER_THRESHOLD				65								/*In celsius*/
#define OTD_FAULT_TRIGGER_DELAY					5000							/*In mSec*/
#define OTD_FAULT_RECOVERY_THRESHOLD_1			55								/*In celsius*/
#define OTD_FAULT_RECOVERY_THRESHOLD_2			55								/*In celsius*/

#define OTF_FAULT_TRIGGER_THRESHOLD				92								/*In celsius*/
#define OTF_FAULT_TRIGGER_DELAY					5000							/*In mSec*/
#define OTF_FAULT_RECOVERY_THRESHOLD_1			60								/*In celsius*/
#define OTF_FAULT_RECOVERY_THRESHOLD_2			60								/*In celsius*/

#define UTF_FAULT_TRIGGER_THRESHOLD				-20								/*In celsius*/
#define UTF_FAULT_TRIGGER_DELAY					5000							/*In mSec*/
#define UTF_FAULT_RECOVERY_THRESHOLD_1			-10								/*In celsius*/
#define UTF_FAULT_RECOVERY_THRESHOLD_2			-10								/*In celsius*/

#define UTC_FAULT_TRIGGER_THRESHOLD				0								/*In celsius*/
#define UTC_FAULT_TRIGGER_DELAY					5000							/*In mSec*/
#define UTC_FAULT_RECOVERY_THRESHOLD_1			5								/*In celsius*/
#define UTC_FAULT_RECOVERY_THRESHOLD_2			5								/*In celsius*/

#define UTD_FAULT_TRIGGER_THRESHOLD				0								/*In celsius*/
#define UTD_FAULT_TRIGGER_DELAY					5000							/*In mSec*/
#define UTD_FAULT_RECOVERY_THRESHOLD_1			5								/*In celsius*/
#define UTD_FAULT_RECOVERY_THRESHOLD_2			5								/*In celsius*/

/***************************BMS voltage and current Config***************************/
#define BMS_USER_AMP                            10                             	/*In mAmp*/
#define BMS_USER_VOLT                           10                             	/*in mVolt*/
#define BMS_SENS_RESISTOR_VALUE                 4                              	/* 1/x mAmp format*/

/*****************BMS feature Macros***************/
#define FEATURE_ENABLE                     		1
#define FEATURE_DISABLE                    		0

#define OLED_DISPLAY_FEATURE_STATUS             FEATURE_DISABLE
#define	CAN_PROTOCOL_FEATURE_STATUS             FEATURE_ENABLE
#define UART_DATA_TRANSFER_STATUS				FEATURE_ENABLE

#if (UART_DATA_TRANSFER_STATUS == FEATURE_ENABLE)	/*If UART serial print is enabled then disable the BLE feature*/
#define BLUETOOTH_FEATURE_STATUS				FEATURE_DISABLE
#elif
#define BLUETOOTH_FEATURE_STATUS				FEATURE_ENABLE
#endif
#define BODY_DIODE_FEATURE_STATUS             	FEATURE_ENABLE
#define ADC_SCAN_ALERT_FEATUERE					FEATURE_DISABLE
#define WEBBER_MATLAB_SERIAL_APP				FEATURE_ENABLE

/*****************AFE OTP related Macros***************/
#define OTP_PROGRAMMED                          1
#define OTP_NOT_PROGRAMMED                      0
#define OTP_PROGRAM_STATUS                      OTP_PROGRAMMED                 	/*1 means OTP is written, 0 means OTP is not written*/

/*****************EEPROM related Macros***************/
#define CYCLE_COUNT_EEPROM_UPDATE_THRESHOLD		10								/*In number*/

#define ALERT_BASED_FAULT_RECOVERY_DELAY		7000							/*In mSec*/

#define CHARGE_ALLOW_DURING_CUV_FAULT_ON_DURATION	0							/*in mSec*/
#define CHARGE_ALLOW_DURING_CUV_FAULT_OFF_DURATION	5000						/*in mSec*/

/*****************BMS current rating***************/
#define CURRENT_CONTACTOR						0
#define CURRENT_75A								1
#define CURRENT_60A								2

#define BMS_CURRENT_CAPACITY					CURRENT_60A


/*------------------ Macros below are not needed to be changed for every project ------------------*/

/***********************user command process Macros***************************/
#define USER_COMMAND_LENGTH                     17                          	/*byte*/
#define USER_COMMAND_CONFIG_UPDATE_MODE_TIMEOUT 600000                      	/*mSec*/

#define USER_COMMAND_START_BYTE					254

#if(BMS_CURRENT_CAPACITY == CURRENT_75A)
#define USER_COMMAND_BMS_ADDRESS                15                          	/*ID*/
#elif(BMS_CURRENT_CAPACITY == CURRENT_60A)
#define USER_COMMAND_BMS_ADDRESS                14                          	/*ID*/
#elif(BMS_CURRENT_CAPACITY == CURRENT_CONTACTOR)
#define USER_COMMAND_BMS_ADDRESS                16                          	/*ID*/
#endif

#define USER_COMMAND_ORIGIN_ADDRESS				30
#define USER_COMMAND_END_BYTE_2					254
#define USER_COMMAND_END_BYTE_1					13
#define USER_COMMAND_END_BYTE_0					10

#define USER_COMMAND_CONFIG_UPDATE_SUB_FUNCTION_NUMBER	13

#define PRODUCTION_DATA_INTIGRITY				87								/*Number*/

/******************BQ769xx protection Macros******************/
#define TOTAL_NUMBER_OF_BMS_FAULT               23								/*In Number*/
#define BQ_PROT_RECOVERY_TIME					90000							/*In mSec, this macro is used for OTC, OTD, OTF, UTC, UTD*/
#define BQ_ALERT_TIMEOUT_DELAY					10000							/*In mSec*/

/******Global variables of state change(ex: charge to discharge or discharge to charge)********/
#define STATE_CHANGE_LOOP_COUNT 				3
#define CHG_TO_IDLE_WAIT_TIME					172800000						/*In mSec*/		//48 hrs
#define IDLE_AFTR_CHG_BALANCE_OFF_TIME			172800000						/*In mSec*/		//48 hrs
#define IDLE_AFTR_CHG_TO_IDLE_TIME_BASED_SWITCH	176400000						/*In mSec*/		//49 hrs

/*******************BMS accumulated charge offset Macros**********************/
#define BMS_ACCUMULATED_CHARGE_BOARD_OFFSET     7                               /*In mAh*/
#define BMS_ACCUMULATED_CHARGE_OFFSET_TIME      3600                            /*In Sec*/

/************Cell voltage filter macros*************/
#define MAX_NO_OF_FILTER_FOR_EACH_CELL			3								/*In counts*/
#define MIN_FILTER_VOLTAGE_THRESHOLD			10								/*in mVolt*/
#define MAX_FILTER_VOLTAGE_THRESHOLD			500								/*in mVolt*/

/**************Body Diode protection************/
#define	CHG_FET_BODY_DIODE_THRESHOLD			(DISCHARGE_CURRENT_THRESHOLD)	/*In mAmp*/
#define CHG_FET_BODY_DIODE_TRIGGER_DELAY		500								/*In mSec*/
#define	DSG_FET_BODY_DIODE_THRESHOLD			(CHARGE_CURRENT_THRESHOLD)		/*In mAmp*/
#define DSG_FET_BODY_DIODE_TRIGGER_DELAY		500								/*In mSec*/

/******************permanent fail buzzer Macros******************/
#define PF_BUZZER_ON_TIME						1000							/*In mSec*/
#define PF_BUZZER_OFF_TIME						10000							/*In mSec*/

/******************BQ reset Timeout Macros****************/
#define BQ_SHTDWN_TIMEOUT                       10000                          	/*In mSec*/

/*****************BMS Loop Speed related Macros***************/
#define CORE_RUN_MODE_LOOP_SPEED				500								/*In mSec, current application loop Speed */
#define CORE_RUN_MODE_BQ_BALANCE_MODE			500								/*In mSec*/
#define CORE_RUN_MODE_BQ_SLEEP_LOOP_SPEED		1000							/*In mSec*/

/*****************Terminal Print related Macros***************/
#define TERMINAL_PRINT_DELAY 					1000							/*In mSec*/

/*****************I2C related Macros***************/
#define I2C_INSTANCE 							0
#define SLAVE_ADDRESS 							0x10

#endif /* BMS_CONFIG_H_ */
