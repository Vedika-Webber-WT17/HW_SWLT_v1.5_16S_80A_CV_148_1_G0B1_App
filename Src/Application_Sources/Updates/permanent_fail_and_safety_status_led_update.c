
#include "permanent_fail_and_safety_status_led_update.h"
#include "bms_config.h"

/*Variable Below is written by @permanentFailAndSafetyStatus_LED_And_Buzzer_Indication and read by @LPIT_ISR*/
volatile uint8_t PF_BuzzerAlertFlag = 0;

void permanentFailAndSafetyStatus_LED_And_Buzzer_Indication(Struct_BQ769xx_Faults *BQ_Faults)
{

	(BQ_Faults->SafetyStatus == 1) ?  (SF_LED_Toggle()) : (SF_LED_Clear());
	(BQ_Faults->PermanentFail == 1) ? (PF_LED_Toggle()) : (PF_LED_Clear());

	PF_BuzzerAlertFlag = (BQ_Faults->PermanentFail == 1) ? 1 : 0;	/*Buzzer status update*/


#if 0
	/*variable below counts total number of fault triggered */
    volatile uint8_t totalFaultAccumulator = 0;

    /*If more than one fault is triggered then indicate every fault blink sequentially and increment the accumulator in every loop till @totalFaultAccumulator */
    static uint8_t multipleFaultIndicationAccumulator = 0;

    /*it store faults in each index sequentially, one more extra index is allocated because 0th index is used for heart beat LED*/
    uint8_t faultBuffer[TOTAL_NUMBER_OF_BMS_FAULT + 1] = { 0};

    /*It stores final status for LEDs and buffer*/
    volatile uint8_t LED_BuzzerStatusBuffer[5] = {0};

    /*when multiple fault is triggered, below variable is used to hold present fault status which is indicated by LED ,
     * and when next loop comes it hold another fault, so every fault can be indicated by LED sequentially,
     one more extra index is allocated because 0th index is used for heart beat LED*/
    static uint32_t lastFaultStatusBuffer[TOTAL_NUMBER_OF_BMS_FAULT + 1];

    /*if no fault is triggered then return*/
    if(BQ_Faults.SafetyStatus == 0 && BQ_Faults.PermanentFail == 0)
    {
    	WEC_STD_Library_memset(lastFaultStatusBuffer, 0, sizeof(lastFaultStatusBuffer));
    	multipleFaultIndicationAccumulator = 0;

        return;
    }

    /*If permanent fail is triggered then ignore safety status faults*/
    if(BQ_Faults.PermanentFail == 0)
    {
        (BQ_Faults.COV_Fault == 1U)     ? ( totalFaultAccumulator++, (faultBuffer[COV_FAULT_LED] = 1))   : totalFaultAccumulator;
        (BQ_Faults.CUV_Fault == 1U)     ? ( totalFaultAccumulator++, (faultBuffer[CUV_FAULT_LED] = 1))   : totalFaultAccumulator;
        (BQ_Faults.OCD_Fault == 1U)     ? ( totalFaultAccumulator++, (faultBuffer[OCD_FAULT_LED] = 1))   : totalFaultAccumulator;
        (BQ_Faults.OCDL_Fault == 1U)    ? ( totalFaultAccumulator++, (faultBuffer[OCDL_FAULT_LED] = 1))  : totalFaultAccumulator;
        (BQ_Faults.OCC_Fault == 1U)     ? ( totalFaultAccumulator++, (faultBuffer[OCC_FAULT_LED] = 1))   : totalFaultAccumulator;
        (BQ_Faults.SCD_Fault == 1U)     ? ( totalFaultAccumulator++, (faultBuffer[SCD_FAULT_LED] = 1))   : totalFaultAccumulator;
        (BQ_Faults.SCDL_Fault == 1U)    ? ( totalFaultAccumulator++, (faultBuffer[SCDL_FAULT_LED] = 1))  : totalFaultAccumulator;
        (BQ_Faults.CHG_UC_Fault == 1U)  ? ( totalFaultAccumulator++, (faultBuffer[CHG_UC_FAULT_LED] = 1)) : totalFaultAccumulator;

        (BQ_Faults.OTF_Fault == 1U)     ? ( totalFaultAccumulator++, (faultBuffer[OTF_FAULT_LED] = 1))   : totalFaultAccumulator;
        (BQ_Faults.OTINT_Fault == 1U)   ? ( totalFaultAccumulator++, (faultBuffer[OTINT_FAULT_LED] = 1)) : totalFaultAccumulator;
        ((BQ_Faults.OTD_Fault == 1U) || (BQ_Faults.OTC_Fault == 1U)) ?
                                      ( totalFaultAccumulator++, (faultBuffer[OTD_OTC_FAULT_LED] = 1))   : totalFaultAccumulator;
        (BQ_Faults.UTINT_Fault == 1U)   ? ( totalFaultAccumulator++, (faultBuffer[UTINT_FAULT_LED] = 1)) : totalFaultAccumulator;
        ((BQ_Faults.UTD_Fault == 1U) || (BQ_Faults.UTC_Fault == 1U)) ?
                                      ( totalFaultAccumulator++, (faultBuffer[UTD_UTC_FAULT_LED] = 1))   : totalFaultAccumulator;
    }
    (BQ_Faults.SUV_PF == 1U)        ? ( totalFaultAccumulator++, (faultBuffer[SUV_PF_LED] = 1))      : totalFaultAccumulator;
    (BQ_Faults.SOV_PF == 1U)        ? ( totalFaultAccumulator++, (faultBuffer[SOV_PF_LED] = 1))      : totalFaultAccumulator;
    (BQ_Faults.CFETF_PF == 1U)      ? ( totalFaultAccumulator++, (faultBuffer[CFETF_PF_LED] = 1))    : totalFaultAccumulator;
    (BQ_Faults.DFETF_PF == 1U)      ? ( totalFaultAccumulator++, (faultBuffer[DFETF_PF_LED] = 1))    : totalFaultAccumulator;
    (BQ_Faults.SCDL_PF == 1U)       ? ( totalFaultAccumulator++, (faultBuffer[SCDL_PF_LED] = 1))     : totalFaultAccumulator;
    (BQ_Faults.OCDL_PF == 1U)       ? ( totalFaultAccumulator++, (faultBuffer[OCDL_PF_LED] = 1))     : totalFaultAccumulator;

    /*If multiple fault is triggered*/
    if(totalFaultAccumulator > 1)
    {
        for(uint8_t counter = ((BQ_Faults.PermanentFail == 0) ? 0 : SUV_PF_LED); counter < TOTAL_NUMBER_OF_BMS_FAULT/*Maximum fault*/ ; counter ++)
        {
        	/*If corresponding fault is triggered and the fault is not indicated in previous loop then the fault indicates now*/
            if( (faultBuffer[counter] == 1) && (lastFaultStatusBuffer[counter] == 0) )
            {
            	multipleFaultIndicationAccumulator++;

            	/*If all fault is indicated then restart the @multipleFaultIndicationAccumulator */
                if(multipleFaultIndicationAccumulator >= totalFaultAccumulator)
                {
                	WEC_STD_Library_memset(lastFaultStatusBuffer, 0, sizeof(lastFaultStatusBuffer));
                    multipleFaultIndicationAccumulator = 0;
                }
                else
                {
                	lastFaultStatusBuffer[counter] = 0x1; /*remember the present fault which is indicated by LED*/
                }

                LED_BuzzerStatusBuffer[0] = ((counter >> 0) & 0x1);
                LED_BuzzerStatusBuffer[1] = ((counter >> 1) & 0x1);
                LED_BuzzerStatusBuffer[2] = ((counter >> 2) & 0x1);
                LED_BuzzerStatusBuffer[3] = ((counter >> 3) & 0x1);
                LED_BuzzerStatusBuffer[4] = ((counter >> 4) & 0xF);

                break;
            }
        }
    }
    else /*If single fault is triggered*/
    {
        for(uint8_t counter = 0;counter < TOTAL_NUMBER_OF_BMS_FAULT/*Maximum fault*/ ; counter ++)
        {
            if(faultBuffer[counter] == 1)
            {
            	WEC_STD_Library_memset(lastFaultStatusBuffer, 0, sizeof(lastFaultStatusBuffer));
            	multipleFaultIndicationAccumulator = 0;

                LED_BuzzerStatusBuffer[0] = ((counter >> 0) & 0x1);
                LED_BuzzerStatusBuffer[1] = ((counter >> 1) & 0x1);
                LED_BuzzerStatusBuffer[2] = ((counter >> 2) & 0x1);
                LED_BuzzerStatusBuffer[3] = ((counter >> 3) & 0x1);
                LED_BuzzerStatusBuffer[4] = ((counter >> 4) & 0xF);

                break;
            }
        }
    }

    (LED_BuzzerStatusBuffer[0] == 1) ? PF_SOC_LED_1_Set() : PF_SOC_LED_1_Clear();	/*LED 1 status update*/
    (LED_BuzzerStatusBuffer[1] == 1) ? PF_SOC_LED_2_Set() : PF_SOC_LED_2_Clear();	/*LED 2 status update*/
    (LED_BuzzerStatusBuffer[2] == 1) ? PF_SOC_LED_3_Set() : PF_SOC_LED_3_Clear();	/*LED 3 status update*/
    (LED_BuzzerStatusBuffer[3] == 1) ? PF_SOC_LED_4_Set() : PF_SOC_LED_4_Clear();	/*LED 4 status update*/
    (LED_BuzzerStatusBuffer[4] != 0) ? (PF_BuzzerAlertFlag = 1) : (PF_BuzzerAlertFlag = 0);	/*Buzzer status update*/
#endif

}
