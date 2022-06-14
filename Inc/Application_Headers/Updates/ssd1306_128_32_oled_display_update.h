
#ifndef _EXAMPLE_FILE_NAME_H    /* Guard against multiple inclusion */
#define _EXAMPLE_FILE_NAME_H

#include "bms_config.h"

#if (OLED_DISPLAY_FEATURE_STATUS == FEATURE_ENABLE)

#include "fault_and_recovery.h"
#include "state_update.h"

#include "board_defines.h"

#define PAGE_0   0      /*Cell volt and current*/
#define PAGE_1   1      /*SOC*/
#define PAGE_2   2      /*faults*/
   

#define PAGE_PRINT_COMPLETE     			0
#define PAGE_PRINT_RUNNING      			1

#define DISPLAY_PRINT_ALLOWED       		0
#define DISPLAY_PRINT_NOT_ALLOWED   		1

#define DISPLAY_PAGE_CHANGE_ALLOWED       	0
#define DISPLAY_PAGE_CHANGE_NOT_ALLOWED   	1

#define DIPLAY_PAGE_CHANGE_DURATION     	2000            /*In mSec*/
#define DISPLAY_PRINTING_BLOCK_DURATION 	10000           /*In mSec*/

typedef enum
{
    OLED_COV_FAULT       = 0,
	OLED_CUV_FAULT       = 1,
    OLED_OCD_FAULT       = 2,
    OLED_OCDL_FAULT      = 3,
    OLED_OCC_FAULT       = 4,
    OLED_SCD_FAULT       = 5,
    OLED_SCDL_FAULT      = 6,

    OLED_OTF_FAULT       = 7,
    OLED_OTINT_FAULT     = 8,
    OLED_OTD_FAULT       = 9,
    OLED_OTC_FAULT       = 10,
    OLED_UTINT_FAULT     = 11,
    OLED_UTD_FAULT       = 12,
    OLED_UTC_FAULT       = 13,
	OLED_CHG_UC_FAULT    = 14,
	OLED_POV_FAULT		 = 15,
	OLED_PUV_FAULT		 = 16,

    OLED_SUV_PF          = 17,
    OLED_SOV_PF          = 18,
    OLED_CFETF_PF        = 19,
    OLED_DFETF_PF        = 20,
	OLED_SCDL_PF         = 21,
    OLED_OCDL_PF         = 22,
	
}Enum_BMS_OLED_Fault_List;

typedef struct
{
    int32_t displayPageChangeDurationTimeThreshold;     /*It holds the printing time threshold of a page on the display*/
    int32_t displayPrintAllowTimeThreshold;             /*It holds the time threshold for which display printing is allowed*/
    
} Struct_SSD1306_Display_Config;

typedef struct
{
    int32_t displayPageChangeDurationTimeAccumulator;   /*It holds the printing time duration of a page on the display*/
    int32_t displayPrintAllowTimeAccumulator;           /*It holds the time duration for which display printing is allowed*/
    
} Struct_SSD1306_Display_Accumulator;

typedef struct
{
    uint8_t displayPageChangeStatus;                    /*It indicates that new page can be printed or not*/
    uint8_t allPagePrintStatus;                         /*It indicated that all pages are printed*/
    uint8_t displayPrintAllowStatus;
    
} Struct_SSD1306_Display_Status;

void send_BMS_DataTo_SSD1306_OLED_Display(Struct_BMS_CellVolt_And_Current cellVoltAndCurrent, Struct_BQ769xx_Faults BQ_Faults, int16_t SOC_ChargePercentage,
                uint8_t sleepStatus, uint8_t presentStateStatus, int32_t loopSpeed);
#endif /*OLED_DISPLAY_FEATURE_STATUS*/

#endif /* _EXAMPLE_FILE_NAME_H */
