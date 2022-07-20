/*
 * read_and_filter_cell_voltage.c
 *
 *  Created on: 07-Jul-2021
 *      Author: Admin
 */

#include "board_defines.h"
#include "state_update.h"

static int16_t previousCellVoltage[BMS_MAX_CELL_CAPACITY];

static uint8_t initializePreviousCellVoltageFlag = 0;

/*Buffer holds, number of times each cell is filtered in respective index*/
static int16_t filteredCellAccumulatedCount[BMS_MAX_CELL_CAPACITY];


/*Function filter voltage spike comes due to autonomous balancing*/
uint16_t filterCellVoltage(int16_t cellVoltage[], const uint8_t cellBalanceFlag[] )
{
	/*below buffer holds, difference between present cell voltage and previous cell voltage */
	int16_t deltaCellVoltage[BMS_MAX_CELL_CAPACITY] = { 0 };

	int16_t minimumCellDeltaVoltage = 0;

	uint8_t initializeMinimumCellDeltaVoltageFlag = 0;

	uint8_t totalNumberOfCellBalanceAccumulator = 0;

	/*One time initialization for previous cell voltage buffer for reference*/
	if(initializePreviousCellVoltageFlag == 0)
	{
		for(uint8_t counter = 0; counter < activeCells.maxCellCapacity; counter ++)
		{
			if( ( (activeCells.activeCells >> counter) & 0x1 ) == 0x1)
			{
				previousCellVoltage[counter] = cellVoltage[counter];
			}
		}

		initializePreviousCellVoltageFlag = 1;
	}

	/*Add compensation to cell 16*/
	for(uint8_t counter = 0; counter < activeCells.maxCellCapacity; counter ++)
	{
		if( ( (activeCells.activeCells >> counter) & 0x1 ) == 0x1)
		{
			if(cellBalanceFlag[counter] == 1)
			{
				totalNumberOfCellBalanceAccumulator++;
			}
		}
	}
	cellVoltage[activeCells.maxCellCapacity - 1] += (int16_t)(0.035/*current drop*/ * totalNumberOfCellBalanceAccumulator * 20/*20 ohm resistor*/);

	if(totalNumberOfCellBalanceAccumulator > 0)
	{
		/*loop find the minimum cell voltage difference i.e. @minimumCellDeltaVoltage */
		for(uint8_t counter = 0; counter < activeCells.maxCellCapacity; counter ++)
		{
			if( ( (activeCells.activeCells >> counter) & 0x1 ) == 0x1)
			{
				deltaCellVoltage[counter] = previousCellVoltage[counter] - cellVoltage[counter];

				/*condition below is used to ignore positive spikes in cell voltage and consider negative spikes due to cell balance*/
				if(deltaCellVoltage[counter] >= 0)
				{
					/*first time of every function call take one cell voltage as reference*/
					if(initializeMinimumCellDeltaVoltageFlag == 0)
					{
						minimumCellDeltaVoltage = deltaCellVoltage[counter];

						initializeMinimumCellDeltaVoltageFlag = 1;
					}
					else if(minimumCellDeltaVoltage > deltaCellVoltage[counter])
					{
						minimumCellDeltaVoltage = deltaCellVoltage[counter];
					}
				}
			}
		}

		/*loop check and filters each cell voltage if all condition met*/
		for(uint8_t counter = 0; counter < activeCells.maxCellCapacity; counter ++)
		{
			if( ( (activeCells.activeCells >> counter) & 0x1 ) == 0x1)
			{
				if( (deltaCellVoltage[counter] >= (minimumCellDeltaVoltage + MIN_FILTER_VOLTAGE_THRESHOLD)) &&
					(deltaCellVoltage[counter] <= (minimumCellDeltaVoltage + MAX_FILTER_VOLTAGE_THRESHOLD)) )
				{
					/*If cell is filtered continuously for @MAX_NO_OF_FILTER_FOR_EACH_CELL times then the corresponding cell filter is ignored*/
					if(filteredCellAccumulatedCount[counter] < MAX_NO_OF_FILTER_FOR_EACH_CELL)
					{
						cellVoltage[counter] = previousCellVoltage[counter];

						filteredCellAccumulatedCount[counter] += 1;
					}
				}
				else if(filteredCellAccumulatedCount[counter] > 0)
				{
					filteredCellAccumulatedCount[counter] -= 1;
				}

				/*update previous cell voltage for next cycle*/
				previousCellVoltage[counter] = cellVoltage[counter];
			}
		}
	}
	else
	{
		for(uint8_t counter = 0; counter < activeCells.maxCellCapacity; counter ++)
		{
			if( ( (activeCells.activeCells >> counter) & 0x1 ) == 0x1)
			{
				/*update previous cell voltage for next cycle*/
				previousCellVoltage[counter] = cellVoltage[counter];
			}
		}
	}
	return 0;
}

