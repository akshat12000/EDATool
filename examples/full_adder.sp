* Full Adder Circuit
.TITLE Full Adder - 3 Input

* Inputs
V1 A GND PULSE(0 1)
V2 B GND PULSE(0 1)
V3 CIN GND PULSE(0 1)

* First half adder
U1 A B S1 XOR
U2 A B C1 AND

* Second half adder  
U3 S1 CIN SUM XOR
U4 S1 CIN C2 AND

* Final carry
U5 C1 C2 COUT OR

.END
