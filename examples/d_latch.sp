* D Latch
.TITLE D Latch - Sequential Logic

* Input signals
V1 D GND PULSE(0 1)
V2 EN GND PULSE(0 1)

* D Latch Logic
* When EN=1: Q follows D
* When EN=0: Q holds previous value
U1 D D_N NOT
U2 D EN S NAND
U3 D_N EN R NAND
U4 S Q_N Q NAND
U5 R Q Q_N NAND

.END
