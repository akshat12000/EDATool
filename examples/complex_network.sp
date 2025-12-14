* Complex Network - Tests disconnection detection
.TITLE Complex Network

* Main network
V1 VDD GND 5V
R1 VDD NET1 1k
R2 NET1 NET2 2.2k
R3 NET2 NET3 3.3k
C1 NET3 GND 100n

* Secondary network (connected)
R4 NET2 NET4 1k
C2 NET4 GND 10n
R5 NET4 NET5 4.7k

* Isolated island (disconnected!)
R6 ISLAND1 ISLAND2 10k
C3 ISLAND2 ISLAND3 1u
R7 ISLAND3 ISLAND1 10k

* Another connection point
L1 NET5 VOUT 100u
R8 VOUT GND 1k

.END