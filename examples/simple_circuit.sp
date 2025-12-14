* Simple Circuit Example
* Resistor voltage divider

.SUBCKT voltage_divider VIN VOUT GND
R1 VIN VOUT 10k
R2 VOUT GND 10k
.ENDS

.TITLE Simple Voltage Divider Test