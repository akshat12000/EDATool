* Test circuit with potential issues
.TITLE Test Circuit

* Normal resistor network
R1 VDD NET1 1k
R2 NET1 GND 2k

* Floating node - only one connection
R3 NET2 FLOATING 10k

* Good connection
C1 NET1 GND 100n