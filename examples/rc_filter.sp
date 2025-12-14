* RC Low-Pass Filter Circuit
.TITLE RC Filter Example

* Input signal source
V1 VIN GND 5V

* Filter network
R1 VIN NODE1 1k
C1 NODE1 GND 100n

* Load resistor
R2 NODE1 VOUT 10k
R3 VOUT GND 1k

.END