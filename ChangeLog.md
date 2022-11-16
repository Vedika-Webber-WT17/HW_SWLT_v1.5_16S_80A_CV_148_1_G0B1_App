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
3. During charging SOC is stoped after 98 percentage.
4. UART Config update issue is resolved by adding error clear ISR. 
