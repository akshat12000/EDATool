* 2-to-1 Multiplexer
.TITLE 2-to-1 MUX - Combinational Logic

* Input signals
V1 A GND PULSE(0 1)
V2 B GND PULSE(0 1)
V3 SEL GND PULSE(0 1)

* MUX Logic: OUT = (A AND NOT(SEL)) OR (B AND SEL)
U1 SEL SEL_N NOT
U2 A SEL_N T1 AND
U3 B SEL T2 AND
U4 T1 T2 OUT OR

.END
