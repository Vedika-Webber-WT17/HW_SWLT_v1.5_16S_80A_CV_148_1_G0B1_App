/*
 * ampere_sop.h
 *
 *  Created on: 29-Aug-2022
 *      Author: Admin
 */

#ifndef INC_APPLICATION_HEADERS_UPDATES_AMPERE_SOP_H_
#define INC_APPLICATION_HEADERS_UPDATES_AMPERE_SOP_H_

#include "main.h"
#include "wec_std_library.h"
#include "board_defines.h"

#include "bms_config.h"
#include "fault_and_recovery.h"
#include "bq769xx_temperature_sensor_update.h"

#if (MICRO_SD_CARD_FEATURE_STATUS == FEATURE_ENABLE)

#if 0
#define SOP_LEVEL_1_THR				-65000
#define SOP_LEVEL_1_RECOVERY_LT		-74500
#define SOP_LEVEL_1_RECOVERY_HT		-64000
#define SOP_LEVEL_1_TRG_DELAY_LT	180000	/*@LT: Low temperature*/
#define SOP_LEVEL_1_TRG_DELAY_HT	45000	/*@HT: High temperature*/

#define SOP_LEVEL_2_THR				-70000
#define SOP_LEVEL_2_RECOVERY_LT		-74500
#define SOP_LEVEL_2_RECOVERY_HT		-64000
#define SOP_LEVEL_2_TRG_DELAY_LT	120000
#define SOP_LEVEL_2_TRG_DELAY_HT	30000

#define SOP_LEVEL_3_THR				-75000
#define SOP_LEVEL_3_RECOVERY_LT		-74500
#define SOP_LEVEL_3_RECOVERY_HT		-64000
#define SOP_LEVEL_3_TRG_DELAY_LT	90000
#define SOP_LEVEL_3_TRG_DELAY_HT	20000

#define SOP_LEVEL_4_THR				-80000
#define SOP_LEVEL_4_RECOVERY_LT		-74500
#define SOP_LEVEL_4_RECOVERY_HT		-64000
#define SOP_LEVEL_4_TRG_DELAY_LT	75000
#define SOP_LEVEL_4_TRG_DELAY_HT	15000

#define SOP_LEVEL_5_THR				-85000
#define SOP_LEVEL_5_RECOVERY_LT		-74500
#define SOP_LEVEL_5_RECOVERY_HT		-64000
#define SOP_LEVEL_5_TRG_DELAY_LT	60000
#define SOP_LEVEL_5_TRG_DELAY_HT	10000

#define SOP_LEVEL_6_THR				-90000
#define SOP_LEVEL_6_RECOVERY_LT		-74500
#define SOP_LEVEL_6_RECOVERY_HT		-64000
#define SOP_LEVEL_6_TRG_DELAY_LT	45000
#define SOP_LEVEL_6_TRG_DELAY_HT	10000

#define SOP_LEVEL_7_THR				-95000
#define SOP_LEVEL_7_RECOVERY_LT		-74500
#define SOP_LEVEL_7_RECOVERY_HT		-64000
#define SOP_LEVEL_7_TRG_DELAY_LT	30000
#define SOP_LEVEL_7_TRG_DELAY_HT	10000

#define SOP_LEVEL_8_THR				-100000
#define SOP_LEVEL_8_RECOVERY_LT		-74500
#define SOP_LEVEL_8_RECOVERY_HT		-64000
#define SOP_LEVEL_8_TRG_DELAY_LT	10000
#define SOP_LEVEL_8_TRG_DELAY_HT	10000
#endif
/*****************************************/
#define SOP_LT_FAULT_RECOVERY_TIME				15000	/*@LT: Low temperature*/
#define SOP_HT_FAULT_RECOVERY_TIME				15000	/*@HT: High temperature*/

#define SOP_CELL_LOW_TEMP_THR					55		/* < degree*/
#define SOP_CELL_HIGH_TEMP_THR					55		/* >= degree*/

#define	SOP_FET_LOW_TEMP_THR					75		/* < degree*/
#define	SOP_FET_HIGH_TEMP_THR					75		/* >= degree*/

#define SOP_DEFAULT_CURRENT_THR					110000	/*mAmp*/
#define SOP_LT_FAULT_CURRENT_THR				60000	/*mAmp*/
#define SOP_HT_FAULT_CURRENT_THR				40000	/*mAmp*/

#define SOP_LT_FAULT_ACCUMULATOR_RESET_THR		10000	/*mSec: Within 10 Seconds, if the fault conditions are not matched then all corresponding accumulators are reinitialized.*/
#define SOP_HT_FAULT_ACCUMULATOR_RESET_THR		10000	/*mSec: Within 10 Seconds, if the fault conditions are not matched then all corresponding accumulators are reinitialized.*/

/*************************************************/

#define MCU_SOP_CURRENT_LIMIT_FAULT_TRIGGER_THR		0						/*In mSec*/
#define MCU_SOP_CURRENT_LIMIT_FAULT_RECOVERY_THR	BQ_PROT_RECOVERY_TIME	/*In mSec*/

uint8_t analyze_SOP_Table(int32_t current, int32_t loopSpeed);

void MCU_SOP_CurrentLimitAnalyze(uint8_t HT_FaultStatus, uint8_t LT_FaultStatus, int32_t loopSpeed);

#endif /*MICRO_SD_CARD_FEATURE_STATUS*/

#endif /* INC_APPLICATION_HEADERS_UPDATES_AMPERE_SOP_UPDATE_H_ */
