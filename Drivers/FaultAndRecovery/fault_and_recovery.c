
/*application specific include*/
#include "fault_and_recovery.h"

//TODO: check  if the signal is below recovery_2 threshold then , recovery_1 should consider it or not.


uint8_t analyseOverFault(uint8_t overFaultStatus, int32_t signalValue, Struct_Fault_Parameters faultParameter, Struct_Fault_Accumulators *faultAccumulator, int32_t loopSpeed)
{
	if(overFaultStatus == 0)
	{
		if(signalValue >= faultParameter.faultThreshold)
		{
			/*if fault triggered, then check if first time fault triggered then set accumulator to zero otherwise increment it.*/
			(faultAccumulator->faultAccumulatedCounts == -1) ? (faultAccumulator->faultAccumulatedCounts = 0 ) : (faultAccumulator->faultAccumulatedCounts += loopSpeed);

			if(faultAccumulator->faultAccumulatedCounts >= faultParameter.faultTriggerDelay)
			{
				faultAccumulator->faultAccumulatedCounts		= -1;
				faultAccumulator->recoveryAccumulatedCounts_1 	= -1;
				faultAccumulator->recoveryAccumulatedCounts_2 	= -1;

				return 1;		/*over fault triggered*/
			}

			else if(faultAccumulator->faultAccumulatedCounts < faultParameter.faultTriggerDelay)
			{
				return 0;
			}
		}

		else if(signalValue < faultParameter.faultThreshold)
		{
			/*check if already accumulator is incremented or not*/
			if(faultAccumulator->faultAccumulatedCounts > -1)
			{
				(faultAccumulator->faultAccumulatedCounts < loopSpeed)  ? faultAccumulator->faultAccumulatedCounts = -1 : (faultAccumulator->faultAccumulatedCounts -= loopSpeed ) ;
			}
			return 0;
		}
	}

	else if(overFaultStatus == 1)
	{
		/********check for recover_1 threshold start********/

		if( signalValue <= faultParameter.recoveryThreshold_1 )
		{
			/*if fault recovery occurred then check if first time fault triggered then set accumulator to zero otherwise increment it.*/
			(faultAccumulator->recoveryAccumulatedCounts_1 == -1) ? (faultAccumulator->recoveryAccumulatedCounts_1 = 0 ) : (faultAccumulator->recoveryAccumulatedCounts_1 += loopSpeed);

			if(faultAccumulator->recoveryAccumulatedCounts_1 >= faultParameter.recoveryDelay_1)
			{
				faultAccumulator->faultAccumulatedCounts		= -1;
				faultAccumulator->recoveryAccumulatedCounts_1	= -1;
				faultAccumulator->recoveryAccumulatedCounts_2 	= -1;

				return 0;		/*over fault recovered*/
			}
		}
		else if( signalValue > faultParameter.recoveryThreshold_1 )
		{
			/*check if already accumulator_1 is incremented or not*/
			if(faultAccumulator->recoveryAccumulatedCounts_1 > -1)
			{
				faultAccumulator->recoveryAccumulatedCounts_1 < loopSpeed  ? faultAccumulator->recoveryAccumulatedCounts_1 = -1 : (faultAccumulator->recoveryAccumulatedCounts_1 -= loopSpeed ) ;
			}
		}
		/********check for recover_1 threshold end ********/

		/********check for recover_2 threshold start********/
		if( signalValue <= faultParameter.recoveryThreshold_2 )
		{
			/*if fault recovery occurred then check if first time fault triggered then set accumulator to zero otherwise increment it.*/
			(faultAccumulator->recoveryAccumulatedCounts_2 == -1) ? (faultAccumulator->recoveryAccumulatedCounts_2 = 0 ) : (faultAccumulator->recoveryAccumulatedCounts_2 += loopSpeed);

			if(faultAccumulator->recoveryAccumulatedCounts_2 >= faultParameter.recoveryDelay_2)
			{
				faultAccumulator->faultAccumulatedCounts		= -1;
				faultAccumulator->recoveryAccumulatedCounts_1	= -1;
				faultAccumulator->recoveryAccumulatedCounts_2 	= -1;

				return 0;		/*over fault recovered*/
			}
		}
		else if( signalValue > faultParameter.recoveryThreshold_2 )
		{
			/*check if already accumulator_2 is incremented or not*/
			if(faultAccumulator->recoveryAccumulatedCounts_2 > -1)
			{
				faultAccumulator->recoveryAccumulatedCounts_2 < loopSpeed  ? faultAccumulator->recoveryAccumulatedCounts_2 = -1 : (faultAccumulator->recoveryAccumulatedCounts_2 -= loopSpeed ) ;
			}
		}
		/********check for recover_2 threshold end ********/

		/*if no recover signal found just return status as it is*/
		return overFaultStatus;
	}
	return overFaultStatus;
}

uint8_t analyseUnderFault(uint8_t underFaultStatus, int32_t signalValue, Struct_Fault_Parameters faultParameter,\
												Struct_Fault_Accumulators *faultAccumulator, int32_t loopSpeed)
{
	if(underFaultStatus == 0)
	{
		if(signalValue <= faultParameter.faultThreshold)
		{

			(faultAccumulator->faultAccumulatedCounts == -1) ? (faultAccumulator->faultAccumulatedCounts = 0 ) : (faultAccumulator->faultAccumulatedCounts += loopSpeed);

			if(faultAccumulator->faultAccumulatedCounts >= faultParameter.faultTriggerDelay)
			{
				faultAccumulator->faultAccumulatedCounts		= -1;
				faultAccumulator->recoveryAccumulatedCounts_1 	= -1;
				faultAccumulator->recoveryAccumulatedCounts_2 	= -1;

				return 1;		/*under fault triggered*/
			}

			else if(faultAccumulator->faultAccumulatedCounts < faultParameter.faultTriggerDelay)
			{
				return 0;
			}
		}

		else if(signalValue > faultParameter.faultThreshold)
		{
			/*check if already accumulator is incremented or not*/
			if(faultAccumulator->faultAccumulatedCounts > -1)
			{
				faultAccumulator->faultAccumulatedCounts < loopSpeed  ? faultAccumulator->faultAccumulatedCounts = -1 : (faultAccumulator->faultAccumulatedCounts -= loopSpeed ) ;
			}
			return 0;
		}
	}

	else if(underFaultStatus == 1)
	{
		/********check for recover_1 threshold start********/
		if( signalValue >= faultParameter.recoveryThreshold_1 )
		{
			(faultAccumulator->recoveryAccumulatedCounts_1 == -1) ? (faultAccumulator->recoveryAccumulatedCounts_1 = 0 ) : (faultAccumulator->recoveryAccumulatedCounts_1 += loopSpeed);

			if(faultAccumulator->recoveryAccumulatedCounts_1 >= faultParameter.recoveryDelay_1)
			{
				faultAccumulator->faultAccumulatedCounts		= -1;
				faultAccumulator->recoveryAccumulatedCounts_1	= -1;
				faultAccumulator->recoveryAccumulatedCounts_2 	= -1;

				return 0;		/*CUV fault recovered*/
			}
		}
		else if( signalValue < faultParameter.recoveryThreshold_1 )
		{
			/*check if already accumulator_1 is incremented or not*/
			if(faultAccumulator->recoveryAccumulatedCounts_1 > -1)
			{
				faultAccumulator->recoveryAccumulatedCounts_1 < loopSpeed  ? faultAccumulator->recoveryAccumulatedCounts_1 = -1 : (faultAccumulator->recoveryAccumulatedCounts_1 -= loopSpeed ) ;
			}
		}
		/********check for recover_1 threshold end ********/

		/********check for recover_2 threshold start********/
		if( signalValue >= faultParameter.recoveryThreshold_2 )
		{
			(faultAccumulator->recoveryAccumulatedCounts_2 == -1) ? (faultAccumulator->recoveryAccumulatedCounts_2 = 0 ) : (faultAccumulator->recoveryAccumulatedCounts_2 += loopSpeed);

			if(faultAccumulator->recoveryAccumulatedCounts_2 >= faultParameter.recoveryDelay_2)
			{
				faultAccumulator->faultAccumulatedCounts		= -1;
				faultAccumulator->recoveryAccumulatedCounts_1	= -1;
				faultAccumulator->recoveryAccumulatedCounts_2 	= -1;

				return 0;			/*CUV fault recovered*/
			}
		}
		else if( signalValue < faultParameter.recoveryThreshold_2 )
		{
			/*check if already accumulator_2 is incremented or not*/
			if(faultAccumulator->recoveryAccumulatedCounts_2 > -1)
			{
				faultAccumulator->recoveryAccumulatedCounts_2 < loopSpeed  ? faultAccumulator->recoveryAccumulatedCounts_2 = -1 : (faultAccumulator->recoveryAccumulatedCounts_2 -= loopSpeed ) ;
			}
		}
		/********check for recover_2 threshold end ********/

		/*if no recover signal found just return status as it is*/
		return underFaultStatus;
	}
	return underFaultStatus;
}

#if 0
uint8_t underFaultLatch(uint8_t newFaultOccurred, uint8_t underFaultLatchFlag, int32_t signalValue,\
												Struct_Fault_Latch_Parameters latchParameters, \
												Struct_Fault_Latch_Accumulators * latchStatus, int32_t loopSpeed)
{

	if(underFaultLatchFlag == 1)
	{
		/*check under fault latch recovery_1 */
		if(signalValue >= latchParameters.recoveryThreshold_1)
		{

			(latchStatus->recoveryAccumulator_1 == -1) ? (latchStatus->recoveryAccumulator_1 = 0 ) : (latchStatus->recoveryAccumulator_1 += loopSpeed);

			/*check under fault recovery accumulator reaches its maximum value or not*/
			if(latchStatus->recoveryAccumulator_1 >= latchParameters.recoveryTime_1)
			{
				underFaultLatchFlag = 0;		/*clear under fault latch*/

				latchStatus->recoveryAccumulator_1 = -1;
				latchStatus->recoveryAccumulator_2 = -1;

				return underFaultLatchFlag;
			}
		}
		else if(signalValue < latchParameters.recoveryThreshold_1)
		{
			/*decrease only if accumulator increased previously*/
			if(latchStatus->recoveryAccumulator_1 > -1)
			{
				latchStatus->recoveryAccumulator_1 < loopSpeed  ? latchStatus->recoveryAccumulator_1 = -1 : (latchStatus->recoveryAccumulator_1 -= loopSpeed ) ;
			}
		}

		/*check under fault latch recovery_2 */
		if(signalValue >= latchParameters.recoveryThreshold_2)
		{

			(latchStatus->recoveryAccumulator_2 == -1) ? (latchStatus->recoveryAccumulator_2 = 0 ) : (latchStatus->recoveryAccumulator_2 += loopSpeed);

			/*check under fault recovery accumulator reaches its maximum value or not*/
			if(latchStatus->recoveryAccumulator_2 >= latchParameters.recoveryTime_2)
			{
				underFaultLatchFlag = 0;		/*clear under fault latch*/

				latchStatus->recoveryAccumulator_1 = -1;
				latchStatus->recoveryAccumulator_2 = -1;

				return underFaultLatchFlag;
			}
		}
		else if(signalValue < latchParameters.recoveryThreshold_2)
		{
			/*decrease only if accumulator increased previously*/
			if(latchStatus->recoveryAccumulator_2 > -1)
			{
				latchStatus->recoveryAccumulator_2 < loopSpeed  ? latchStatus->recoveryAccumulator_2 = -1 : (latchStatus->recoveryAccumulator_2 -= loopSpeed );
			}
		}
	}

	else if(underFaultLatchFlag == 0)
	{
		/*if new fault arises*/
		if(newFaultOccurred == 1)
		{
			latchStatus->faultLatchCounter ++;
			/*check if new counter value can cause latch trigger*/
			if(latchStatus->faultLatchCounter >= latchParameters.faultCounterLatchLimit)
			{

				underFaultLatchFlag = 1;			/*under fault latch triggered*/

				latchStatus->faultLatchCounter = 0;

				latchStatus->faultCounterDecrementTimeAccumulator = -1;

				return underFaultLatchFlag;
			}

			(latchStatus->faultCounterDecrementTimeAccumulator == -1) ? (latchStatus->faultCounterDecrementTimeAccumulator = 0 ) : (latchStatus->faultCounterDecrementTimeAccumulator += loopSpeed);

			/*check if the counter decrement time accumulator reached its maximum value, then initialize it to zero*/
			if(latchStatus->faultCounterDecrementTimeAccumulator >= latchParameters.faultCounterDecrementTime)
			{
				/*decrease latch counter, after decrement_counter_accumulator reaches its maximum value */
				if(latchStatus->faultLatchCounter > 0)
				{
					latchStatus->faultLatchCounter --;
				}

				(latchStatus->faultLatchCounter == 0) ? (latchStatus->faultCounterDecrementTimeAccumulator = -1):(latchStatus->faultCounterDecrementTimeAccumulator = 0);

			}
		}

		else if(newFaultOccurred == 0)
		{
			/*if the under fault latch counter is already incremented then continue increment  decrement_time_accumulator*/
			if(latchStatus->faultLatchCounter > 0)
			{
				latchStatus->faultCounterDecrementTimeAccumulator += loopSpeed;
			}

			else if(latchStatus->faultLatchCounter == 0)
			{
				return underFaultLatchFlag;
			}

			/*check if the counter decrement time accumulator reached its maximum value, then initialize it to zero*/
			if(latchStatus->faultCounterDecrementTimeAccumulator >= latchParameters.faultCounterDecrementTime)
			{
				if(latchStatus->faultLatchCounter > 0)
				{
					latchStatus->faultLatchCounter --;
				}

				(latchStatus->faultLatchCounter == 0) ? (latchStatus->faultCounterDecrementTimeAccumulator = -1):(latchStatus->faultCounterDecrementTimeAccumulator = 0);
			}
		}
	}
	return underFaultLatchFlag;
}

uint8_t overFaultLatch(uint8_t newFaultOccurred, uint8_t overFaultLatchFlag, int32_t signalValue,\
												Struct_Fault_Latch_Parameters latchParameters, \
												Struct_Fault_Latch_Accumulators * latchStatus, int32_t loopSpeed)
{
	if(overFaultLatchFlag == 1)
	{
		/*check over fault latch recovery_1 */
		if(signalValue <= latchParameters.recoveryThreshold_1)
		{
			(latchStatus->recoveryAccumulator_1 == -1) ? (latchStatus->recoveryAccumulator_1 = 0 ) : (latchStatus->recoveryAccumulator_1 += loopSpeed);

			/*check over fault recovery accumulator reaches its maximum value or not*/
			if(latchStatus->recoveryAccumulator_1 >= latchParameters.recoveryTime_1)
			{
				overFaultLatchFlag = 0;		/*clear over fault latch*/

				latchStatus->recoveryAccumulator_1 = -1;
				latchStatus->recoveryAccumulator_2 = -1;

				return overFaultLatchFlag;
			}
		}
		else if(signalValue > latchParameters.recoveryThreshold_1)
		{
			/*decrease only if accumulator increased previously*/
			if(latchStatus->recoveryAccumulator_1 > -1)
			{
				latchStatus->recoveryAccumulator_1 < loopSpeed  ? latchStatus->recoveryAccumulator_1 = -1 : (latchStatus->recoveryAccumulator_1 -= loopSpeed );
			}
		}

		/*check over fault latch recovery_2 */
		if(signalValue <= latchParameters.recoveryThreshold_2)
		{

			(latchStatus->recoveryAccumulator_2 == -1) ? (latchStatus->recoveryAccumulator_2 = 0 ) : (latchStatus->recoveryAccumulator_2 += loopSpeed);

			/*check under fault recovery accumulator reaches its maximum value or not*/
			if(latchStatus->recoveryAccumulator_2 >= latchParameters.recoveryTime_2)
			{
				overFaultLatchFlag = 0;		/*clear over fault latch*/

				latchStatus->recoveryAccumulator_1 = -1;
				latchStatus->recoveryAccumulator_2 = -1;

				return overFaultLatchFlag;
			}
		}
		else if(signalValue > latchParameters.recoveryThreshold_2)
		{
			/*decrease only if accumulator increased previously*/
			if(latchStatus->recoveryAccumulator_2 > -1)
			{
				latchStatus->recoveryAccumulator_2 < loopSpeed  ? latchStatus->recoveryAccumulator_2 = -1 : (latchStatus->recoveryAccumulator_2 -= loopSpeed );
			}
		}
	}

	else if(overFaultLatchFlag == 0)
	{
		/*if new fault arises*/
		if(newFaultOccurred == 1)
		{

			latchStatus->faultLatchCounter ++;
			/*check if new counter value can cause latch trigger*/
			if(latchStatus->faultLatchCounter >= latchParameters.faultCounterLatchLimit)
			{
				overFaultLatchFlag = 1;		/*trigger over fault latch*/

				latchStatus->faultLatchCounter = 0;

				latchStatus->faultCounterDecrementTimeAccumulator = -1;

				return overFaultLatchFlag;
			}

			(latchStatus->faultCounterDecrementTimeAccumulator == -1) ? (latchStatus->faultCounterDecrementTimeAccumulator = 0 ) : (latchStatus->faultCounterDecrementTimeAccumulator += loopSpeed);

			/*check if the counter decrement time accumulator reached its maximum value, then initialize it to zero*/
			if(latchStatus->faultCounterDecrementTimeAccumulator >= latchParameters.faultCounterDecrementTime)
			{
				if(latchStatus->faultLatchCounter > 0)
				{
					latchStatus->faultLatchCounter --;
				}
				(latchStatus->faultLatchCounter == 0) ? (latchStatus->faultCounterDecrementTimeAccumulator = -1):(latchStatus->faultCounterDecrementTimeAccumulator = 0);
			}
		}

		else if(newFaultOccurred == 0)
		{
			/*if the over fault latch counter is already incremented then continue increment  decrement_time_accumulator*/
			if(latchStatus->faultLatchCounter > 0)
			{
				latchStatus->faultCounterDecrementTimeAccumulator += loopSpeed;
			}
			/*if counter value is zero then no need to do any task, just return from here*/
			else if(latchStatus->faultLatchCounter == 0)
			{
				return overFaultLatchFlag;
			}

			/*check if the counter decrement time accumulator reached its maximum value, then initialize it to zero*/
			if(latchStatus->faultCounterDecrementTimeAccumulator >= latchParameters.faultCounterDecrementTime)
			{
				if(latchStatus->faultLatchCounter > 0)
				{
					latchStatus->faultLatchCounter --;
				}

				(latchStatus->faultLatchCounter == 0) ? (latchStatus->faultCounterDecrementTimeAccumulator = -1):(latchStatus->faultCounterDecrementTimeAccumulator = 0);
			}
		}
	}
	return overFaultLatchFlag;
}

#endif

