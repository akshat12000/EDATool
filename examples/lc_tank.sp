* LC Tank (Resonator) Circuit
.TITLE LC Tank Circuit

* Signal source
V1 VIN GND AC 1V

* Series LC tank
L1 VIN NODE1 100u
C1 NODE1 NODE2 10n
R1 NODE2 GND 50

* Parallel LC tank
L2 NODE2 VOUT 50u
C2 VOUT GND 22n

.END