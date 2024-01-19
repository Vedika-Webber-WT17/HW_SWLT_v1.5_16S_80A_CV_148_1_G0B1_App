


#include <stdio.h>
#include <string.h>

#include "ssd1306_128_32_oled_display_update.h"
//#include "ssd1306.h"
//#include "fonts.h"

#if (OLED_DISPLAY_FEATURE_STATUS == FEATURE_ENABLE)

static Struct_SSD1306_Display_Config SSD1306_DisplayConfig = {
    .displayPrintAllowTimeThreshold             = DISPLAY_PRINTING_BLOCK_DURATION,
    .displayPageChangeDurationTimeThreshold     = DIPLAY_PAGE_CHANGE_DURATION
};

static Struct_SSD1306_Display_Accumulator SSD1306_DisplayAccumulator = {
    .displayPrintAllowTimeAccumulator           = -1,
    .displayPageChangeDurationTimeAccumulator   = -1
};

static Struct_SSD1306_Display_Status SSD1306_DisplayStatus =
{
    .displayPageChangeStatus                    = DISPLAY_PAGE_CHANGE_ALLOWED,
    .displayPrintAllowStatus                    = DISPLAY_PRINT_ALLOWED,
    .allPagePrintStatus                         = PAGE_PRINT_COMPLETE,
};

static uint16_t x_Axis = 0;
static uint16_t y_Axis = 0;

static char OLED_TempBuffer[30] = {0};

static uint8_t currentPageNumber = PAGE_0;

static uint8_t OLED_FaultBuffer[TOTAL_NUMBER_OF_BMS_FAULT] = { 0};
static uint8_t OLED_TotalFaultAccumulator = 0;          /*It holds total number of fault*/
static uint8_t OLED_DisplayedFaultAccumulator = 0;      /*It hold number of faults sent to display out of @OLED_TotalFaultAccumulator*/

static int8_t lastPrintedFaultIndex = 0;                /*It holds index(@OLED_FaultBuffer) of last fault that sent to OLED display*/
static uint8_t faultPositionInDisplay = 0;              /*It indicates current printed fault position*/


void send_BMS_DataTo_SSD1306_OLED_Display(Struct_BMS_CellVolt_And_Current cellVoltAndCurrent, Struct_BQ769xx_Faults BQ_Faults, int16_t SOC_ChargePercentage,
                uint8_t sleepStatus, uint8_t presentStateStatus, int32_t loopSpeed)
{
    /*****Display printing block detection section start*****/
    if( ((presentStateStatus == IDLE_STATE) || (presentStateStatus == IDLE_AFTER_CHG_STATE) || (sleepStatus == 1)) &&
            (SSD1306_DisplayStatus.allPagePrintStatus == PAGE_PRINT_COMPLETE/*condition is used to avoid blocking display in middle of the page print*/)  &&
            (SSD1306_DisplayStatus.displayPageChangeStatus == DISPLAY_PAGE_CHANGE_ALLOWED))
    {
        (SSD1306_DisplayAccumulator.displayPrintAllowTimeAccumulator == -1) ? (SSD1306_DisplayAccumulator.displayPrintAllowTimeAccumulator = 0 ) :
            (SSD1306_DisplayAccumulator.displayPrintAllowTimeAccumulator += loopSpeed);

        /*allow printing when @displayPrintAllowTimeAccumulator reached @displayPrintAllowTimeThreshold*/
        if(SSD1306_DisplayAccumulator.displayPrintAllowTimeAccumulator >= SSD1306_DisplayConfig.displayPrintAllowTimeThreshold)
        {
            SSD1306_DisplayAccumulator.displayPrintAllowTimeAccumulator = -1;
            SSD1306_DisplayStatus.displayPrintAllowStatus = DISPLAY_PRINT_ALLOWED;
        }
        else
        {
        	if(SSD1306_DisplayStatus.displayPrintAllowStatus == DISPLAY_PRINT_ALLOWED)
        	{
        		SSD1306_Fill (0);
            	SSD1306_UpdateScreen();
        	}
        	else
        	{
        		SSD1306_GotoXY (0,0);
        		SSD1306_Puts ("..", &Font_16x26, 1);
        		SSD1306_UpdateScreen();
        	}

			SSD1306_DisplayStatus.displayPrintAllowStatus = DISPLAY_PRINT_NOT_ALLOWED;
        }
    }
    else
    {
        SSD1306_DisplayAccumulator.displayPrintAllowTimeAccumulator = -1;
        SSD1306_DisplayStatus.displayPrintAllowStatus               = DISPLAY_PRINT_ALLOWED;
    }
    /*****Display printing block detection section end*****/

    /*Start printing on display*/
    if( (SSD1306_DisplayStatus.displayPrintAllowStatus == DISPLAY_PRINT_ALLOWED) && (SSD1306_DisplayStatus.displayPageChangeStatus == DISPLAY_PAGE_CHANGE_ALLOWED))
    {
    	SSD1306_Fill (0);
        SSD1306_UpdateScreen();

        /******start PAGE_0 printing i.e. Bat Volt, Current*******/
        if(currentPageNumber == PAGE_0)
        {
            /*Volt*/
            webberSprintf(OLED_TempBuffer, "%d.%dV", (cellVoltAndCurrent.stackVoltage / 1000), (cellVoltAndCurrent.stackVoltage % 1000 / 100));
            /*Decide location to print*/
            ((cellVoltAndCurrent.stackVoltage / 1000) == 0) ? (SSD1306_GotoXY (64,0)) :
                (((cellVoltAndCurrent.stackVoltage / 10000) == 0) ? (SSD1306_GotoXY (48,0)) :
                    ( ((cellVoltAndCurrent.stackVoltage / 100000) == 0) ? SSD1306_GotoXY (32,0) : SSD1306_GotoXY (16,0) ));

            SSD1306_Puts (OLED_TempBuffer, &Font_16x26, 1);

            /*Current*/
            if((cellVoltAndCurrent.CC2_Current < CHARGE_CURRENT_THRESHOLD) && (cellVoltAndCurrent.CC2_Current > DISCHARGE_CURRENT_THRESHOLD))
            {
                SSD1306_GotoXY (48,26);
                SSD1306_Puts ("0.0A", &Font_16x26, 1);
            }
            else if(cellVoltAndCurrent.CC2_Current >= CHARGE_CURRENT_THRESHOLD)
            {
                webberSprintf(OLED_TempBuffer, "%d.%dA", (cellVoltAndCurrent.CC2_Current / 1000), (cellVoltAndCurrent.CC2_Current % 1000 / 100));

                ((cellVoltAndCurrent.CC2_Current / 1000) == 0) ? (SSD1306_GotoXY (64,26)) :
                    (((cellVoltAndCurrent.CC2_Current / 10000) == 0) ? (SSD1306_GotoXY (48,26)) :
                        ( ((cellVoltAndCurrent.CC2_Current / 100000) == 0) ? SSD1306_GotoXY (32,26) : SSD1306_GotoXY (16,26) ));

                SSD1306_Puts (OLED_TempBuffer, &Font_16x26, 1);
            }
            else if(cellVoltAndCurrent.CC2_Current <= DISCHARGE_CURRENT_THRESHOLD)
            {
                webberSprintf(OLED_TempBuffer, "%d.%dA", (cellVoltAndCurrent.CC2_Current / 1000), ((cellVoltAndCurrent.CC2_Current % 1000 / 100)) * -1);

               ((cellVoltAndCurrent.CC2_Current / 1000) == 0) ? (SSD1306_GotoXY (48,26)) :
                    (((cellVoltAndCurrent.CC2_Current / 10000) == 0) ? (SSD1306_GotoXY (32,26)) :
                        ( ((cellVoltAndCurrent.CC2_Current / 100000) == 0) ? SSD1306_GotoXY (16,26) : SSD1306_GotoXY (0,26) ));

                SSD1306_Puts (OLED_TempBuffer, &Font_16x26, 1);
            }

            currentPageNumber                           = PAGE_1;   /*update the page number*/
            SSD1306_DisplayStatus.allPagePrintStatus    = PAGE_PRINT_RUNNING;

            SSD1306_UpdateScreen();
        }
        /*SOC printing*/
        else if(currentPageNumber == PAGE_1)
        {
            sprintf(OLED_TempBuffer, "%d %%", SOC_ChargePercentage);

            ((SOC_ChargePercentage / 10) == 0) ? SSD1306_GotoXY (48,26):
                ( ((SOC_ChargePercentage / 100) == 0) ? SSD1306_GotoXY (32,26) : SSD1306_GotoXY (16,26) );

            SSD1306_Puts (OLED_TempBuffer, &Font_16x26, 1);

            currentPageNumber                           = PAGE_2;
            SSD1306_DisplayStatus.allPagePrintStatus    = PAGE_PRINT_RUNNING;

            SSD1306_UpdateScreen();

        }
        /*fault printing*/
        else if( (currentPageNumber == PAGE_2) && ((BQ_Faults.SafetyStatus == 1) || (BQ_Faults.PermanentFail == 1)))
        {
            if(OLED_TotalFaultAccumulator == 0)
            {
                (BQ_Faults.COV_Fault == 1U)     ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_COV_FAULT] = 1))   : OLED_TotalFaultAccumulator;
                (BQ_Faults.CUV_Fault == 1U)     ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_CUV_FAULT] = 1))   : OLED_TotalFaultAccumulator;
                (BQ_Faults.OCD_Fault == 1U)     ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_OCD_FAULT] = 1))   : OLED_TotalFaultAccumulator;
                ((BQ_Faults.OCDL_PF == 0U) && (BQ_Faults.OCDL_Fault == 1U))    ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_OCDL_FAULT] = 1))  : OLED_TotalFaultAccumulator;
                (BQ_Faults.OCC_Fault == 1U)     ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_OCC_FAULT] = 1))   : OLED_TotalFaultAccumulator;
                (BQ_Faults.SCD_Fault == 1U)     ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_SCD_FAULT] = 1))   : OLED_TotalFaultAccumulator;
                ((BQ_Faults.SCDL_PF == 0U) && (BQ_Faults.SCDL_Fault == 1U))   ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_SCDL_FAULT] = 1))  : OLED_TotalFaultAccumulator;
                (BQ_Faults.CHG_UC_Fault == 1U)  ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_CHG_UC_FAULT] = 1)) : OLED_TotalFaultAccumulator;

                (BQ_Faults.OTF_Fault == 1U)     ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_OTF_FAULT] = 1))   : OLED_TotalFaultAccumulator;
                (BQ_Faults.OTINT_Fault == 1U)   ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_OTINT_FAULT] = 1)) : OLED_TotalFaultAccumulator;
                (BQ_Faults.OTD_Fault == 1U)     ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_OTD_FAULT] = 1))   : OLED_TotalFaultAccumulator;
                (BQ_Faults.OTC_Fault == 1U)     ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_OTC_FAULT] = 1))   : OLED_TotalFaultAccumulator;

                (BQ_Faults.UTINT_Fault == 1U)   ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_UTINT_FAULT] = 1)) : OLED_TotalFaultAccumulator;
                (BQ_Faults.UTD_Fault == 1U)     ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_UTD_FAULT] = 1))   : OLED_TotalFaultAccumulator;
                (BQ_Faults.UTC_Fault == 1U)     ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_UTC_FAULT] = 1))   : OLED_TotalFaultAccumulator;

                (BQ_Faults.POV_Fault == 1U)     ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_POV_FAULT] = 1))   : OLED_TotalFaultAccumulator;
                (BQ_Faults.PUV_Fault == 1U)     ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_PUV_FAULT] = 1))   : OLED_TotalFaultAccumulator;

                (BQ_Faults.SUV_PF == 1U)        ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_SUV_PF] = 1))      : OLED_TotalFaultAccumulator;
                (BQ_Faults.SOV_PF == 1U)        ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_SOV_PF] = 1))      : OLED_TotalFaultAccumulator;
                (BQ_Faults.CFETF_PF == 1U)      ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_CFETF_PF] = 1))    : OLED_TotalFaultAccumulator;
                (BQ_Faults.DFETF_PF == 1U)      ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_DFETF_PF] = 1))    : OLED_TotalFaultAccumulator;
                (BQ_Faults.SCDL_PF == 1U)       ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_SCDL_PF] = 1))     : OLED_TotalFaultAccumulator;
                (BQ_Faults.OCDL_PF == 1U)       ? ( OLED_TotalFaultAccumulator++, (OLED_FaultBuffer[OLED_OCDL_PF] = 1))     : OLED_TotalFaultAccumulator;
            }

            /*If any fault is detected*/
            if(OLED_TotalFaultAccumulator > 0)
            {
                for(uint8_t counter = lastPrintedFaultIndex; counter < TOTAL_NUMBER_OF_BMS_FAULT; counter ++)
                {
                    if(OLED_FaultBuffer[counter] == 1)
                    {
                        SSD1306_GotoXY (x_Axis,y_Axis);     /*Select the location to print*/

                        switch(counter)
                        {
                            case OLED_COV_FAULT :
                                strcpy(OLED_TempBuffer, "COV:1");
                                lastPrintedFaultIndex = OLED_COV_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_CUV_FAULT :
                                strcpy(OLED_TempBuffer, "CUV:1");
                                lastPrintedFaultIndex = OLED_CUV_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_OCD_FAULT :
                                strcpy(OLED_TempBuffer, "OCD:1");
                                lastPrintedFaultIndex = OLED_OCD_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_OCDL_FAULT :
                                strcpy(OLED_TempBuffer, "ODL:1");
                                lastPrintedFaultIndex = OLED_OCDL_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_OCC_FAULT :
                                strcpy(OLED_TempBuffer, "OCC:1");
                                lastPrintedFaultIndex = OLED_OCC_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_SCD_FAULT :
                                strcpy(OLED_TempBuffer, "SCD:1");
                                lastPrintedFaultIndex = OLED_SCD_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_SCDL_FAULT :
                                strcpy(OLED_TempBuffer, "SDL:1");
                                lastPrintedFaultIndex = OLED_SCDL_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_OTF_FAULT :
                                strcpy(OLED_TempBuffer, "OTF:1");
                                lastPrintedFaultIndex = OLED_OTF_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_OTINT_FAULT :
                                strcpy(OLED_TempBuffer, "OTI:1");
                                lastPrintedFaultIndex = OLED_OTINT_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_OTD_FAULT :
                                strcpy(OLED_TempBuffer, "OTD:1");
                                lastPrintedFaultIndex = OLED_OTD_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_OTC_FAULT :
                                strcpy(OLED_TempBuffer, "OTC:1");
                                lastPrintedFaultIndex = OLED_OTC_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_UTINT_FAULT :
                                strcpy(OLED_TempBuffer, "UTI:1");
                                lastPrintedFaultIndex = OLED_UTINT_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_UTD_FAULT :
                                strcpy(OLED_TempBuffer, "UTD:1");
                                lastPrintedFaultIndex = OLED_UTD_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_UTC_FAULT :
                                strcpy(OLED_TempBuffer, "UTC:1");
                                lastPrintedFaultIndex = OLED_UTC_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_CHG_UC_FAULT :
                                strcpy(OLED_TempBuffer, "CUC:1");
                                lastPrintedFaultIndex = OLED_CHG_UC_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_POV_FAULT :
                                strcpy(OLED_TempBuffer, "POV:1");
                                lastPrintedFaultIndex = OLED_POV_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_PUV_FAULT :
                                strcpy(OLED_TempBuffer, "PUV:1");
                                lastPrintedFaultIndex = OLED_PUV_FAULT;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_SUV_PF :
                                strcpy(OLED_TempBuffer, "SUV:1");
                                lastPrintedFaultIndex = OLED_SUV_PF;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_SOV_PF :
                                strcpy(OLED_TempBuffer, "SOV:1");
                                lastPrintedFaultIndex = OLED_SOV_PF;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_CFETF_PF :
                                strcpy(OLED_TempBuffer, "CFP:1");
                                lastPrintedFaultIndex = OLED_CFETF_PF;
                                OLED_DisplayedFaultAccumulator++;
                                break;

                            case OLED_DFETF_PF :
                                strcpy(OLED_TempBuffer, "DFP:1");
                                lastPrintedFaultIndex = OLED_DFETF_PF;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_SCDL_PF :
                                strcpy(OLED_TempBuffer, "SDL:1");
                                lastPrintedFaultIndex = OLED_SCDL_PF;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                            case OLED_OCDL_PF:
                                strcpy(OLED_TempBuffer, "ODL:1");
                                lastPrintedFaultIndex = OLED_OCDL_PF;
                                OLED_DisplayedFaultAccumulator++;
                                break;
                        }
                        SSD1306_Puts (OLED_TempBuffer, &Font_11x18, 1);

                        /*update X and Y axis*/
                        faultPositionInDisplay += 1;
                        x_Axis                  = (faultPositionInDisplay % 2) * 6 * 11;
                        y_Axis                  = (faultPositionInDisplay / 2) * 18;

                    }
                    /*Max 6 fault can be printed on the OLED display with @Font_11x18 font*/
                    if(faultPositionInDisplay >= 6)
                    {
                        x_Axis                  = 0;
                        y_Axis                  = 0;
                        faultPositionInDisplay  = 0;
                        break;
                    }
                }

                if(OLED_DisplayedFaultAccumulator >= OLED_TotalFaultAccumulator)
                {
                    lastPrintedFaultIndex           = 0;
                    faultPositionInDisplay          = 0;
                    x_Axis                          = 0;
                    y_Axis                          = 0;
                    OLED_TotalFaultAccumulator      = 0;
                    OLED_DisplayedFaultAccumulator  = 0;
                    currentPageNumber               = PAGE_0;
                    SSD1306_DisplayStatus.allPagePrintStatus  = PAGE_PRINT_COMPLETE;
                    memset(OLED_FaultBuffer, 0, sizeof(OLED_FaultBuffer));
                }
            }

            SSD1306_UpdateScreen();     /*Print on display*/
        }

        if((BQ_Faults.SafetyStatus == 0) && (BQ_Faults.PermanentFail == 0) && (currentPageNumber == PAGE_2))
        {
            currentPageNumber                           = PAGE_0;
            SSD1306_DisplayStatus.allPagePrintStatus    = PAGE_PRINT_COMPLETE;
        }
    }
    else if(SSD1306_DisplayStatus.displayPrintAllowStatus == DISPLAY_PRINT_NOT_ALLOWED)
    {
        currentPageNumber                           = PAGE_0;
        SSD1306_DisplayStatus.allPagePrintStatus    = PAGE_PRINT_COMPLETE;

    	SSD1306_Fill (0);
        SSD1306_UpdateScreen();
    }

    /*****Page change detection section start*****/
    if( (SSD1306_DisplayStatus.displayPrintAllowStatus == DISPLAY_PRINT_ALLOWED) /*&& (SSD1306_DisplayStatus.allPagePrintStatus == PAGE_PRINT_RUNNING)*/ )
    {
        (SSD1306_DisplayAccumulator.displayPageChangeDurationTimeAccumulator == -1) ?
            (SSD1306_DisplayAccumulator.displayPageChangeDurationTimeAccumulator = 0 ) : (SSD1306_DisplayAccumulator.displayPageChangeDurationTimeAccumulator += loopSpeed);

        /*NOTE: because of @displayPageChangeStatus present in the last part of function, if page change status is modified that effects on next cycle.
         * So the status always effect on  @displayPageChangeDurationTimeThreshold + @loopSpeed time delay, so @loopSpeed is subtracted to trigger at correct time delay. */
        if( (SSD1306_DisplayAccumulator.displayPageChangeDurationTimeAccumulator + loopSpeed)  >= SSD1306_DisplayConfig.displayPageChangeDurationTimeThreshold)
        {
            SSD1306_DisplayAccumulator.displayPageChangeDurationTimeAccumulator = -1;
            SSD1306_DisplayStatus.displayPageChangeStatus                       = DISPLAY_PAGE_CHANGE_ALLOWED;
        }
        else
        {
            SSD1306_DisplayStatus.displayPageChangeStatus                       = DISPLAY_PAGE_CHANGE_NOT_ALLOWED;
        }
    }
    else
    {
        SSD1306_DisplayAccumulator.displayPageChangeDurationTimeAccumulator = -1;
        SSD1306_DisplayStatus.displayPageChangeStatus                       = DISPLAY_PAGE_CHANGE_ALLOWED;
    }
    /*****Page change detection section end*****/

    memset(OLED_TempBuffer, 0, strlen(OLED_TempBuffer));
}

#endif /*OLED_DISPLAY_FEATURE_STATUS*/
