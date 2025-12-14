* 4-bit Counter
.TITLE 4-bit Counter - Sequential Logic

* Clock signal
V1 CLK GND PULSE(0 1)
V2 RST GND PULSE(0 1)

* 4-bit ripple counter using D flip-flops
* Q0 toggles on every clock
* Q1 toggles when Q0 is high
* Q2 toggles when Q1 is high
* Q3 toggles when Q2 is high

U1 Q0_N CLK Q0 DFF
U2 Q1_N Q0 Q1 DFF
U3 Q2_N Q1 Q2 DFF
U4 Q3_N Q2 Q3 DFF

* Feedback for toggling
U5 Q0 Q0_N NOT
U6 Q1 Q1_N NOT
U7 Q2 Q2_N NOT
U8 Q3 Q3_N NOT

.END
