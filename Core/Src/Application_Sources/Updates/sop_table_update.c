
/*
 * cygni_ocd_faults.c
 *
 *  Created on: Jul 8, 2022
 *      Author: Admin
 */
#include <stdint.h>
#include "bms_config.h"

#if (SOP_TABLE_FEATURE_STATUS == FEATURE_ENABLE)
#include "sop_table_update.h"


static Struct_Fault_Parameters SOP_LowTemp_Level_1_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_1_THR,
	.faultTriggerDelay		= SOP_LEVEL_1_TRG_DELAY_LT,

	.recoveryThreshold_1	= SOP_LEVEL_1_RECOVERY_LT,
	.recoveryDelay_1		= SOP_LT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_1_RECOVERY_LT,
	.recoveryDelay_2		= SOP_LT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_LowTemp_Level_1_FaultAccumulator = { -1, -1, -1 };

static Struct_Fault_Parameters SOP_HighTemp_Level_1_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_1_THR,
	.faultTriggerDelay		= SOP_LEVEL_1_TRG_DELAY_HT,

	.recoveryThreshold_1	= SOP_LEVEL_1_RECOVERY_HT,
	.recoveryDelay_1		= SOP_HT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_1_RECOVERY_HT,
	.recoveryDelay_2		= SOP_HT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_HighTemp_Level_1_FaultAccumulator = { -1, -1, -1 };
/*************************************************/

/*************************************************/
static Struct_Fault_Parameters SOP_LowTemp_Level_2_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_2_THR,
	.faultTriggerDelay		= SOP_LEVEL_2_TRG_DELAY_LT,

	.recoveryThreshold_1	= SOP_LEVEL_2_RECOVERY_LT,
	.recoveryDelay_1		= SOP_LT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_2_RECOVERY_LT,
	.recoveryDelay_2		= SOP_LT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_LowTemp_Level_2_FaultAccumulator = { -1, -1, -1 };

static Struct_Fault_Parameters SOP_HighTemp_Level_2_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_2_THR,
	.faultTriggerDelay		= SOP_LEVEL_2_TRG_DELAY_HT,

	.recoveryThreshold_1	= SOP_LEVEL_2_RECOVERY_HT,
	.recoveryDelay_1		= SOP_HT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_2_RECOVERY_HT,
	.recoveryDelay_2		= SOP_HT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_HighTemp_Level_2_FaultAccumulator = { -1, -1, -1 };
/*************************************************/
#if 0
/*************************************************/
static Struct_Fault_Parameters SOP_LowTemp_Level_3_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_3_THR,
	.faultTriggerDelay		= SOP_LEVEL_3_TRG_DELAY_LT,

	.recoveryThreshold_1	= SOP_LEVEL_3_RECOVERY_LT,
	.recoveryDelay_1		= SOP_LT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_3_RECOVERY_LT,
	.recoveryDelay_2		= SOP_LT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_LowTemp_Level_3_FaultAccumulator = { -1, -1, -1 };

static Struct_Fault_Parameters SOP_HighTemp_Level_3_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_3_THR,
	.faultTriggerDelay		= SOP_LEVEL_3_TRG_DELAY_HT,

	.recoveryThreshold_1	= SOP_LEVEL_3_RECOVERY_HT,
	.recoveryDelay_1		= SOP_HT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_3_RECOVERY_HT,
	.recoveryDelay_2		= SOP_HT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_HighTemp_Level_3_FaultAccumulator = { -1, -1, -1 };
/*************************************************/

/*************************************************/
static Struct_Fault_Parameters SOP_LowTemp_Level_4_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_4_THR,
	.faultTriggerDelay		= SOP_LEVEL_4_TRG_DELAY_LT,

	.recoveryThreshold_1	= SOP_LEVEL_4_RECOVERY_LT,
	.recoveryDelay_1		= SOP_LT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_4_RECOVERY_LT,
	.recoveryDelay_2		= SOP_LT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_LowTemp_Level_4_FaultAccumulator = { -1, -1, -1 };

static Struct_Fault_Parameters SOP_HighTemp_Level_4_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_4_THR,
	.faultTriggerDelay		= SOP_LEVEL_4_TRG_DELAY_HT,

	.recoveryThreshold_1	= SOP_LEVEL_4_RECOVERY_HT,
	.recoveryDelay_1		= SOP_HT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_4_RECOVERY_HT,
	.recoveryDelay_2		= SOP_HT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_HighTemp_Level_4_FaultAccumulator = { -1, -1, -1 };
/*************************************************/

/*************************************************/
static Struct_Fault_Parameters SOP_LowTemp_Level_5_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_5_THR,
	.faultTriggerDelay		= SOP_LEVEL_5_TRG_DELAY_LT,

	.recoveryThreshold_1	= SOP_LEVEL_5_RECOVERY_LT,
	.recoveryDelay_1		= SOP_LT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_5_RECOVERY_LT,
	.recoveryDelay_2		= SOP_LT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_LowTemp_Level_5_FaultAccumulator = { -1, -1, -1 };

static Struct_Fault_Parameters SOP_HighTemp_Level_5_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_5_THR,
	.faultTriggerDelay		= SOP_LEVEL_5_TRG_DELAY_HT,

	.recoveryThreshold_1	= SOP_LEVEL_5_RECOVERY_HT,
	.recoveryDelay_1		= SOP_HT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_5_RECOVERY_HT,
	.recoveryDelay_2		= SOP_HT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_HighTemp_Level_5_FaultAccumulator = { -1, -1, -1 };
/*************************************************/

/*************************************************/
static Struct_Fault_Parameters SOP_LowTemp_Level_6_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_6_THR,
	.faultTriggerDelay		= SOP_LEVEL_6_TRG_DELAY_LT,

	.recoveryThreshold_1	= SOP_LEVEL_6_RECOVERY_LT,
	.recoveryDelay_1		= SOP_LT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_6_RECOVERY_LT,
	.recoveryDelay_2		= SOP_LT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_LowTemp_Level_6_FaultAccumulator = { -1, -1, -1 };

static Struct_Fault_Parameters SOP_HighTemp_Level_6_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_6_THR,
	.faultTriggerDelay		= SOP_LEVEL_6_TRG_DELAY_HT,

	.recoveryThreshold_1	= SOP_LEVEL_6_RECOVERY_HT,
	.recoveryDelay_1		= SOP_HT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_6_RECOVERY_HT,
	.recoveryDelay_2		= SOP_HT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_HighTemp_Level_6_FaultAccumulator = { -1, -1, -1 };
/*************************************************/

/*************************************************/
static Struct_Fault_Parameters SOP_LowTemp_Level_7_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_7_THR,
	.faultTriggerDelay		= SOP_LEVEL_7_TRG_DELAY_LT,

	.recoveryThreshold_1	= SOP_LEVEL_7_RECOVERY_LT,
	.recoveryDelay_1		= SOP_LT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_7_RECOVERY_LT,
	.recoveryDelay_2		= SOP_LT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_LowTemp_Level_7_FaultAccumulator = { -1, -1, -1 };

static Struct_Fault_Parameters SOP_HighTemp_Level_7_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_7_THR,
	.faultTriggerDelay		= SOP_LEVEL_7_TRG_DELAY_HT,

	.recoveryThreshold_1	= SOP_LEVEL_7_RECOVERY_HT,
	.recoveryDelay_1		= SOP_HT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_7_RECOVERY_HT,
	.recoveryDelay_2		= SOP_HT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_HighTemp_Level_7_FaultAccumulator = { -1, -1, -1 };
/*************************************************/

/*************************************************/
static Struct_Fault_Parameters SOP_LowTemp_Level_8_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_8_THR,
	.faultTriggerDelay		= SOP_LEVEL_8_TRG_DELAY_LT,

	.recoveryThreshold_1	= SOP_LEVEL_8_RECOVERY_LT,
	.recoveryDelay_1		= SOP_LT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_8_RECOVERY_LT,
	.recoveryDelay_2		= SOP_LT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_LowTemp_Level_8_FaultAccumulator = { -1, -1, -1 };

static Struct_Fault_Parameters SOP_HighTemp_Level_8_FaultConfig =
{
	.faultThreshold			= SOP_LEVEL_8_THR,
	.faultTriggerDelay		= SOP_LEVEL_8_TRG_DELAY_HT,

	.recoveryThreshold_1	= SOP_LEVEL_8_RECOVERY_HT,
	.recoveryDelay_1		= SOP_HT_FAULT_RECOVERY_TIME,

	.recoveryThreshold_2	= SOP_LEVEL_8_RECOVERY_HT,
	.recoveryDelay_2		= SOP_HT_FAULT_RECOVERY_TIME
};

static Struct_Fault_Accumulators SOP_HighTemp_Level_8_FaultAccumulator = { -1, -1, -1 };
#endif
/*************************************************/

/***********************************************************************/

static uint8_t SOP_LT_Level_1_FaultStatus;	/*@LT : Low Temperature*/
static uint8_t SOP_LT_Level_2_FaultStatus;
#if 0
static uint8_t SOP_LT_Level_3_FaultStatus;
static uint8_t SOP_LT_Level_4_FaultStatus;
static uint8_t SOP_LT_Level_5_FaultStatus;
static uint8_t SOP_LT_Level_6_FaultStatus;
static uint8_t SOP_LT_Level_7_FaultStatus;
static uint8_t SOP_LT_Level_8_FaultStatus;
#endif
static uint8_t SOP_HT_Level_1_FaultStatus;	/*@HT : High Temperature*/
static uint8_t SOP_HT_Level_2_FaultStatus;
#if 0
static uint8_t SOP_HT_Level_3_FaultStatus;
static uint8_t SOP_HT_Level_4_FaultStatus;
static uint8_t SOP_HT_Level_5_FaultStatus;
static uint8_t SOP_HT_Level_6_FaultStatus;
static uint8_t SOP_HT_Level_7_FaultStatus;
static uint8_t SOP_HT_Level_8_FaultStatus;
#endif
static uint8_t SOP_HT_FaultStatus;		/*SOP in high temperature range*/
static uint8_t SOP_LT_FaultStatus;		/*SOP in low temperature range*/

static uint8_t SOP_LT_FaultPreviousStatus, SOP_HT_FaultPreviousStatus;

static int8_t SOP_LT_RangeActiveStatus = 0;	/*If the flag is set i.e. temperature is in lower range*/
static int32_t SOP_LT_RangeFaultClearAccumulator = -1;	/*After this accumulator reached @SOP_LT_FAULT_ACCUMULATOR_RESET_THR all the fault accumulator of this range is reinitialized*/

static int8_t SOP_HT_RangeActiveStatus = 0;	/*If the flag is set i.e. temperature is in higher range*/
static int32_t SOP_HT_RangeFaultClearAccumulator = -1;	/*After this accumulator reached @SOP_HT_FAULT_ACCUMULATOR_RESET_THR all the fault accumulator of this range is reinitialized*/

/*It is used to transmit maximum discharge current limit by the motor controller.
 * Written by @ampere_SOP and read by @send_BMS_DataToClientThrough_CAN*/
volatile int32_t SOP_DischargeCurrentLimit = SOP_DEFAULT_CURRENT_THR;
/***********************************************************************/
#endif /*SOP_TABLE_FEATURE_STATUS*/


/***********************************************************************/
/*Written by @MCU_SOP_CurrentLimitAnalyze and read by @MCU_SOP_CurrentLimitAnalyze, @task_Handler*/
volatile uint8_t MCU_SOP_CurrentLimitFaultStatus = 0;

#if (SOP_TABLE_FEATURE_STATUS == FEATURE_ENABLE)

static int32_t MCU_SOP_CurrentLimitFaultTriggerAccumulator = -1;
static int32_t MCU_SOP_CurrentLimitFaultRecoveryAccumulator = -1;
/***********************************************************************/

/***********************************************************************/
extern volatile int16_t maxCellTemperature;
extern volatile Struct_Tempearature_In_Celsius temperatureInCelsius;
/***********************************************************************/

uint8_t analyze_SOP_Table(int32_t current, int32_t loopSpeed)
{
	/*Lower cell and MOSFET temperature range of SOP table.*/
	if((maxCellTemperature < SOP_CELL_LOW_TEMP_THR) && (temperatureInCelsius.BQ_TS3_Temp < SOP_FET_LOW_TEMP_THR))
	{
		SOP_LT_RangeActiveStatus = 1;
		SOP_LT_RangeFaultClearAccumulator = -1;

		SOP_LT_Level_1_FaultStatus = analyseUnderFault(SOP_LT_Level_1_FaultStatus, current, SOP_LowTemp_Level_1_FaultConfig, &SOP_LowTemp_Level_1_FaultAccumulator, loopSpeed);
		SOP_LT_Level_2_FaultStatus = analyseUnderFault(SOP_LT_Level_2_FaultStatus, current, SOP_LowTemp_Level_2_FaultConfig, &SOP_LowTemp_Level_2_FaultAccumulator, loopSpeed);
#if 0
		SOP_LT_Level_3_FaultStatus = analyseUnderFault(SOP_LT_Level_3_FaultStatus, current, SOP_LowTemp_Level_3_FaultConfig, &SOP_LowTemp_Level_3_FaultAccumulator, loopSpeed);
		SOP_LT_Level_4_FaultStatus = analyseUnderFault(SOP_LT_Level_4_FaultStatus, current, SOP_LowTemp_Level_4_FaultConfig, &SOP_LowTemp_Level_4_FaultAccumulator, loopSpeed);
		SOP_LT_Level_5_FaultStatus = analyseUnderFault(SOP_LT_Level_5_FaultStatus, current, SOP_LowTemp_Level_5_FaultConfig, &SOP_LowTemp_Level_5_FaultAccumulator, loopSpeed);
		SOP_LT_Level_6_FaultStatus = analyseUnderFault(SOP_LT_Level_6_FaultStatus, current, SOP_LowTemp_Level_6_FaultConfig, &SOP_LowTemp_Level_6_FaultAccumulator, loopSpeed);
		SOP_LT_Level_7_FaultStatus = analyseUnderFault(SOP_LT_Level_7_FaultStatus, current, SOP_LowTemp_Level_7_FaultConfig, &SOP_LowTemp_Level_7_FaultAccumulator, loopSpeed);
		SOP_LT_Level_8_FaultStatus = analyseUnderFault(SOP_LT_Level_8_FaultStatus, current, SOP_LowTemp_Level_8_FaultConfig, &SOP_LowTemp_Level_8_FaultAccumulator, loopSpeed);
#endif
	}
	else
	{
		if(SOP_LT_RangeActiveStatus == 1)
		{
			SOP_LT_RangeFaultClearAccumulator += (SOP_LT_RangeFaultClearAccumulator == -1) ? 1 : loopSpeed;

			if((SOP_LT_RangeFaultClearAccumulator >= SOP_LT_FAULT_ACCUMULATOR_RESET_THR) || (SOP_LT_FaultStatus == 1))
			{
				SOP_LT_RangeActiveStatus = 0;
				SOP_LT_RangeFaultClearAccumulator = -1;

				SOP_LT_Level_1_FaultStatus = 0;
				SOP_LT_Level_2_FaultStatus = 0;
#if 0
				SOP_LT_Level_3_FaultStatus = 0;
				SOP_LT_Level_4_FaultStatus = 0;
				SOP_LT_Level_5_FaultStatus = 0;
				SOP_LT_Level_6_FaultStatus = 0;
				SOP_LT_Level_7_FaultStatus = 0;
				SOP_LT_Level_8_FaultStatus = 0;
#endif

				WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_1_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
				WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_2_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
#if 0
				WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_3_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
				WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_4_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
				WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_5_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
				WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_6_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
				WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_7_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
				WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_8_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
#endif
			}
		}
	}

	/*Higher cell and MOSFET temperature range of SOP table.*/
	if((maxCellTemperature >= SOP_CELL_HIGH_TEMP_THR) || (temperatureInCelsius.BQ_TS3_Temp >= SOP_FET_HIGH_TEMP_THR))
	{
		SOP_HT_RangeActiveStatus = 1;
		SOP_HT_RangeFaultClearAccumulator = -1;

		SOP_HT_Level_1_FaultStatus = analyseUnderFault(SOP_HT_Level_1_FaultStatus, current, SOP_HighTemp_Level_1_FaultConfig, &SOP_HighTemp_Level_1_FaultAccumulator, loopSpeed);
		SOP_HT_Level_2_FaultStatus = analyseUnderFault(SOP_HT_Level_2_FaultStatus, current, SOP_HighTemp_Level_2_FaultConfig, &SOP_HighTemp_Level_2_FaultAccumulator, loopSpeed);
#if 0
		SOP_HT_Level_3_FaultStatus = analyseUnderFault(SOP_HT_Level_3_FaultStatus, current, SOP_HighTemp_Level_3_FaultConfig, &SOP_HighTemp_Level_3_FaultAccumulator, loopSpeed);
		SOP_HT_Level_4_FaultStatus = analyseUnderFault(SOP_HT_Level_4_FaultStatus, current, SOP_HighTemp_Level_4_FaultConfig, &SOP_HighTemp_Level_4_FaultAccumulator, loopSpeed);
		SOP_HT_Level_5_FaultStatus = analyseUnderFault(SOP_HT_Level_5_FaultStatus, current, SOP_HighTemp_Level_5_FaultConfig, &SOP_HighTemp_Level_5_FaultAccumulator, loopSpeed);
		SOP_HT_Level_6_FaultStatus = analyseUnderFault(SOP_HT_Level_6_FaultStatus, current, SOP_HighTemp_Level_6_FaultConfig, &SOP_HighTemp_Level_6_FaultAccumulator, loopSpeed);
		SOP_HT_Level_7_FaultStatus = analyseUnderFault(SOP_HT_Level_7_FaultStatus, current, SOP_HighTemp_Level_7_FaultConfig, &SOP_HighTemp_Level_7_FaultAccumulator, loopSpeed);
		SOP_HT_Level_8_FaultStatus = analyseUnderFault(SOP_HT_Level_8_FaultStatus, current, SOP_HighTemp_Level_8_FaultConfig, &SOP_HighTemp_Level_8_FaultAccumulator, loopSpeed);
#endif

	}
	else
	{
		if(SOP_HT_RangeActiveStatus == 1)
		{
			SOP_HT_RangeFaultClearAccumulator += (SOP_HT_RangeFaultClearAccumulator == -1) ? 1 : loopSpeed;

			if((SOP_HT_RangeFaultClearAccumulator >= SOP_HT_FAULT_ACCUMULATOR_RESET_THR) || (SOP_HT_FaultStatus == 1))
			{
				SOP_HT_RangeActiveStatus = 0;
				SOP_HT_RangeFaultClearAccumulator = -1;

				SOP_HT_Level_1_FaultStatus = 0;
				SOP_HT_Level_2_FaultStatus = 0;
#if 0
				SOP_HT_Level_3_FaultStatus = 0;
				SOP_HT_Level_4_FaultStatus = 0;
				SOP_HT_Level_5_FaultStatus = 0;
				SOP_HT_Level_6_FaultStatus = 0;
				SOP_HT_Level_7_FaultStatus = 0;
				SOP_HT_Level_8_FaultStatus = 0;
#endif

				WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_1_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
				WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_2_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
#if 0
				WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_3_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
				WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_4_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
				WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_5_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
				WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_6_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
				WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_7_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
				WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_8_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
#endif
			}
		}
	}

	SOP_LT_FaultStatus = (SOP_LT_Level_1_FaultStatus || SOP_LT_Level_2_FaultStatus /*|| SOP_LT_Level_3_FaultStatus || SOP_LT_Level_4_FaultStatus ||
						 SOP_LT_Level_5_FaultStatus || SOP_LT_Level_6_FaultStatus || SOP_LT_Level_7_FaultStatus || SOP_LT_Level_8_FaultStatus*/);

	SOP_HT_FaultStatus = (SOP_HT_Level_1_FaultStatus || SOP_HT_Level_2_FaultStatus /*|| SOP_HT_Level_3_FaultStatus || SOP_HT_Level_4_FaultStatus ||
						 SOP_HT_Level_5_FaultStatus || SOP_HT_Level_6_FaultStatus || SOP_HT_Level_7_FaultStatus || SOP_HT_Level_8_FaultStatus*/);

	if(SOP_HT_FaultStatus == 1)
	{
		SOP_DischargeCurrentLimit = SOP_HT_FAULT_CURRENT_THR;
	}
	else if(SOP_LT_FaultStatus == 1)
	{
		SOP_DischargeCurrentLimit = SOP_LT_FAULT_CURRENT_THR;
	}
	else
	{
		SOP_DischargeCurrentLimit = SOP_DEFAULT_CURRENT_THR;
	}

	if((SOP_LT_FaultPreviousStatus != SOP_LT_FaultStatus) ||  (SOP_HT_FaultPreviousStatus != SOP_HT_FaultStatus))
	{
		WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_1_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
		WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_2_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
#if 0
		WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_3_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
		WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_4_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
		WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_5_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
		WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_6_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
		WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_7_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
		WEC_STD_Library_memset((void *)&SOP_LowTemp_Level_8_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
#endif
		WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_1_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
		WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_2_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
#if 0
		WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_3_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
		WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_4_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
		WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_5_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
		WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_6_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
		WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_7_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
		WEC_STD_Library_memset((void *)&SOP_HighTemp_Level_8_FaultAccumulator, -1, sizeof(Struct_Fault_Accumulators));
#endif
		SOP_HT_FaultPreviousStatus = SOP_HT_FaultStatus;
		SOP_LT_FaultPreviousStatus = SOP_LT_FaultStatus;
	}

	MCU_SOP_CurrentLimitAnalyze(SOP_HT_FaultStatus, SOP_LT_FaultStatus, loopSpeed);

	return 0;
}

/*If current is not reduced by motor controller then discharge current limit fault is triggered*/
void MCU_SOP_CurrentLimitAnalyze(uint8_t HT_FaultStatus, uint8_t LT_FaultStatus, int32_t loopSpeed)
{
	if(MCU_SOP_CurrentLimitFaultStatus == 0)
	{
		if((HT_FaultStatus == 1) || (LT_FaultStatus == 1))
		{
			MCU_SOP_CurrentLimitFaultTriggerAccumulator += (MCU_SOP_CurrentLimitFaultTriggerAccumulator == -1) ? 1 : loopSpeed;

			if(MCU_SOP_CurrentLimitFaultTriggerAccumulator >= MCU_SOP_CURRENT_LIMIT_FAULT_TRIGGER_THR)
			{
				MCU_SOP_CurrentLimitFaultTriggerAccumulator = -1;
				MCU_SOP_CurrentLimitFaultStatus = 1;
			}
		}
		else if(MCU_SOP_CurrentLimitFaultTriggerAccumulator != -1)
		{
#if 0
			(MCU_SOP_CurrentLimitFaultTriggerAccumulator > 0) ? (MCU_SOP_CurrentLimitFaultTriggerAccumulator -= loopSpeed) :
					(MCU_SOP_CurrentLimitFaultTriggerAccumulator = -1);
#endif
			MCU_SOP_CurrentLimitFaultTriggerAccumulator = -1;
		}
	}
	else
	{
		MCU_SOP_CurrentLimitFaultRecoveryAccumulator += (MCU_SOP_CurrentLimitFaultRecoveryAccumulator == -1) ? 1 : loopSpeed;

		if(MCU_SOP_CurrentLimitFaultRecoveryAccumulator >= MCU_SOP_CURRENT_LIMIT_FAULT_RECOVERY_THR)
		{
			MCU_SOP_CurrentLimitFaultRecoveryAccumulator = -1;
			MCU_SOP_CurrentLimitFaultStatus = 0;
		}
	}
}
#endif /*SOP_TABLE_FEATURE_STATUS*/
