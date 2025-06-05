# Initial commit (**1.6.8.S**)

SW version **1.6.10.S** change list
------------------------------------
1. Balancing min cell voltage update bug fixed.
2. Charge under current threshold windows are modified.
3. Alert based fault duration is modified to _7 seconds_.
4. Modification in filter cell voltage compensation. Hardcore value 15 is removed and variable is assigned.
5. In serial monitor transfer, bug in @BMS_NUMBER is modified.


SW version **2.8.14.S** change list
------------------------------------
1. CAN frame is modified (Thermal run away status, BMS software and client version are added, uSD card status).
2. UART frame is modified (Thermal run away status, BMS software and client version are added, uSD card status).
3. During charging SOC is stopped after 98 percentage.
4. UART Config update issue is resolved by adding error clear ISR. 

SW version **2.9.14.5.S** change list
-------------------------------------
1. CUV charge allow is removed and charger allow is implemented based on charger connection status.
2. EEPROM space allocation is modified.
3. Charge current limit, OCC_1 threshold, OCC_1 trigger delay, CAN based charger set voltage are added in EEPROM section.


SW version **2.11.20.5.S** change list
-------------------------------------
1. Charger termination trigger delay is added.
2. Thermal Runaway condition is implemented based on 2 level i.e. dT/dt and higher temp cut-off.
3. At 60 degree cell temperature MOSFET is turned OFF and audio-visual alarm is implemented.
4. Timer 2 interrupt priority is increased to "1".
5. Buzzer frequency is modified during runtime based on the fault type.
6. Regeneration current is modified and independent of charge related fault.
7. User command process format is modified.
8. CAN matrix is modified.
9. Ignition key bug is fixed.

SW version **3.0.0.6.S** change list
-------------------------------------
1. dT/dt feature is removed.
2. EEPROM cycle count update changed from 10 cycle to 5 cycle.
3. MOSFET temperature fault threshold is modified from 85 to 90 degree.
4. Internal temperature fault threshold is modified from 75 to 85 degree.
5. Configuration storage format is modified in EEPROM section.
6. BMS unique ID & current calibration can be modified from CAN.
7. UART frame & CAn frame is improvised.
8. uSD card timer1 & timer2 data type is modified from uint8_t to uint16_t.
9. Buzzer beeping frequency is modified.
10. Cell voltage & balancing status is printed sequentially i.e. for 14S BMS, C15 & C16 will be 0V & 0V.

HW:31, SW:3.2.0.6.S, CV:0.4.32.0.0
----------------------------------
1. variable PUV threshold is changed from "HPUV + (300 * numberOfCells)" to "HPUV + (500 * numberOfCells)".
2. UTF fault threshold is set to -10 degree and recovery threshold is set to -8 degree.
3. CAN based charger default current is set to 20 Amp. 
4. Thermal runaway maxTemp is changed from 70 degree to 80 degree.
5. Thermal runaway dT is changed from 15 degree to 20 degree.
6. Temperature based shutdown threshold is set at 90 degree.
7. OCC L2 trigger delay is set to 419 mSec.
8. Buzzer control from HEART_BEAT_LED is removed.
9. CC gain transmission in CAN config frame is changed from big-endian to little-endian.
10. SOH drop percentage is changed from 50% to 30%.
11. uSD card storage format is modified with v3.0 and MR is stored separately from CV version.
12. In internal temperature sensor gain is set to 1.014.
13. Temperature lookup table bug is fixed.
14. Firmware minor version is added in UART frame.

HW:31, SW:3.3.0.6.S, CV:0.4.33.0.0
----------------------------------
1. COV recovery delay is changed from 420 seconds to 90 seconds.
2. OCC L1 trigger threshold is changed to 60 Amp.
3. Regeneration current stop accumulator reinitialize to -1 if any discharge current flows was removed by mistake, it is added now.

HW:31, SW:3.4.0.6.S, CV:0.4.34.0.0
----------------------------------
1. Configuration is changed from LFP to NMC.
2. BLE restart time is changed to 3 hours.
3. Both MOSFET OFF logic bug is resolved (some times due to change in current polarity, this was unable to turn OFF both MOSFET, as body diode was triggered).

HW:31, SW:4.0.0.6.S, CV:0.4.35.0.0
----------------------------------

HW:35, SW:5.0.0.6.S, CV:0.4.36.0.0
----------------------------------
1. SD Card feature is enabled.
2. ADC reference voltage value is changed from 2481 mV to 2500 mV.
3. ADC data reading timeout is implemented while waiting for the read complete interrupt.

HW:35, SW:5.0.1.6.S, CV:0.4.36.0.1
----------------------------------
1. 12V/5V supply is mapped to buzzer beeping pattern.
2. Pin based shutdown feature is disabled.

HW:35, SW:5.0.1.6.S, CV:0.4.36.0.2
----------------------------------

HW:35, SW:5.1.0.6.S, CV:0.4.36.0.3
----------------------------------
1. Temperature sensor TL413 pin based calibration is changed from gain based to offset based.
2. STM32 software gain is replaced with BQ software gain.
3. Extra 2 degree offset from STM32 temperature is removed.
4. External ADC reference voltage is changed from 2500 mV to 2485 mV.
5. pack pin & LD pin gain is calibrated.

HW:35, SW:5.2.0.6.S, CV:0.4.36.0.4
----------------------------------
1. CAN auto retransmit logic is disabled.
2. FATFS max sector size is changed from 4098 to 512.
3. SD card timer speeds are reduced to provide time for communication if SD card is not working properly.
4. HWD is changed from 15 to 40 seconds.
5. PDSG trigger threshold is changed from 500 mSec to 100 mSec.

HW:35, SW:5.3.0.6.S, CV:0.4.36.0.5
----------------------------------
1. Firmware is changed from EEPROM to SD card.
2. OCD L2 filter max threshold in user config for contactor is changed from 350 Amp to 700 Amp.
3. User command configuration timeout indication is transmitted in CAN.
4. CAN matrix is updated to 0.1.4.2.
5. During idle state i.e. no current is flowing, BMS shows 0 Amp current.
6. Cell balancing status indication bug is fixed.
7. Ah data calculation of BQ during idle condition is discarded (to prevent long time idle state Ah shift).

HW:35, SW:5.5.0.6.S, CV:0.4.36.0.6
----------------------------------
1. PUV DOD control trigger delta per cell is changed from 500 mV to 650 mV.
2. Failure temperature sensor absolute min value is changed from -15 degree to -22 degree.
3. Load detect delay is changed to fix the SCDL recovery duration bug.
4. User config update through CAN frame failure response bug is fixed.
5. For charger wire impedance POV + 1V & PUV - 0.5 V is sent in Webber charger CAN protocol.
6. Cell balancing number of cells configuration based bug is fixed.
7. Temperature sensor warning initialization bug is fixed.
8. Second max temperature sensor calculation initialization bug is fixed.
9. Old UART config update is removed.
10. Pack voltage garbage data during idle is set to 0.
11. SPI speed is changed from 1.5 Mbps to 375 Kbps.
12. During BLE restart, UART is not reinitialized to avoid UART ISR disable.
13. During ADC calibration, if it not calibrated, BMS got stuck, the logic is change to restart logic.
14. Cell 1 corruption logic bug is fixed.
15. Pack voltage & charge detect is added in BLE frame.
16. Average cell temperature calculation during all cell temperature failure bug is fixed.
17. Second max temperature sensor calculation bug is fixed.
