/*
 * bms_config.h
 *
 *  Created on: 14-Aug-2021
 *      Author: jyoti.ranjan@webberec.com
 *
 */
/******* 16S NMC 60Ah Base Project(0.0.22.x) 4 Sense Resistors **************/

#ifndef BMS_CONFIG_H_
#define BMS_CONFIG_H_

/******************BMS Version Info******************/
#define BMS_HW_VERSION							25				/*2 Byte*/

#define BMS_SW_VERSION_MAJOR					3				/*1 Byte*/
#define BMS_SW_VERSION_MINOR					0				/*1 Byte*/
#define BMS_SW_VERSION_PATCH					0				/*2 Byte*/	/*Bug Fix Count*/
#define BMS_SW_VERSION_FEATURE					6				/*1 Byte*/
#define BMS_SW_VERSION_STATUS					'S'				/*1 Byte*/	/*s: Stable, D: Developing Stage*/

#define CLIENT_UNQ_NUMBER						0U 								/*2 Byte, Each client has a unique number assigned by Webber*/
#define BMS_SERIES								4U 								/*1 Byte*/
#define BMS_SOFTWARE_UPDATE						31U								/*2 Byte*/
#define BMS_CONFIG_MODIFY_COUNT					0U 								/*1 Byte*/
#define BMS_FIRMWARE_MINOR_UPDATE				3U								/*1 Byte*/

/******************Battery Pack Config******************/
#define BMS_MAX_CELL_CAPACITY					16
#define TOTAL_NUMBER_OF_USED_CELL 				16
#define PRESENT_ACTIVE_CELLS					0xFFFF							/*It indicates used cells, out of max cell capacity of the BMS*/

#define BMS_MAX_MILLIAMPERE_HOUR 				60000							/*In milliampere-hour*/

#define CHARGE_CURRENT_THRESHOLD 				100 							/*In mAmp*/
#define DISCHARGE_CURRENT_THRESHOLD 			-250							/*In mAmp*/

#define IDLE_AFTR_CHG_TO_IDLE_VOLT_BASED_SWITCH	3600							/*In mVolt*/ 	/*LFP = 3200, NMC = 3600*/

/*****************BMS current rating***************/
#define CURRENT_CONTACTOR						0
#define CURRENT_75A								1
#define CURRENT_60A								2

#define BMS_CURRENT_CAPACITY					CURRENT_60A

/******************Cell Over Voltage Macros******************/
#define	COV_FAULT_THRESHOLD						4245							/*In mVolt*/	/*LFP = 3645, NMC = 4245*/
#define	COV_FAULT_TRIGGER_DELAY					1000							/*In mSec*/
#define COV_FAULT_RECOVERY_THRSHLD_1			4230							/*In mVolt*/	/*LFP = 3630, NMC = 4230*/
#define COV_FAULT_RECOVERY_DELAY_1				420000   						/*In mSec*/		//7 min
#define COV_FAULT_RECOVERY_THRSHLD_2			4230							/*In mVolt*/	/*LFP = 3630, NMC = 4230*/
#define COV_FAULT_RECOVERY_DELAY_2				420000   						/*In mSec*/		//7 min

/******************Cell under Voltage Macros******************/
#define	CUV_FAULT_THRESHOLD						2800							/*In mVolt*/	/*LFP = 2500, NMC = 2800*/
#define	CUV_FAULT_TRIGGER_DELAY					3000							/*In mSec*/
#define CUV_FAULT_RECOVERY_THRSHLD_1			3000							/*In mVolt*/	/*LFP = 2800, NMC = 3000*/
#define CUV_FAULT_RECOVERY_DELAY_1				90000   						/*In mSec*/		//1.5 min
#define CUV_FAULT_RECOVERY_THRSHLD_2			3000							/*In mVolt*/	/*LFP = 2800, NMC = 3000*/
#define CUV_FAULT_RECOVERY_DELAY_2				90000   						/*In mSec*/		//1.5 min

/******************Pcak Over Voltage Macros******************/
#define	POV_FAULT_THRESHOLD						68000//57600							/*In mVolt*/	/*LFP = 60000, NMC = 68000*/
#define	POV_FAULT_TRIGGER_DELAY					1000							/*In mSec*/
#define POV_FAULT_RECOVERY_THRSHLD_1			65600//56800							/*In mVolt*/	/*LFP = 57500, NMC = 65600*/
#define POV_FAULT_RECOVERY_DELAY_1				90000   						/*In mSec*/		//1.5 min
#define POV_FAULT_RECOVERY_THRSHLD_2			65600//56800							/*In mVolt*/	/*LFP = 57500, NMC = 65600*/
#define POV_FAULT_RECOVERY_DELAY_2				90000   						/*In mSec*/		//1.5 min

/******************Pcak under Voltage Macros******************/
#define	PUV_FAULT_THRESHOLD						43200//40000							/*In mVolt*/	/*LFP = 40000, NMC = 43200*/
#define	PUV_FAULT_TRIGGER_DELAY					3000							/*In mSec*/
#define PUV_FAULT_RECOVERY_THRSHLD_1			46400//41600							/*In mVolt*/	/*LFP = 41600, NMC = 46400*/
#define PUV_FAULT_RECOVERY_DELAY_1				90000   						/*In mSec*/		//1.5 min
#define PUV_FAULT_RECOVERY_THRSHLD_2			46400//41600							/*In mVolt*/	/*LFP = 41600, NMC = 46400*/
#define PUV_FAULT_RECOVERY_DELAY_2				90000   						/*In mSec*/		//1.5 min

#define	PUV_DOD_CONTROL_FAULT_THRESHOLD				(PUV_FAULT_THRESHOLD + (300 * TOTAL_NUMBER_OF_USED_CELL))				/*In mVolt*/
#define	PUV_DOD_CONTROL_FAULT_TRIGGER_DELAY			3000							/*In mSec*/
#define PUV_DOD_CONTROL_FAULT_RECOVERY_THRSHLD_1	(PUV_FAULT_RECOVERY_THRSHLD_1 + (300 * TOTAL_NUMBER_OF_USED_CELL))	/*In mVolt*/
#define PUV_DOD_CONTROL_FAULT_RECOVERY_DELAY_1		90000   						/*In mSec*/
#define PUV_DOD_CONTROL_FAULT_RECOVERY_THRSHLD_2	(PUV_FAULT_RECOVERY_THRSHLD_1 + (300 * TOTAL_NUMBER_OF_USED_CELL))	/*In mVolt*/
#define PUV_DOD_CONTROL_FAULT_RECOVERY_DELAY_2		90000   						/*In mSec*/

/******************Over Current protection Macros******************/
#define	OCC_L1_FAULT_THRESHOLD					80000							/*In mAmp*/
#define	OCC_L1_FAULT_TRIGGER_DELAY				30000							/*In mSec*/
#define OCC_L1_FAULT_RECOVERY_THRSHLD_1			CHARGE_CURRENT_THRESHOLD		/*In mAmp*/
#define OCC_L1_FAULT_RECOVERY_DELAY_1			90000   						/*In mSec*/		//1.5 min
#define OCC_L1_FAULT_RECOVERY_THRSHLD_2			CHARGE_CURRENT_THRESHOLD		/*In mAmp*/
#define OCC_L1_FAULT_RECOVERY_DELAY_2			90000   						/*In mSec*/		//1.5 min

/******************charge termination macros********************/
#define CHG_TERMINATION_MIN_CELL_VOLT                   4175               		/*In mVolt*/	/*LFP = 3430, NMC = 4170*/
#define CHG_TERMINATION_CURRENT_TAPERING_THRSHLD		4000					/*In mAmp*/
#define CHG_TERMINATION_TRIGGER_DELAY                   3000                    /*In mSec*/

#define CHG_TERMINATION_AH_BASED_CAPACITY_THR			(BMS_MAX_MILLIAMPERE_HOUR + 1000)					/*In mAh*/

/************Cell balancing macros*************/
#define CB_CHG_MAXTH							3600							/*In mVolt, max cell voltage should be above this threshold*/	/*LFP = 3300, NMC = 3600*/
#define CB_CHG_MINTH							3400							/*In mVolt, min cell voltage should be above this threshold*/	/*LFP = 3200, NMC = 3400*/
#define CB_CHG_START_DELTA						15								/*In mVolt, charge state*/	/*LFP = 10, NMC = 15*/
#define CB_CHG_STOP_DELTA						10								/*In mVolt, charge state*/	/*LFP = 5, NMC = 10*/
#define CHG_BALANCE_ON_TIME						6000							/*In mSec, charge state*/
#define CHG_BALANCE_OFF_TIME					1000							/*In mSec, charge state*/

#if 0
#define CB_IDLE_AFTER_CHG_MAXTH					3600							/*In mVolt, max cell voltage should be above this threshold*/	/*LFP = 3350, NMC = 3600*/
#define CB_IDLE_AFTER_CHG_MINTH					3400							/*In mVolt, min cell voltage should be above this threshold*/	/*LFP = 3200, NMC = 3400*/
#define CB_IDLE_AFTER_CHG_START_DELTA			15								/*In mVolt,*/	/*LFP = 10, NMC = 15*/
#define CB_IDLE_AFTER_CHG_STOP_DELTA			10								/*In mVolt, */	/*LFP = 5, NMC = 10*/
#define IDLE_AFTER_CHG_BALANCE_ON_TIME			6000							/*In mSec, */
#define IDLE_AFTER_CHG_BALANCE_OFF_TIME			1000							/*In mSec, */
#endif
/*************************Temperature fault related Macros*************************/
#define OTC_FAULT_TRIGGER_THRESHOLD				55								/*In celsius*/
#define OTC_FAULT_TRIGGER_DELAY					5000							/*In mSec*/
#define OTC_FAULT_RECOVERY_THRESHOLD_1			50								/*In celsius*/
#define OTC_FAULT_RECOVERY_THRESHOLD_2			50								/*In celsius*/

#define OTD_FAULT_TRIGGER_THRESHOLD				60								/*In celsius*/
#define OTD_FAULT_TRIGGER_DELAY					5000							/*In mSec*/
#define OTD_FAULT_RECOVERY_THRESHOLD_1			55								/*In celsius*/
#define OTD_FAULT_RECOVERY_THRESHOLD_2			55								/*In celsius*/

#define OTF_FAULT_TRIGGER_THRESHOLD				90								/*In celsius*/
#define OTF_FAULT_TRIGGER_DELAY					5000							/*In mSec*/
#define OTF_FAULT_RECOVERY_THRESHOLD_1			70								/*In celsius*/
#define OTF_FAULT_RECOVERY_THRESHOLD_2			70								/*In celsius*/

#define UTF_FAULT_TRIGGER_THRESHOLD				-20								/*In celsius*/
#define UTF_FAULT_TRIGGER_DELAY					5000							/*In mSec*/
#define UTF_FAULT_RECOVERY_THRESHOLD_1			-10								/*In celsius*/
#define UTF_FAULT_RECOVERY_THRESHOLD_2			-10								/*In celsius*/

#define UTC_FAULT_TRIGGER_THRESHOLD				-5								/*In celsius*/
#define UTC_FAULT_TRIGGER_DELAY					5000							/*In mSec*/
#define UTC_FAULT_RECOVERY_THRESHOLD_1			-3								/*In celsius*/
#define UTC_FAULT_RECOVERY_THRESHOLD_2			-3								/*In celsius*/

#define UTD_FAULT_TRIGGER_THRESHOLD				-10								/*In celsius*/
#define UTD_FAULT_TRIGGER_DELAY					5000							/*In mSec*/
#define UTD_FAULT_RECOVERY_THRESHOLD_1			-5								/*In celsius*/
#define UTD_FAULT_RECOVERY_THRESHOLD_2			-5								/*In celsius*/

/***********************CAN based Charger Macros**************************/
#define	CAN_CHGR_DEFAULT_SET_CURRENT			20		/*In 0.1 mAmp*/

#define CV_SET_VOLTAGE_AT_MAX_CELL          	54960           /*In mVolt*/	/*For LFP: 54960 & for NMC: 67360*/
#define CV_SET_VOLTAGE_AT_MIN_CELL          	54240           /*In mVolt*/	/*For LFP: 54240 & for NMC: 67200*/
#define CHARGER_DEFAULT_MAX_CURRENT         	15000           /*In mAmp*/

#define CHARGE_ALLOW_ON_DURATION				25000						/*in mSec*/
#define CHARGE_ALLOW_OFF_DURATION				20000						/*in mSec*/

/*****************BMS feature Macros***************/
#define FEATURE_ENABLE                     		1
#define FEATURE_DISABLE                    		0

#define ADC_SCAN_ALERT_FEATUERE					FEATURE_DISABLE
#define BODY_DIODE_FEATURE_STATUS             	FEATURE_ENABLE
#define	CAN_PROTOCOL_FEATURE_STATUS             FEATURE_ENABLE
#define MICRO_SD_CARD_FEATURE_STATUS			FEATURE_ENABLE
#define OLED_DISPLAY_FEATURE_STATUS             FEATURE_DISABLE
#define SOP_TABLE_FEATURE_STATUS				FEATURE_DISABLE
#define WEBBER_MATLAB_SERIAL_APP				FEATURE_ENABLE
#define NON_CAN_BASED_CHARGER_FAULT				FEATURE_DISABLE
#define DOD_CONTROL_PUV_FEATURE					FEATURE_DISABLE
#define CC_CV_LOOP_FEATURE						FEATURE_DISABLE
#define REVERSE_CURRENT_FAULT_FEATURE			FEATURE_ENABLE
#define IGITION_ASSERT_ENABLE_FEATURE			FEATURE_DISABLE

#if (SOP_TABLE_FEATURE_STATUS == FEATURE_ENABLE)
/****************SOP Table related Macros****************/
#define SOP_LEVEL_1_THR							-65000
#define SOP_LEVEL_1_RECOVERY_LT					-500
#define SOP_LEVEL_1_RECOVERY_HT					-500
#define SOP_LEVEL_1_TRG_DELAY_LT				30000	/*@LT: Low temperature*/
#define SOP_LEVEL_1_TRG_DELAY_HT				30000	/*@HT: High temperature*/

#define SOP_LEVEL_2_THR							-70000
#define SOP_LEVEL_2_RECOVERY_LT					-500
#define SOP_LEVEL_2_RECOVERY_HT					-500
#define SOP_LEVEL_2_TRG_DELAY_LT				10000
#define SOP_LEVEL_2_TRG_DELAY_HT				10000
#endif /*SOP_TABLE_FEATURE_STATUS*/

/*****************AFE OTP related Macros***************/
#define OTP_PROGRAMMED                          1
#define OTP_NOT_PROGRAMMED                      0
#define OTP_PROGRAM_STATUS                      OTP_PROGRAMMED                 	/*1 means OTP is written, 0 means OTP is not written*/

/***************************Thermal Runaway Config***************************/
#define THERMAL_RUNAWAY_MAX_TEMP_THRSHLD		70								/*In Degree Celsius*/
#define THERMAL_RUNAWAY_DELTA_TEMP_THR			15								/*In Degree Celsius*/
#define THERMAL_RUNAWAY_RECOVERY_THRESHOLD		55								/*In Degree Celsius*/
#define THERMAL_RUNAWAY_TRIGGER_DELAY			60000							/*In mSeconds*/
#define THERMAL_RUNAWAY_RECOVERY_DELAY			120000							/*In mSeconds*/

#define HIGH_TEMP_INDICATION_TRGR_THRSHLD		60							/*In Degree Celsius*/
#define HIGH_TEMP_INDICATION_TRGR_DELAY			60000						/*In mSeconds*/
#define HIGH_TEMP_INDICATION_RECOVERY_THRSHLD	58							/*In Degree Celsius*/

/****************Failure sensor warning section start**********************/
#define TEMPERATURE_SENSOR_WARNING_MAX_IGNORE 		2		/*In Number of sensor*/
#define TEMPERATURE_SENSOR_WARNING_TRIGGER_DELAY	3000	/*In mSec*/
#define TEMPERATURE_SENSOR_WARNING_RECOVERY_DELAY	90000	/*In mSec*/

#define FAILURE_SENSOR_ABSOLUTE_VALUE                   -15     /*In Degree*/
#define FAILURE_SENSOR_NEGATIVE_FLUCTUATION_ACCM_THR    8       /*In Degree*/
#define FAILURE_SENSOR_RECOVERY_OFFSET_WITH_MAX_CELL    4       /*In Degree*/
#define FAILURE_SENSOR_RING_BUFFER_LOOP_COUNT           6

/***************************BMS voltage and current Config***************************/
#define BMS_USER_AMP                            10                             	/*In mAmp*/
#define BMS_USER_VOLT                           10                             	/*in mVolt*/
#define BMS_SENS_RESISTOR_VALUE                 4                              	/* 1/x mOhm format*/

/*------------------ Macros below are not needed to be changed for every project ------------------*/

/*******************Both FET turn OFF during alert related macros*********************/
#define ALERT_BASED_FAULT_RECOVERY_DELAY		7000							/*In mSec*/

/*****************EEPROM related Macros***************/
#define CYCLE_COUNT_EEPROM_UPDATE_THRESHOLD		5								/*In number*/

/*****************SD Card related Macros***************/
/*#define SD_CARD_UPDATE_LOOP_SPEED				1000*/	/*In mSec*/
#define SD_CARD_BACKUP_TOTAL_DAYS				60		/*In days*/
#define SD_CARD_RETRY_DELAY						120000	/*In mSec*/

/*****************Temperature sensor Macros******************/
#define TOTAL_TEMP_SENSOR						7								/*number*/
#define BQ_ADC_LSB_COUNT_ADCIN_MEASUREMENT      0.241   						/*uV*/
#define EXTERNAL_REF_VOLTAGE                 	2481							/*mVolt*/
#define PULL_UP_RESISTOR                        30000							/*ohm*/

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

/***********************user CAN command process Macros***************************/
#define CAN_BASED_CONFIG_UPDATE_TOTAL_FRAME				12			/*In number*/
#define CAN_BASED_CONFIG_UPDATE_FRAME_RECEIVE_TIMEOUT	600000		/*In mSec*/

/******************BQ769xx protection Macros******************/
//#define TOTAL_NUMBER_OF_BMS_FAULT               23								/*In Number*/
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
