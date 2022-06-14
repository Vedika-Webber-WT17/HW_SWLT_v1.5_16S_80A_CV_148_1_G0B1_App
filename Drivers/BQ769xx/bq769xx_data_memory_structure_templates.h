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

#ifndef BQ769xx_STRUCTURETEMPLATES_H_
#define BQ769xx_STRUCTURETEMPLATES_H_

#include <stdint.h>

// NOTE:Total data memory structure size is 333 Byte

/*****************************************************
*					CLASS:CALIBRATION				 *
*****************************************************/

/***SUBCLASS:VOLTAGE - 40byte**/
typedef struct
{
	int16_t cell_1_Gain ;					/*TYPE:I2, Cell 1 Gain*/
	int16_t cell_2_Gain ;					/*TYPE:I2, Cell 2 Gain*/
	int16_t cell_3_Gain ;					/*TYPE:I2, Cell 3 Gain*/
	int16_t cell_4_Gain ;					/*TYPE:I2, Cell 4 Gain*/
	int16_t cell_5_Gain ;					/*TYPE:I2, Cell 5 Gain*/
	int16_t cell_6_Gain ;					/*TYPE:I2, Cell 6 Gain*/
	int16_t cell_7_Gain ;					/*TYPE:I2, Cell 7 Gain*/
	int16_t cell_8_Gain ;					/*TYPE:I2, Cell 8 Gain*/
	int16_t cell_9_Gain ;					/*TYPE:I2, Cell 9 Gain*/
	int16_t cell_10_Gain ;					/*TYPE:I2, Cell 10 Gain*/
	int16_t cell_11_Gain ;					/*TYPE:I2, Cell 11 Gain*/
	int16_t cell_12_Gain ;					/*TYPE:I2, Cell 12 Gain*/
	int16_t cell_13_Gain ;					/*TYPE:I2, Cell 13 Gain*/
	int16_t cell_14_Gain ;					/*TYPE:I2, Cell 14 Gain*/
	int16_t cell_15_Gain ;					/*TYPE:I2, Cell 15 Gain*/
	int16_t cell_16_Gain ;					/*TYPE:I2, Cell 16 Gain*/
	uint16_t cell_Pack_Gain ;				/*TYPE:U2, Pack Gain*/
	uint16_t cell_TOS_Gain ;				/*TYPE:U2, TOS Gain*/
	uint16_t cell_LD_Gain ;					/*TYPE:U2, LD Gain*/
	int16_t cell_ADC_Gain ;					/*TYPE:I2, ADC Gain*/
} Struct_Calibration_Voltage;

/***SUBCLASS:CURRENT -8byte***/
typedef struct
{
	float  CC_gain;						/*TYPE:F4, CC Gain*/
	float  capacityGain;				/*TYPE:F4, Capacity Gain*/
} Struct_Calibration_Current;

/***SUBCLASS:VCELL_OFFSET -2byte***/
typedef struct
{
	int16_t  VCellOffset;				/*TYPE:I2, Vcell Offset*/
} Struct_Calibration_VCellOffset;

/***SUBCLASS:CURRENT_OFFSET-4byte***/
typedef struct
{
	uint16_t CC_OffsetSamples;			/*TYPE:U2, Coulomb Counter Offset Samples*/
	int16_t  boardOffset;				/*TYPE:I2, Board Offset*/
} Struct_Calibration_Current_Offset;

/***SUBCLASS:TEMPERATURE - 10 byte***/
typedef struct
{
	int8_t internalTempOffset;			/*TYPE:I1, Internal Temp Offset*/
	int8_t CFETOFF_TempOffset; 			/*TYPE:I1, CFETOFF Temp Offset*/
	int8_t DFETOFF_TempOffset;			/*TYPE:I1, DFETOFF Temp Offset*/
	int8_t alertTempOffset;				/*TYPE:I1, ALERT Temp Offset*/
	int8_t TS1_TempOffset;				/*TYPE:I1, TS1 Temp Offset*/
	int8_t TS2_TempOffset;				/*TYPE:I1, TS2 Temp Offset*/
	int8_t TS3_TempOffset;				/*TYPE:I1, TS3 Temp Offset*/
	int8_t HDQ_TempOffset;				/*TYPE:I1, HDQ Temp Offset*/
	int8_t DCHG_TempOffset;				/*TYPE:I1, DCHG Temp Offset*/
	int8_t DDHG_TempOffset;				/*TYPE:I1, DDHG Temp Offset*/
} Struct_Calibration_Temperature;

/***SUBCLASS:INT_TEMP_MODEL (INTERNAL TEMPERATURE MODEL) - 8 byte***/
typedef struct
{
	int16_t gain;						/*TYPE:I2, Int Gain*/
	int16_t baseOffset; 				/*TYPE:I2, Int base offset*/
	int16_t max_AD;						/*TYPE:I2, Int Maximum AD*/
	int16_t maxTemp;					/*TYPE:I2, Int Maximum Temp*/
} Struct_Calibration_IntTempModel;

/***SUBCLASS:INT_18K_TEMP_MODEL (18K TEMPERATURE MODEL) - 20 byte***/
typedef struct
{
	int16_t coeff_a1;					/*TYPE:I2, Coeff a1*/
	int16_t coeff_a2;					/*TYPE:I2, Coeff a2*/
	int16_t coeff_a3;					/*TYPE:I2, Coeff a3*/
	int16_t coeff_a4;					/*TYPE:I2, Coeff a4*/
	int16_t coeff_a5;					/*TYPE:I2, Coeff a5*/
	int16_t coeff_b1;					/*TYPE:I2, Coeff b1*/
	int16_t coeff_b2;					/*TYPE:I2, Coeff b2*/
	int16_t coeff_b3;					/*TYPE:I2, Coeff b3*/
	int16_t coeff_b4;					/*TYPE:I2, Coeff b4*/
	/*byte gap*/
	int16_t coeff_ADC0;					/*TYPE:I2, Coeff Adc0*/
} Struct_Calibration_18K_TempModel;

/***SUBCLASS:INT_180K_TEMP_MODEL (180K TEMPERATURE MODEL) - 20 byte***/
typedef struct
{
	int16_t coeff_a1;					/*TYPE:I2, Coeff a1*/
	int16_t coeff_a2;					/*TYPE:I2, Coeff a2*/
	int16_t coeff_a3;					/*TYPE:I2, Coeff a3*/
	int16_t coeff_a4;					/*TYPE:I2, Coeff a4*/
	int16_t coeff_a5;					/*TYPE:I2, Coeff a5*/
	int16_t coeff_b1;					/*TYPE:I2, Coeff b1*/
	int16_t coeff_b2;					/*TYPE:I2, Coeff b2*/
	int16_t coeff_b3;					/*TYPE:I2, Coeff b3*/
	int16_t coeff_b4;					/*TYPE:I2, Coeff b4*/
	/*byte gap*/
	int16_t coeff_ADC0;					/*TYPE:I2, Coeff Adc0*/
} Struct_Calibration_180K_TempModel;

/***SUBCLASS:CUSTOM_TEMP_MODEL (CUSTOM TEMPERATURE MODEL) - 22 byte***/
typedef struct
{
	int16_t coeff_a1;					/*TYPE:I2, Coeff a1*/
	int16_t coeff_a2;					/*TYPE:I2, Coeff a2*/
	int16_t coeff_a3;					/*TYPE:I2, Coeff a3*/
	int16_t coeff_a4;					/*TYPE:I2, Coeff a4*/
	int16_t coeff_a5;					/*TYPE:I2, Coeff a5*/
	int16_t coeff_b1;					/*TYPE:I2, Coeff b1*/
	int16_t coeff_b2;					/*TYPE:I2, Coeff b2*/
	int16_t coeff_b3;					/*TYPE:I2, Coeff b3*/
	int16_t coeff_b4;					/*TYPE:I2, Coeff b4*/
	int16_t Rc_0;						/*TYPE:I2, Rc0*/
	int16_t coeff_ADC0;					/*TYPE:I2, Coeff Adc0*/
} Struct_Calibration_Custom_TempModel;

/***SUBCLASS:CURRENT_DEADBAND -1byte***/
typedef struct
{
	uint8_t  CC_DeadBand;					/*TYPE:U1, Coulomb Counter Deadband*/
} Struct_Calibration_CurrentDeadBand;

/***SUBCLASS:CUV -2byte***/
typedef struct
{
	uint16_t  CUV_ThresholdOverride;					/*TYPE:U2, CUV Threshold Override */
} Struct_Calibration_CUV;

/***SUBCLASS:COV -2byte***/
typedef struct
{
	uint16_t  COV_ThresholdOverride;					/*TYPE:U2, COV Threshold Override */
} Struct_Calibration_COV;

/*****************************************************
*					CLASS:SETTING					 *
*****************************************************/

/***SUBCLASS:FUSE -3byte***/
typedef struct
{
	int16_t  minBlowFuseVoltage;			/*TYPE:I2, Minimum Blow Fuse Voltage */
	uint8_t  fuseBlowTimeout;				/*TYPE:U1, Fuse Blow Timeout */
} Struct_Settings_Fuse;

/***SUBCLASS:CONFIGURATION -22byte***/
typedef struct
{
	uint16_t powerConfig;					/*TYPE:H2, Power Configuration */
	uint8_t  REG12_Config;					/*TYPE:H1, REG12 Configuration */
	uint8_t  REG0_Config;					/*TYPE:H1, REG0 Configuration */
	uint8_t  HWD_RegulatorOptions;			/*TYPE:H1, HWD Regulator Options */
	uint8_t  commType;						/*TYPE:U1, Common Type */
	uint8_t  I2C_Address;					/*TYPE:U1, I2C Address */
			/* byte gap*/
	uint8_t  SPI_Configuration;				/*TYPE:H1, SPI Configuration */
	uint8_t  commIdleTime;					/*TYPE:U1, Common Idle Time */
			/* byte gap*/
	uint8_t  CFETOFF_PinConfig;				/*TYPE:H1, CFETOFF Pin Configuration*/
	uint8_t  DFETOFF_PinConfig;				/*TYPE:H1, DFETOFF Pin Configuration*/
	uint8_t  alertPinConfig;				/*TYPE:H1, ALERT Pin Configuration*/
	uint8_t  TS1_Config;					/*TYPE:H1, TS1 Configuration */
	uint8_t  TS2_Config;					/*TYPE:H1, TS2 Configuration */
	uint8_t  TS3_Config;					/*TYPE:H1, TS3 Configuration */
	uint8_t  HDQ_PinConfig;					/*TYPE:H1, HDQ Pin Configuration */
	uint8_t  DCHG_PinConfig;				/*TYPE:H1, DCHG Pin Configuration */
	uint8_t  DDSG_PinConfig;				/*TYPE:H1, DDSG Pin Configuration */
	uint8_t  DA_Configuration;				/*TYPE:H1, DA Configuration */
	uint16_t vCell_Mode;					/*TYPE:H2, Vcell Mode */
			/* byte gap*/
	uint8_t  CC3_Samples;					/*TYPE:U1, CC3 Samples */
} Struct_Settings_Configuration;


/*Bit field of @setting_Configuration_Struct members are represented below*/
	/*powerConfig  bit fields*/
	#define LOOP_SLOW_0 		2
	#define LOOP_SLOW_1 		3
	#define CB_LOOP_SLOW_0		4
	#define CB_LOOP_SLOW_1		5
	#define FASTADC				6
	#define OTSD				7
	#define SLEEP				8
	#define DPSLP_LFO			9
	#define DPSLP_LDO			10
	#define DPSLP_PD			11
	#define SHUT_TS2			12
	#define	DPSLP_OT			13
	/*REG12_Config bit fields*/
	#define REG1_EN				0
	#define	REG1V_0				1
	#define REG1V_1				2
	#define REG1V_2				3
	#define REG2_EN				4
	#define	REG2V_0				5
	#define REG2V_1				6
	#define REG2V_2				7
	/*REG0_Config bit fields*/
	#define REG0_EN				0
	/* HWD Regulator Options bit fields*/
	#define TOGGLE_TIME_0 		0
	#define TOGGLE_TIME_1 		1
	#define TOGGLE_TIME_2 		2
	#define TOGGLE_TIME_3 		3
	#define TOGGLE_OPT_0		4
	#define TOGGLE_OPT_1		5
	/*SPI Configuration bit fields*/
	#define FILT				5
	#define MISO_REG1 			6
	/* CFETOFF Pin Config,
	 * DFETOFF Pin Config,
	 * ALERT Pin Config,
	 * TS1 Config,
	 * TS2 Config,
	 * TS3 Config,
	 * HDQ Pin Config,
	 * DCHG Pin Config,
	 * DDSG Pin Config , all registers use below  bit fields*/
	#define PIN_FXN0			0
	#define PIN_FXN1			1
	#define OPT0				2
	#define OPT1				3
	#define OPT2				4
	#define OPT3				5
	#define OPT4				6
	#define OPT5				7
	/* DA Configuration bit fields*/
	#define USER_AMPS_0			0
	#define USER_AMPS_1			1
	#define USER_VOLTS_CV		2
	/*Vcell Mode bit fields*/
	#define CELL_1_MODE			0
	#define CELL_2_MODE			1
	#define CELL_3_MODE			2
	#define CELL_4_MODE			3
	#define CELL_5_MODE			4
	#define CELL_6_MODE			5
	#define CELL_7_MODE			6
	#define CELL_8_MODE			7
	#define CELL_9_MODE			8
	#define CELL_10_MODE		9
	#define CELL_11_MODE		10
	#define CELL_12_MODE		11
	#define CELL_13_MODE		12
	#define CELL_14_MODE		13
	#define CELL_15_MODE		14
	#define CELL_16_MODE		15


/***SUBCLASS:PROTECTION -13byte***/
typedef struct
{
	uint16_t protectionConfiguration;		/*TYPE:H2, Protection Configuration*/
	uint8_t  enabledProtections_A;			/*TYPE:U1,  Enabled Protections A*/
	uint8_t  enabledProtections_B;			/*TYPE:U1,  Enabled Protections B*/
	uint8_t  enabledProtections_C;			/*TYPE:U1,  Enabled Protections C*/
			/* byte gap*/
	uint8_t  CHG_FET_Protections_A;			/*TYPE:U1, CHG FET Protections A */
	uint8_t  CHG_FET_Protections_B;			/*TYPE:U1, CHG FET Protections B */
	uint8_t  CHG_FET_Protections_C;			/*TYPE:U1, CHG FET Protections C */
			/* byte gap*/
	uint8_t  DSG_FET_Protections_A;			/*TYPE:U1, DSG FET Protections A */
	uint8_t  DSG_FET_Protections_B;			/*TYPE:U1, DSG FET Protections B */
	uint8_t  DSG_FET_Protections_C;			/*TYPE:U1, DSG FET Protections C */
			/* byte gap*/
	int16_t  bodyDiodeThreshold;			/*TYPE:I2, Body Diode Threshold */
} Struct_Settings_Protection;

/*Bit field of @setting_Protection_Struct members are represented below*/
	/*Protection Configuration bit fields*/
	#define PF_FETS 			1
	#define PF_REGS 			2
	#define PF_DPSLP			3
	#define PF_FUSE 			4
	#define PF_OTP 				5
	#define PACK_FUSE		 	7
	#define FETF_FUSE 			8
	#define OCDL_CURR_RECOV 	9
	#define SCDL_CURR_RECOV 	10
	/*Enabled Protections A bit fields*/
	#define CUV 				2
	#define COV 				3
	#define OCC 				4
	#define OCD1		 		5
	#define OCD2 				6
	#define SCD 				7
	/*Enabled Protections B bit fields*/
	#define UTC 				0
	#define UTD 				1
	#define UTINT 				2
	#define OTC 				4
	#define OTD 				5
	#define OTINT 				6
	#define OTF 				7
	/*Enabled Protections C bit fields*/
	#define HWDF 				1
	#define PTO 				2
	#define COVL 				4
	#define OCDL 				5
	#define SCDL 				6
	#define OCD3 				7
	/*CHG FET Protections A bit fields*/
	#define COV 				3
	#define OCC 				4
	#define SCD 				7
	/*CHG FET Protections B bit fields*/
	#define UTC 				0
	#define UTINT 				2
	#define OTC 				4
	#define OTINT 				6
	#define OTF 				7
	/*CHG FET Protections C bit fields*/
	#define HWDF 				1
	#define PTO 				2
	#define SCDL 				6
	/*DSG FET Protections A bit fields*/
	#define CUV 				2
	#define OCD1 				5
	#define OCD2 				6
	#define SCD 				7
	/*DSG FET Protections B bit fields*/
	#define UTD 				1
	#define UTINT				2
	#define OTD 				5
	#define OTINT 				6
	#define OTF 				7
	/*DSG FET Protections C bit fields*/
	#define HWDF 				1
	#define OCDL 				5
	#define SCDL 				6
	#define OCD3 				7

/***SUBCLASS:ALARM -9byte***/
typedef struct
{
	uint16_t defaultAlarmMask;			/*TYPE:H2, Default Alarm Mask */
	uint8_t	 SF_AlertMask_A;			/*TYPE:U1, SF Alert Mask A*/
	uint8_t  SF_AlertMask_B;			/*TYPE:U1, SF Alert Mask B*/
	uint8_t  SF_AlertMask_C;			/*TYPE:U1, SF Alert Mask C*/
			/* byte gap*/
	uint8_t	 PF_AlertMask_A;			/*TYPE:U1, PF Alert Mask A*/
	uint8_t	 PF_AlertMask_B;			/*TYPE:U1, PF Alert Mask B*/
	uint8_t  PF_AlertMask_C;			/*TYPE:U1, PF Alert Mask C*/
	uint8_t  PF_AlertMask_D;			/*TYPE:U1, PF Alert Mask D*/
} Struct_Settings_Alarm;

/*Bit field of @setting_Alarm_Struct members are represented below*/
	/*Default Alarm Mask bit fields*/
	#define WAKE 				0
	#define ADSCAN 				1
	#define CB 					2
	#define FUSE 				3
	#define SHUTV 				4
	#define XDSG 				5
	#define XCHG 				6
	#define FULLSCAN 			7
	#define INITCOMP 			9
	#define INITSTART 			10
	#define MSK_PFALERT 		11
	#define MSK_SFALERT 		12
	#define PF 					13
	#define SSA 				14
	#define SSBC 				15
	/*SF Alert Mask A bit fields*/
	#define CUV1 				2
	#define COV 				3
	#define OCC 				4
	#define OCD1 				5
	#define OCD2 				6
	#define SCD 				7
	/*SF Alert Mask B bit fields*/
	#define UTC 				0
	#define UTD 				1
	#define UTINT 				2
	#define OTC 				4
	#define OTD 				5
	#define OTINT 				6
	#define OTF 				7
	/*SF Alert Mask C bit fields*/
	#define PTO 				2
	#define COVL 				4
	#define OCDL 				5
	#define SCDL 				6
	#define OCD3 				7
	/*PF Alert Mask A bit fields*/
	#define SUV 				0
	#define SOV 				1
	#define SOCC 				2
	#define SOCD 				3
	#define SOT 				4
	#define SOTF 				6
	#define CUDEP 				7
	/*PF Alert Mask B bit fields*/
	#define CFETF 				0
	#define DFETF 				1
	#define LVL2 				2
	#define VIMR 				3
	#define VIMA 				4
	#define SCDL_ALARM			7
	/*PF Alert Mask C bit fields*/
	#define LFOF 				3
	#define VREF 				4
	#define VSSF 				5
	#define HWMX 				6
	/*PF Alert Mask D bit fields*/
	#define TOSF 				0

/***SUBCLASS:PERMANENT_FAILURE -4-byte***/
typedef struct
{
	uint8_t enabled_PF_A; 				/*TYPE:U1, Enabled PF A*/
	uint8_t enabled_PF_B; 				/*TYPE:U1, Enabled PF B*/
	uint8_t enabled_PF_C; 				/*TYPE:U1, Enabled PF C*/
	uint8_t enabled_PF_D; 				/*TYPE:U1, Enabled PF D*/
} Struct_Settings_PermanentFailure;

/***SUBCLASS:FET -8-byte***/
typedef struct
{
	uint8_t  FET_Options; 				/*TYPE:H1, FET Options*/
	uint8_t  chgPumpControl;			/*TYPE:U1, Chg Pump Control*/
	int16_t  prechargeStartVoltage;		/*TYPE:I2,  Precharge Start Voltage */
	int16_t  prechargeStopVoltage;		/*TYPE:I2,  Precharge Stop Voltage */
	uint8_t  predischargeTimeout;		/*TYPE:U1,  Predischarge Timeout */
	uint8_t  predischargeStopDelta;		/*TYPE:U1,  Predischarge Stop Delta */
} Struct_Settings_FET;

/*Bit field of @setting_FET_Struct members are represented below*/
	/*FET Options bit fields*/
	#define SFET 				0
	#define SLEEPCHG			1
	#define HOST_FET_EN			2
	#define FET_CTRL_EN			3
	#define PDSG_EN				4
	#define FET_INIT_OFF		5
	/*Chg Pump Control bit fields*/
	#define CPEN 				0
	#define LVEN				1
	#define SFMODE_SLEEP		2

/***SUBCLASS:CURRENT_THRSHLD -4-byte***/
typedef struct
{
	int16_t	dsgCurrentThreshold;			/*TYPE:I2, Dsg Current Threshold */
	int16_t	chgCurrentThreshold;			/*TYPE:I2, Chg Current Threshold */
} Struct_Settings_CurrentThreshold;

/***SUBCLASS:CELL_OPEN_WIRE_CHECK_TIME -1-byte***/
typedef struct
{
	uint8_t	CellOpenWireCheckTime;			/*TYPE:U1, Check Time  */
} Struct_Settings_CellOpenWire;

/***SUBCLASS:MANUFACTURING -2-byte***/
typedef struct
{
	uint16_t mfgStatusInit;				/*TYPE:H2,  Mfg Status Init */
} Struct_Settings_Manufacturing;

/***SUBCLASS:CELL_BALANCING -14-byte***/
typedef struct
{
	uint8_t balancingConfig;				/*TYPE:H1, Balancing Configuration  */
	int8_t  minCellTemperature;				/*TYPE:I1, Min Cell Temp  */
	int8_t  maxCellTemperature;				/*TYPE:I1, Max Cell Temp  */
	int8_t  maxInternalTemperature;			/*TYPE:I1, Max Internal Temp  */
	uint8_t balancingInterval;				/*TYPE:U1, Cell Balance Interval  */
	uint8_t balanceMaxCell;					/*TYPE:I1, Cell Balance Max Cells */
	int16_t chargeMinCell_V;				/*TYPE:I2, Cell Balance Min Cell V(Charge) */
	uint8_t chargeMinDelta;					/*TYPE:U1, Cell Balance Min Delta(Charge) */
	uint8_t chargeStopDelta;				/*TYPE:U1, Cell Balance Stop Delta (Charge) */
	int16_t relaxMinCell_V; 				/*TYPE:I2, Cell Balance Min Cell V(Relax) */
	uint8_t relaxMinDelta; 					/*TYPE:U1, Cell Balance Min Delta(Relax) */
	uint8_t relaxStopDelta; 				/*TYPE:U1, Cell Balance Stop Delta (Relax) */
} Struct_Settings_Balancing;


/*****************************************************
*					CLASS:POWER				 *
*****************************************************/

/***SUBCLASS:SHUTDOWN -11-byte***/
typedef struct
{
	int16_t	shutdownCellVoltage;		/*TYPE:I2, Shutdown Cell Voltage*/
	int16_t shutdownStackVoltage;       /*TYPE:I2, Shutdown Stack Voltage*/
	uint8_t	low_V_ShutdownDelay;        /*TYPE:U1, Low V Shutdown Delay*/
	uint8_t shutdownTemperature;		/*TYPE:U1, Shutdown Temperature*/
	uint8_t shutdownTemperatureDelay;	/*TYPE:U1, Shutdown Temperature Delay*/
            /* byte gap*/
	uint8_t FET_OffDelay;               /*TYPE:U1, FET Off Delay*/
    uint8_t shutdownCommandDelay;		/*TYPE:U1, Shutdown Command Delay*/
	uint8_t autoShutdownTime;           /*TYPE:U1, Auto Shutdown Time*/
	uint8_t RAM_FailShutdownTime;		/*TYPE:U1, RAM Fail Shutdown Time*/
} Struct_Power_Shutdown;

/***SUBCLASS:SLEEP -10-byte***/
typedef struct
{
	int16_t	current;					/*TYPE:I2, Sleep Current */
	uint8_t voltageTime;				/*TYPE:U1, Voltage Time */
	int16_t	wakeComparatorCurrent;		/*TYPE:I2, Wake Comparator Current */
	uint8_t hysteresisTime;				/*TYPE:U1, Sleep Hysteresis Time*/
	int16_t chargerVoltageThreshold;	/*TYPE:I2, Sleep Charger Voltage Threshold */
	int16_t charger_PACK_TOS_Delta;		/*TYPE:I2, Sleep Charger PACK-TOS Delta*/
} Struct_Power_Sleep;

/*****************************************************
*					CLASS:PROTECTIONS				 *
*****************************************************/

/***SUBCLASS:CUV -4-byte***/
typedef struct
{
	uint8_t	 threshold;					/*TYPE:U1, Threshold  */
	uint16_t delay;						/*TYPE:U2, Delay */
			/* byte gap*/
	uint8_t  recoveryHysteresis;		/*TYPE:U1, Recovery Hysteresis*/
} Struct_Protection_CUV;

/***SUBCLASS:COV -4-byte***/
typedef struct
{
	uint8_t	 threshold;					/*TYPE:U1, Threshold  */
	uint16_t delay;						/*TYPE:U2, Delay */
				/* byte gap*/
	uint8_t  recoveryHysteresis;		/*TYPE:U1, Recovery Hysteresis*/
} Struct_Protection_COV;

/***SUBCLASS:COVL -3-byte***/
typedef struct
{
	uint8_t  latchLimit;				/*TYPE:U1, Latch Limit*/
	uint8_t  counterDecDelay; 			/*TYPE:U1, Counter Dec Delay*/
	uint8_t  recoveryTime; 				/*TYPE:U1, Recovery Time*/
} Struct_Protection_COVL;

/***SUBCLASS:OCC -6-byte***/
typedef struct
{
	uint8_t	 threshold;					/*TYPE:U1, Threshold*/
	uint8_t  delay; 					/*TYPE:U1, Delay*/
				/* byte gap*/
	int16_t  recoveryThreshold;			/*TYPE:I2, Recovery Threshold*/
				/* byte gap*/
	int16_t  PACK_TOS_Delta;			/*TYPE:I2, PACK-TOS Delta*/
} Struct_Protection_OCC;

/***SUBCLASS:OCD1 -2-byte***/
typedef struct
{
	uint8_t	 threshold;					/*TYPE:U1, Threshold*/
	uint8_t  delay; 					/*TYPE:U1, Delay*/
} Struct_Protection_OCD1;

/***SUBCLASS:OCD2 -2-byte***/
typedef struct
{
	uint8_t	 threshold;					/*TYPE:U1, Threshold*/
	uint8_t  delay; 					/*TYPE:U1, Delay*/
} Struct_Protection_OCD2;

/***SUBCLASS:SCD -3-byte***/
typedef struct
{
	uint8_t	 threshold;					/*TYPE:U1, Threshold*/
	uint8_t  delay; 					/*TYPE:U1, Delay*/
				/* byte gap*/
	uint8_t  recoveryTime; 				/*TYPE:U1, Recovery Time*/
} Struct_Protection_SCD;

/***SUBCLASS:OCD3 -3-byte***/
typedef struct
{
	int16_t  threshold;					/*TYPE:I2, Threshold*/
	uint8_t  delay; 					/*TYPE:U1, Delay*/
} Struct_Protection_OCD3;

/***SUBCLASS:OCD -2-byte***/
typedef struct
{
	int16_t  recoveryThreshold;			/*TYPE:I2, Recovery Threshold*/
} Struct_Protection_OCD;

/***SUBCLASS:OCDL -5-byte***/
typedef struct
{
	uint8_t  latchLimit;				/*TYPE:U1, Latch Limit*/
	uint8_t  counterDecDelay; 			/*TYPE:U1, Counter Dec Delay*/
	uint8_t  recoveryTime; 				/*TYPE:U1, Recovery Time*/
	int16_t  recoveryThreshold;			/*TYPE:I2, Recovery Threshold*/
} Struct_Protection_OCDL;

/***SUBCLASS:SCDL -5-byte***/
typedef struct
{
	uint8_t  latchLimit;				/*TYPE:U1, Latch Limit*/
	uint8_t  counterDecDelay; 			/*TYPE:U1, Counter Dec Delay*/
	uint8_t  recoveryTime; 				/*TYPE:U1, Recovery Time*/
	int16_t  recoveryThreshold;			/*TYPE:I2, Recovery Threshold*/
} Struct_Protection_SCDL;

/***SUBCLASS:OTC -3-byte***/
typedef struct
{
	int8_t	 threshold;					/*TYPE:I1, Threshold*/
	uint8_t  delay; 					/*TYPE:U1, Delay*/
	int8_t   recovery; 					/*TYPE:I1, Recovery*/
} Struct_Protection_OTC;

/***SUBCLASS:OTD -3-byte***/
typedef struct
{
	int8_t	 threshold;					/*TYPE:I1, Threshold*/
	uint8_t  delay; 					/*TYPE:U1, Delay*/
	int8_t   recovery; 					/*TYPE:I1, Recovery*/
} Struct_Protection_OTD;

/***SUBCLASS:OTF -3-byte***/
typedef struct
{
	uint8_t	 threshold;					/*TYPE:U1, Threshold*/
	uint8_t  delay; 					/*TYPE:U1, Delay*/
	uint8_t  recovery; 					/*TYPE:U1, Recovery */
} Struct_Protection_OTF;

/***SUBCLASS:OTINT -3-byte***/
typedef struct
{
	int8_t	 threshold;					/*TYPE:I1, Threshold*/
	uint8_t  delay; 					/*TYPE:U1, Delay*/
	int8_t   recovery; 					/*TYPE:I1, Recovery*/
} Struct_Protection_OTINT;

/***SUBCLASS:UTC -3-byte***/
typedef struct
{
	int8_t	 threshold;					/*TYPE:I1, Threshold*/
	uint8_t  delay; 					/*TYPE:U1, Delay*/
	int8_t   recovery; 					/*TYPE:I1, Recovery */
} Struct_Protection_UTC;

/***SUBCLASS:UTD -3-byte***/
typedef struct
{
	int8_t	 threshold;					/*TYPE:I1, Threshold*/
	uint8_t  delay; 					/*TYPE:U1, Delay*/
	int8_t   recovery; 					/*TYPE:I1, Recovery */
} Struct_Protection_UTD;

/***SUBCLASS:UTINT -3-byte***/
typedef struct
{
	int8_t	 threshold;					/*TYPE:I1, Threshold*/
	uint8_t  delay; 					/*TYPE:U1, Delay*/
	int8_t   recovery; 					/*TYPE:I1, Recovery*/
} Struct_Protection_UTINT;

/***SUBCLASS:RECOVERY -1-byte***/
typedef struct
{
	uint8_t  time; 						/*TYPE:U1, Time*/
} Struct_Protection_Recovery;

/***SUBCLASS:HWD -2-byte***/
typedef struct
{
	uint16_t  delay; 					/*TYPE:U2, Delay*/
} Struct_Protection_HWD;

/***SUBCLASS:LOAD_DETECT -4-byte***/
typedef struct
{
	uint8_t	 activeTime;				/*TYPE:U1, Active Time*/
	uint8_t  retryDelay;				/*TYPE:U1, Retry Delay*/
	uint16_t timeout;					/*TYPE:U2, Timeout*/
} Struct_Protection_LoadDetect;

/***SUBCLASS:PTO -6-byte***/
typedef struct
{
	int16_t  chargeThreshold;			/*TYPE:I2, Charge Threshold*/
	uint16_t delay; 					/*TYPE:U2, Delay*/
	int16_t  reset;						/*TYPE:I2, Reset*/
} Struct_Protection_PTO;

/*****************************************************
*					CLASS:PERMANENT_FAIL			 *
*****************************************************/

/***SUBCLASS:SUV -3-byte***/
typedef struct
{
	int16_t threshold;			/*TYPE:I2, Threshold*/
	uint8_t delay; 				/*TYPE:U1, Delay*/
} Struct_Permanent_Fail_SUV;

/***SUBCLASS:SOV -3-byte***/
typedef struct
{
	int16_t threshold;			/*TYPE:I2, Threshold*/
	uint8_t delay; 				/*TYPE:U1, Delay*/
} Struct_Permanent_Fail_SOV;

/***SUBCLASS:CFETF -3-byte***/
typedef struct
{
	int16_t offThreshold;			/*TYPE:I2, off Threshold*/
	uint8_t offDelay; 				/*TYPE:U1, off Delay*/
} Struct_Permanent_Fail_CFETF;

/***SUBCLASS:DFETF -3-byte***/
typedef struct
{
	int16_t offThreshold;			/*TYPE:I2, off Threshold*/
	uint8_t offDelay; 				/*TYPE:U1, off Delay*/
} Struct_Permanent_Fail_DFETF;

#endif /* BQ769xx_STRUCTURETEMPLATES_H_ */

