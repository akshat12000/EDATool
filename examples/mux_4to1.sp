* 4-to-1 Multiplexer
.TITLE 4-to-1 MUX - Combinational Logic

* Input signals
V1 D0 GND PULSE(0 1)
V2 D1 GND PULSE(0 1)
V3 D2 GND PULSE(0 1)
V4 D3 GND PULSE(0 1)
V5 S0 GND PULSE(0 1)
V6 S1 GND PULSE(0 1)

* MUX Logic using two levels
* First level: two 2-to-1 muxes
U1 S0 S0_N NOT
U2 S1 S1_N NOT

* Mux 0: selects between D0 and D1
U3 D0 S0_N T0 AND
U4 D1 S0 T1 AND
U5 T0 T1 M0 OR

* Mux 1: selects between D2 and D3
U6 D2 S0_N T2 AND
U7 D3 S0 T3 AND
U8 T2 T3 M1 OR

* Final mux: selects between M0 and M1
U9 M0 S1_N T4 AND
U10 M1 S1 T5 AND
U11 T4 T5 OUT OR

.END
