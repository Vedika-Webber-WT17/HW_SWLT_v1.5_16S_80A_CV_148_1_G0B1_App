#ifndef FAULT_AND_RECOVERY_H_
#define FAULT_AND_RECOVERY_H_

#include <stdint.h>

/*structure for initial configuration for over fault and its recovery condition*/
typedef struct
{
	int32_t faultThreshold;						/*This will decide threshold signal for over fault condition*/
	int32_t faultTriggerDelay;					/*This is the maximum  time to lead for over fault condition*/

	int32_t recoveryThreshold_1;
	int32_t recoveryDelay_1;

	int32_t recoveryThreshold_2;
	int32_t recoveryDelay_2;
} Struct_Fault_Parameters;


/*structure will contain present over fault accumulated value*/
typedef struct
{
	/*if this accumulated time will equal to @faultTriggerDelay, over fault trigger*/
	int32_t faultAccumulatedCounts;

	int32_t recoveryAccumulatedCounts_1;
	int32_t recoveryAccumulatedCounts_2;

} Struct_Fault_Accumulators;

/*FUNCTION**********************************************************************
 *
 * Function Name : analyseOverFault
 * Description   : This function is used to detect over fault trigger
 * @param overFaultStatus 	  : this flag indicate fault already triggered or not
 * @param signalValue		  : analog signal value is used for fault trigger
 * @param FaultParameter	  : structure holds configuration parameters
 * @param faultAccumulator	  : structure holds current updated status, which will use to check fault trigger condition
 * @param  loopSpeed		  : it holds the time taken to call the function in each cycle
 *END**************************************************************************/
uint8_t analyseOverFault(uint8_t overFaultStatus, int32_t signalValue, Struct_Fault_Parameters faultParameter,\
												Struct_Fault_Accumulators *faultAccumulator, int32_t loopSpeed);

/*FUNCTION**********************************************************************
 *
 * Function Name : analyseUnderFault
 * Description   : This function is used to detect under fault trigger
 * @param underFaultStatus 	  : this flag indicate fault already triggered or not
 * @param signalValue		  : analog signal value is used for fault trigger
 * @param FaultParameter	  : structure holds configuration parameters
 * @param faultAccumulator	  : structure holds current updated status, which will use to check fault trigger condition
 * @param  loopSpeed		  : it holds the time taken to call the function in each cycle
 *END**************************************************************************/
uint8_t analyseUnderFault(uint8_t underFaultStatus, int32_t signalValue, Struct_Fault_Parameters faultParameter,\
												Struct_Fault_Accumulators *faultAccumulator, int32_t loopSpeed);

#if 0
/********************** over/under latch detection Related headers *****************/
/*structure will contain fault Latch configuration parameters*/
typedef struct
{

	int32_t faultCounterLatchLimit;		/*maximum limit of latch counter value, after this limit latch will trigger fault */

	int32_t faultCounterDecrementTime;		/*time period in which if fault will not arise then counter will decrease*/

	int32_t recoveryTime_1;
	int32_t recoveryThreshold_1;

	int32_t recoveryTime_2;
	int32_t recoveryThreshold_2;

} Struct_Fault_Latch_Parameters;

/*fault latch status structure,which will hold run time status value when driver will start trigger*/
typedef struct
{
	/*counter updated value */
	int32_t faultLatchCounter;


	int32_t faultCounterDecrementTimeAccumulator;	/*it will hold last continuous time period in which fault is not triggered*/

	int32_t recoveryAccumulator_1;
	int32_t recoveryAccumulator_2;

} Struct_Fault_Latch_Accumulators;

/*FUNCTION**********************************************************************
 *
 * Function Name : underFaultLatch
 * Description   : This function is used to detect under fault latch trigger
 * @param newFaultOccurred	  : it hold new fault triggered or not
 * @param underFaultLatchFlag : this flag indicate latch already triggered or not
 * @param signalValue		  : analog signal value is used for latch recover
 * @param latchParameters	  : structure holds configuration parameters
 * @param latchStatus		  : structure holds current updated status, which will use to check latch trigger condition
 * @param  loopSpeed		  : it holds the time taken to call the function in each cycle
 *END**************************************************************************/
uint8_t underFaultLatch(uint8_t newFaultOccurred, uint8_t underFaultLatchFlag, int32_t signalValue,\
												Struct_Fault_Latch_Parameters latchParameters, \
												Struct_Fault_Latch_Accumulators * latchStatus, int32_t loopSpeed);

/*FUNCTION**********************************************************************
 *
 * Function Name : overFaultLatch
 * Description   : This function is used to detect over fault latch trigger
 * @param newFaultOccurred	  : it hold new fault triggered or not
 * @param underFaultLatchFlag : this flag indicate latch already triggered or not
 * @param signalValue		  : analog signal value is used for latch recover
 * @param latchParameters	  : structure holds configuration parameters
 * @param latchStatus		  : structure holds current updated status, which will use to check latch trigger condition
 * @param  loopSpeed		  : it holds the time taken to call the function in each cycle
 *END**************************************************************************/
uint8_t overFaultLatch(uint8_t newFaultOccurred, uint8_t overFaultLatchFlag, int32_t signalValue,\
												Struct_Fault_Latch_Parameters latchParameters, \
												Struct_Fault_Latch_Accumulators * latchStatus, int32_t loopSpeed);
#endif

#endif /* FAULT_AND_RECOVERY_H_ */
