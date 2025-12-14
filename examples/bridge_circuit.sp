* Wheatstone Bridge Circuit
.TITLE Bridge Circuit

* Voltage source
V1 VCC GND 12V

* Bridge resistors
R1 VCC BRIDGE_A 1k
R2 VCC BRIDGE_B 1k
R3 BRIDGE_A GND 1k
R4 BRIDGE_B GND 1.2k

* Output differential
R5 BRIDGE_A OUT_POS 100
R6 BRIDGE_B OUT_NEG 100

.END