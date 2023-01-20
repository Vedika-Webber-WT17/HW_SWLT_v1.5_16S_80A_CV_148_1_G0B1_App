/*
 * bq769xx_temperature_sensor.c
 *
 *  Created on: 25-Jun-2021
 *      Author: Admin
 */

#include "main.h"
#include "peripherals.h"
#include "bq769xx_temperature_sensor_update.h"

/***********************************LOOK UP TABLE***************************************/

int32_t resisterTable[] = { 337503, 243332, 177496, 130859, 97428, 73230, 55529, 42467, 32747, 25450, 19932, 15727,
						 	 12498, 10000, 8054, 6529, 5324, 4366, 3601, 2985, 2488, 2083, 1752, 1480, 1256, 1070,
							 916, 787, 679, 588, 512, 446, 391, 343};

int32_t tempTable[]	 = { -40, -35, -30, -25, -20, -15, -10, -5, 0, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 75,
						 	 80, 85, 90, 95, 100, 105, 110, 115, 120, 125};
/****************************************************************************************/

/*****************OTC Fault****************/
volatile Struct_Fault_Parameters OTC_Config =
{
	.faultThreshold			= OTC_FAULT_TRIGGER_THRESHOLD,
	.faultTriggerDelay		= OTC_FAULT_TRIGGER_DELAY,

	.recoveryThreshold_1	= OTC_FAULT_RECOVERY_THRESHOLD_1,
	.recoveryDelay_1		= BQ_PROT_RECOVERY_TIME,

	.recoveryThreshold_2	= OTC_FAULT_RECOVERY_THRESHOLD_2,
	.recoveryDelay_2		= BQ_PROT_RECOVERY_TIME
};
static Struct_Fault_Accumulators OTC_faultDelayAccumulator =
{
		.faultAccumulatedCounts		 = -1,
		.recoveryAccumulatedCounts_1 = -1,
		.recoveryAccumulatedCounts_2 = -1
};

 /*****************OTD Fault****************/
volatile Struct_Fault_Parameters OTD_Config =
{
	.faultThreshold			= OTD_FAULT_TRIGGER_THRESHOLD,
	.faultTriggerDelay		= OTD_FAULT_TRIGGER_DELAY,

	.recoveryThreshold_1	= OTD_FAULT_RECOVERY_THRESHOLD_1,
	.recoveryDelay_1		= BQ_PROT_RECOVERY_TIME,

	.recoveryThreshold_2	= OTD_FAULT_RECOVERY_THRESHOLD_2,
	.recoveryDelay_2		= BQ_PROT_RECOVERY_TIME
};
static Struct_Fault_Accumulators OTD_faultDelayAccumulator =
{
		.faultAccumulatedCounts		 = -1,
		.recoveryAccumulatedCounts_1 = -1,
		.recoveryAccumulatedCounts_2 = -1
};

/*****************OTF Fault****************/
volatile Struct_Fault_Parameters OTF_Config =
{
	.faultThreshold			= OTF_FAULT_TRIGGER_THRESHOLD,
	.faultTriggerDelay		= OTF_FAULT_TRIGGER_DELAY,

	.recoveryThreshold_1	= OTF_FAULT_RECOVERY_THRESHOLD_1,
	.recoveryDelay_1		= BQ_PROT_RECOVERY_TIME,

	.recoveryThreshold_2	= OTF_FAULT_RECOVERY_THRESHOLD_2,
	.recoveryDelay_2		= BQ_PROT_RECOVERY_TIME
};
static Struct_Fault_Accumulators OTF_faultDelayAccumulator =
{
		.faultAccumulatedCounts		 = -1,
		.recoveryAccumulatedCounts_1 = -1,
		.recoveryAccumulatedCounts_2 = -1
};

/*****************UTF Fault****************/
volatile Struct_Fault_Parameters UTF_Config =
{
	.faultThreshold			= UTF_FAULT_TRIGGER_THRESHOLD,
	.faultTriggerDelay		= UTF_FAULT_TRIGGER_DELAY,

	.recoveryThreshold_1	= UTF_FAULT_RECOVERY_THRESHOLD_1,
	.recoveryDelay_1		= BQ_PROT_RECOVERY_TIME,

	.recoveryThreshold_2	= UTF_FAULT_RECOVERY_THRESHOLD_2,
	.recoveryDelay_2		= BQ_PROT_RECOVERY_TIME
};
static Struct_Fault_Accumulators UTF_faultDelayAccumulator =
{
		.faultAccumulatedCounts		 = -1,
		.recoveryAccumulatedCounts_1 = -1,
		.recoveryAccumulatedCounts_2 = -1
};

/*****************UTC Fault****************/
volatile Struct_Fault_Parameters UTC_Config =
{
	.faultThreshold			= UTC_FAULT_TRIGGER_THRESHOLD,
	.faultTriggerDelay		= UTC_FAULT_TRIGGER_DELAY,

	.recoveryThreshold_1	= UTC_FAULT_RECOVERY_THRESHOLD_1,
	.recoveryDelay_1		= BQ_PROT_RECOVERY_TIME,

	.recoveryThreshold_2	= UTC_FAULT_RECOVERY_THRESHOLD_2,
	.recoveryDelay_2		= BQ_PROT_RECOVERY_TIME
};
static Struct_Fault_Accumulators UTC_faultDelayAccumulator =
{
		.faultAccumulatedCounts		 = -1,
		.recoveryAccumulatedCounts_1 = -1,
		.recoveryAccumulatedCounts_2 = -1
};

/*****************UTD Fault****************/
volatile Struct_Fault_Parameters UTD_Config =
{
	.faultThreshold			= UTD_FAULT_TRIGGER_THRESHOLD,
	.faultTriggerDelay		= UTD_FAULT_TRIGGER_DELAY,

	.recoveryThreshold_1	= UTD_FAULT_RECOVERY_THRESHOLD_1,
	.recoveryDelay_1		= BQ_PROT_RECOVERY_TIME,

	.recoveryThreshold_2	= UTD_FAULT_RECOVERY_THRESHOLD_2,
	.recoveryDelay_2		= BQ_PROT_RECOVERY_TIME
};
static Struct_Fault_Accumulators UTD_faultDelayAccumulator =
{
		.faultAccumulatedCounts		 = -1,
		.recoveryAccumulatedCounts_1 = -1,
		.recoveryAccumulatedCounts_2 = -1
};

/*Written by @read_BQ_TemperatureAndUpdateFaults and read by @read_BQ_TemperatureAndUpdateFaults, @ampere_SOP, @send_BMS_DataToClientThrough_CAN,
 * @permanentFailAndSafetyStatus_LED_And_Buzzer_Indication, @sendRuntimeDataToSerialMonitor, @task_Handler, @analyzeThermalRunaway*/
volatile int16_t maxCellTemperature = 0, minCellTemperature = 0;

static uint32_t channel[] = {ADC_CHANNEL_4, ADC_CHANNEL_5, ADC_CHANNEL_6};
extern volatile uint8_t ADC_ScanComplete;
extern ADC_HandleTypeDef hadc1;

int16_t BQ_TemperatureGain[2] = {1014/*less than equal 50 C*/, 1056/*greater than 52 C*/};
int16_t ST_TemperatureGain[2] = {1082/*less than equal 46 C*/, 1178/*greater than 46 C*/};

static void tmperatureOffsetAndGainCalibration(Struct_Tempearature_In_Celsius * temperatureInCelsius)
{
	/*BQ temperature sensor calibration*/
	if(temperatureInCelsius->BQ_CFETOFF_Temp <= 500)
	{
		temperatureInCelsius->BQ_CFETOFF_Temp = (((double)temperatureInCelsius->BQ_CFETOFF_Temp * BQ_TemperatureGain[0]) / 10000);
	}
	else if((temperatureInCelsius->BQ_CFETOFF_Temp > 500) &&(temperatureInCelsius->BQ_CFETOFF_Temp < 520))
	{
		/*In transient period the temperature data skips some temperature range so,  ((54.912 is higher transient range, 50.7 is lower transient range and 18 is (519 - 501 = 18) */
		temperatureInCelsius->BQ_CFETOFF_Temp = (((double)500 * BQ_TemperatureGain[0]) / 10000) + (0.234/*(54.912  - 50.7) / 18*/ * (temperatureInCelsius->BQ_CFETOFF_Temp - 500));
	}
	else if(temperatureInCelsius->BQ_CFETOFF_Temp >= 520)
	{
		temperatureInCelsius->BQ_CFETOFF_Temp = (((double)temperatureInCelsius->BQ_CFETOFF_Temp * BQ_TemperatureGain[1]) / 10000);
	}

	if(temperatureInCelsius->BQ_HDQ_Temp <= 500)
	{
		temperatureInCelsius->BQ_HDQ_Temp = (((double)temperatureInCelsius->BQ_HDQ_Temp * BQ_TemperatureGain[0]) / 10000);
	}
	else if((temperatureInCelsius->BQ_HDQ_Temp > 500) &&(temperatureInCelsius->BQ_HDQ_Temp < 520))
	{
		/*In transient period the temperature data skips some temperature range so,  ((54.912 is higher transient range, 50.7 is lower transient range and 18 is (519 - 501 = 18) */
		temperatureInCelsius->BQ_HDQ_Temp = (((double)500 * BQ_TemperatureGain[0]) / 10000) + (0.234/*(54.912  - 50.7) / 18*/ * (temperatureInCelsius->BQ_HDQ_Temp - 500));
	}
	else if(temperatureInCelsius->BQ_HDQ_Temp >= 520)
	{
		temperatureInCelsius->BQ_HDQ_Temp = (((double)temperatureInCelsius->BQ_HDQ_Temp * BQ_TemperatureGain[1]) / 10000);
	}

	if(temperatureInCelsius->BQ_InternalTemp <= 50)
	{
		temperatureInCelsius->BQ_InternalTemp = (((double)temperatureInCelsius->BQ_InternalTemp * BQ_TemperatureGain[0]) / 1000);
	}
	else if((temperatureInCelsius->BQ_InternalTemp > 50) &&(temperatureInCelsius->BQ_InternalTemp < 52))
	{
		/*In transient period the temperature data skips some temperature range so,  ((54.912 is higher transient range, 50.7 is lower transient range and 18 is (519 - 501 = 18) */
		temperatureInCelsius->BQ_InternalTemp = (((double)50 * BQ_TemperatureGain[0]) / 1000) + (0.234/*(54.912  - 50.7) / 18*/ * (temperatureInCelsius->BQ_InternalTemp - 50));
	}
	else if(temperatureInCelsius->BQ_InternalTemp >= 52)
	{
		temperatureInCelsius->BQ_InternalTemp = (((double)temperatureInCelsius->BQ_InternalTemp * BQ_TemperatureGain[1]) / 1000);
	}

	if(temperatureInCelsius->BQ_TS1_Temp <= 500)
	{
		temperatureInCelsius->BQ_TS1_Temp = (((double)temperatureInCelsius->BQ_TS1_Temp * BQ_TemperatureGain[0]) / 10000);
	}
	else if((temperatureInCelsius->BQ_TS1_Temp > 500) &&(temperatureInCelsius->BQ_TS1_Temp < 520))
	{
		/*In transient period the temperature data skips some temperature range so,  ((54.912 is higher transient range, 50.7 is lower transient range and 18 is (519 - 501 = 18) */
		temperatureInCelsius->BQ_TS1_Temp = (((double)500 * BQ_TemperatureGain[0]) / 10000) + (0.234/*(54.912  - 50.7) / 18*/ * (temperatureInCelsius->BQ_TS1_Temp - 500));
	}
	else if(temperatureInCelsius->BQ_TS1_Temp >= 520)
	{
		temperatureInCelsius->BQ_TS1_Temp = (((double)temperatureInCelsius->BQ_TS1_Temp * BQ_TemperatureGain[1]) / 10000);
	}

	if(temperatureInCelsius->BQ_TS3_Temp <= 500)
	{
		temperatureInCelsius->BQ_TS3_Temp = (((double)temperatureInCelsius->BQ_TS3_Temp * BQ_TemperatureGain[0]) / 10000);
	}
	else if((temperatureInCelsius->BQ_TS3_Temp > 500) &&(temperatureInCelsius->BQ_TS3_Temp < 520))
	{
		/*In transient period the temperature data skips some temperature range so,  ((54.912 is higher transient range, 50.7 is lower transient range and 18 is (519 - 501 = 18) */
		temperatureInCelsius->BQ_TS3_Temp = (((double)500 * BQ_TemperatureGain[0]) / 10000) + (0.234/*(54.912  - 50.7) / 18*/ * (temperatureInCelsius->BQ_TS3_Temp - 500));
	}
	else if(temperatureInCelsius->BQ_TS3_Temp >= 520)
	{
		temperatureInCelsius->BQ_TS3_Temp = (((double)temperatureInCelsius->BQ_TS3_Temp * BQ_TemperatureGain[1]) / 10000);
	}

	/*ST temperature sensor calibration*/
	if(temperatureInCelsius->controller_TS1_Temp <= 460)
	{
		temperatureInCelsius->controller_TS1_Temp = (((double)temperatureInCelsius->controller_TS1_Temp * ST_TemperatureGain[0]) / 10000);
	}
	else if((temperatureInCelsius->controller_TS1_Temp > 460) &&(temperatureInCelsius->controller_TS1_Temp < 480))
	{
		/*In transient period the temperature data skips some temperature range so,  ((54.544 is higher transient temp. range, 49.772 is lower transient temp. range and 18 is (479 - 461 = 18) */
		temperatureInCelsius->controller_TS1_Temp = (((double)460 * ST_TemperatureGain[0]) / 10000) + (0.265/*(54.544 - 49.772) / 18*/ * (temperatureInCelsius->controller_TS1_Temp - 460));
	}
	else if(temperatureInCelsius->controller_TS1_Temp >= 480)
	{
		temperatureInCelsius->controller_TS1_Temp = ( (((double)temperatureInCelsius->controller_TS1_Temp * ST_TemperatureGain[1]) / 10000) - 2/*Subtracting constant offset*/ );
	}

	if(temperatureInCelsius->controller_TS2_Temp <= 460)
	{
		temperatureInCelsius->controller_TS2_Temp = (((double)temperatureInCelsius->controller_TS2_Temp * ST_TemperatureGain[0]) / 10000);
	}
	else if((temperatureInCelsius->controller_TS2_Temp > 460) &&(temperatureInCelsius->controller_TS2_Temp < 480))
	{
		/*In transient period the temperature data skips some temperature range so,  ((54.544 is higher transient temp. range, 49.772 is lower transient temp. range and 18 is (479 - 461 = 18) */
		temperatureInCelsius->controller_TS2_Temp = (((double)460 * ST_TemperatureGain[0]) / 10000) + (0.265/*(54.544 - 49.772) / 18*/ * (temperatureInCelsius->controller_TS2_Temp - 460));
	}
	else if(temperatureInCelsius->controller_TS2_Temp >= 480)
	{
		temperatureInCelsius->controller_TS2_Temp = ( (((double)temperatureInCelsius->controller_TS2_Temp * ST_TemperatureGain[1]) / 10000) - 2/*Subtracting constant offset*/ );
	}

	if(temperatureInCelsius->controller_TS3_Temp <= 460)
	{
		temperatureInCelsius->controller_TS3_Temp = (((double)temperatureInCelsius->controller_TS3_Temp * ST_TemperatureGain[0]) / 10000);
	}
	else if((temperatureInCelsius->controller_TS3_Temp > 460) &&(temperatureInCelsius->controller_TS3_Temp < 480))
	{
		/*In transient period the temperature data skips some temperature range so,  ((54.544 is higher transient temp. range, 49.772 is lower transient temp. range and 18 is (479 - 461 = 18) */
		temperatureInCelsius->controller_TS3_Temp = (((double)460 * ST_TemperatureGain[0]) / 10000) + (0.265/*(54.544 - 49.772) / 18*/ * (temperatureInCelsius->controller_TS3_Temp - 460));
	}
	else if(temperatureInCelsius->controller_TS3_Temp >= 480)
	{
		temperatureInCelsius->controller_TS3_Temp = ( (((double)temperatureInCelsius->controller_TS3_Temp * ST_TemperatureGain[1]) / 10000) - 2/*Subtracting constant offset*/ );
	}

}

 uint16_t read_BQ_TemperatureAndUpdateFaults(Struct_Tempearature_In_Celsius * temperatureInCelsius, Struct_BQ769xx_Faults *BQ_Faults, int32_t currentValue, int32_t loopSpeed)
 {
	uint8_t buffer[40];

	int16_t temperatureArray[TOTAL_TEMP_SENSOR] = { 0 };			/*It holds all temperature sensor value  to find maximum and minimum temperature*/

	Struct_Tempearature_Raw_data temperatureRawData;

	/*read the raw temperature data from BQ*/
	getDataFromSubCommand(DASTATUS6, buffer, 32);

	temperatureRawData.BQ_CFETOFF_RawData	= *((int32_t *)buffer + 3);
	temperatureRawData.BQ_TS1_RawData 		= *((int32_t *)buffer + 6);

	getDataFromSubCommand(DASTATUS7 , buffer, 8);

	temperatureRawData.BQ_TS3_RawData       = *(int32_t *)buffer;
	temperatureRawData.BQ_HDQ_RawData 		= *((int32_t *)buffer + 1);

	readWithDirectCommand(INT_TEMPERATURE, (uint8_t *)buffer, 2);
	temperatureInCelsius->BQ_InternalTemp = *(int16_t *)&buffer[0];
	temperatureInCelsius->BQ_InternalTemp = (((double)temperatureInCelsius->BQ_InternalTemp / 10) - 273.15);

	for(uint8_t counter = 0; counter < 3; counter ++)
	{
		select_ADC_Channel(channel[counter], ADC_REGULAR_RANK_1);
		HAL_ADC_Start_IT(&hadc1);

		while(ADC_ScanComplete != 1)
		{
		  ;
		}
		HAL_ADC_Stop_IT(&hadc1);
		ADC_ConversionStop(&hadc1);
		ADC_ScanComplete = 0;

		if(counter == 0)
		{
			temperatureRawData.Controller_TS1_RawData = HAL_ADC_GetValue(&hadc1);
			temperatureInCelsius->controller_TS1_Temp = getTemperatureFromResistance( getResistanceFromVolt( (temperatureRawData.Controller_TS1_RawData * EXTERNAL_REF_VOLTAGE / 4095) ));
		}
		else if(counter == 1)
		{
			temperatureRawData.Controller_TS2_RawData = HAL_ADC_GetValue(&hadc1);
			temperatureInCelsius->controller_TS2_Temp = getTemperatureFromResistance( getResistanceFromVolt( (temperatureRawData.Controller_TS2_RawData * EXTERNAL_REF_VOLTAGE / 4095) ));
		}
		else if(counter == 2)
		{
			temperatureRawData.Controller_TS3_RawData = HAL_ADC_GetValue(&hadc1);
			temperatureInCelsius->controller_TS3_Temp = getTemperatureFromResistance( getResistanceFromVolt( (temperatureRawData.Controller_TS3_RawData * EXTERNAL_REF_VOLTAGE / 4095) ));
		}
	}
	/*convert raw data to temperature*/
	temperatureInCelsius->BQ_CFETOFF_Temp	= getTemperatureFromResistance( getResistanceFromVolt( convertDataIntoVolt(temperatureRawData.BQ_CFETOFF_RawData) ));
	temperatureInCelsius->BQ_TS1_Temp		= getTemperatureFromResistance( getResistanceFromVolt( convertDataIntoVolt(temperatureRawData.BQ_TS1_RawData) ));
	temperatureInCelsius->BQ_TS3_Temp		= getTemperatureFromResistance( getResistanceFromVolt( convertDataIntoVolt(temperatureRawData.BQ_TS3_RawData) ));
	temperatureInCelsius->BQ_HDQ_Temp		= getTemperatureFromResistance( getResistanceFromVolt( convertDataIntoVolt(temperatureRawData.BQ_HDQ_RawData) ));

	tmperatureOffsetAndGainCalibration(temperatureInCelsius);

	/*store all cell temperature in one array to find minimum and maximum temperature*/
	temperatureArray[0] = temperatureInCelsius->BQ_CFETOFF_Temp;
	temperatureArray[1] = temperatureInCelsius->BQ_TS1_Temp;
	temperatureArray[2] = temperatureInCelsius->BQ_HDQ_Temp;
	temperatureArray[3] = temperatureInCelsius->controller_TS1_Temp;
	temperatureArray[4] = temperatureInCelsius->controller_TS2_Temp;
	temperatureArray[5] = temperatureInCelsius->controller_TS3_Temp;

	/*find minimum and maximum temperature*/
	for(volatile uint8_t counter = 0; counter < (TOTAL_TEMP_SENSOR - 1)/*As one sensor is used for MOSFET*/; counter ++)
	{
		/*first time store temperature value without compare to get reference temperature*/
		if(counter == 0)
		{
			maxCellTemperature = temperatureArray[counter];
			minCellTemperature	= temperatureArray[counter];
		}
		else
		{
			if(temperatureArray[counter] > maxCellTemperature)
			{
				maxCellTemperature	= temperatureArray[counter];
			}
			if(temperatureArray[counter] < minCellTemperature)
			{
				minCellTemperature	= temperatureArray[counter];
			}
		}
	}

	/*now check and update the over temperature faults*/

	BQ_Faults->OTC_Fault = analyseOverFault(BQ_Faults->OTC_Fault, maxCellTemperature, OTC_Config, &OTC_faultDelayAccumulator, loopSpeed);

	BQ_Faults->OTD_Fault = analyseOverFault(BQ_Faults->OTD_Fault, maxCellTemperature, OTD_Config, &OTD_faultDelayAccumulator, loopSpeed);

	BQ_Faults->OTF_Fault = analyseOverFault(BQ_Faults->OTF_Fault, temperatureInCelsius->BQ_TS3_Temp, OTF_Config, &OTF_faultDelayAccumulator, loopSpeed);


	/*now check and update the under temperature faults*/

	BQ_Faults->UTC_Fault = analyseUnderFault(BQ_Faults->UTC_Fault, minCellTemperature, UTC_Config, &UTC_faultDelayAccumulator, loopSpeed);

	BQ_Faults->UTD_Fault = analyseUnderFault(BQ_Faults->UTD_Fault, minCellTemperature, UTD_Config, &UTD_faultDelayAccumulator, loopSpeed);

	BQ_Faults->UTF_Fault = analyseUnderFault(BQ_Faults->UTF_Fault, temperatureInCelsius->BQ_TS3_Temp, UTF_Config, &UTF_faultDelayAccumulator, loopSpeed);

	return 0;
 }

int32_t convertDataIntoVolt(int32_t ADC_Value)
{
	int32_t voltage;

	voltage = ((double)ADC_Value * (double)BQ_ADC_LSB_COUNT_ADCIN_MEASUREMENT) / 1000;    /*multiply 1000 to convert to millivolt*/

	return voltage;
}

int32_t getResistanceFromVolt(int32_t dataInVolt)
{
	int32_t thermResister;

	/*Voltage divider formula for sense resistor connect to ground and pull up resistor is connected to positive terminal*/
	thermResister = (PULL_UP_RESISTOR * (((EXTERNAL_REF_VOLTAGE * 1000) / (EXTERNAL_REF_VOLTAGE - dataInVolt)) - (1 * 1000))) / 1000;		// multiplying 1000 & dividing 1000 for getting the accuracy in division, so in total result there will be no change

	return thermResister;
}
int32_t getTemperatureFromResistance(int32_t thermResister)
{
	int32_t  centigradeValue, i,checkTable = 0;     //y=m*x+b is the equation for two point from a line.
	int32_t b = 0, m1 = 0;
	for(i = 0; i < 32; i++)		//32 is the limit because final index is 33 and calculate 2 data at a time.so in 32 index we will check 32 and 33 index value
    {
        if(	( thermResister < resisterTable[i] ) && ( thermResister > resisterTable[i+1] )	)	//check the range in Lookup table
        {
            /*get slope m=y2-y1/x2-x1, but calculate m1=1/m for accuracy in our calculation*/
            m1 =(resisterTable[i] - resisterTable[i+1]) / (tempTable[i] - tempTable[i+1]);

            /*get interface b=y-m*x; but multiply 10 for getting accuracy*/
            b = (tempTable[i] * 10)-((resisterTable[i] * 10) / m1);

            /*Convert centigrade into deci-centigrade*/
            centigradeValue = ( ((thermResister * 10) / m1) + b);

            /*Make checkTable equal to 1 to indicate that correct data is received*/
            checkTable = 1;

            break;		//Break the loop after getting data from lookup table
        }
    }
    if(checkTable == 0)
    {
        if(thermResister > 337503)
        {
            centigradeValue = -1280;		//If we receive wrong value then we give our predefined value to check error in output.
        }
        else
        {
            centigradeValue = 1280;		//If we receive wrong value then we give our predefined value to check error in output.
        }
    }
    return centigradeValue;
}
