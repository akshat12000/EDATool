* SR Latch (NOR-based)
.TITLE SR Latch - Sequential Logic

* Input signals
V1 S GND PULSE(0 1)
V2 R GND PULSE(0 1)

* SR Latch using cross-coupled NOR gates
* Q = NOR(R, Q_N)
* Q_N = NOR(S, Q)
U1 R Q_N Q NOR
U2 S Q Q_N NOR

.END
