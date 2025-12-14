* 2-to-4 Decoder
.TITLE 2-to-4 Decoder - Combinational Logic

* Input signals
V1 A GND PULSE(0 1)
V2 B GND PULSE(0 1)

* Decoder Logic
* Y0 = NOT(A) AND NOT(B)
* Y1 = NOT(A) AND B
* Y2 = A AND NOT(B)
* Y3 = A AND B

U1 A A_N NOT
U2 B B_N NOT

U3 A_N B_N Y0 AND
U4 A_N B Y1 AND
U5 A B_N Y2 AND
U6 A B Y3 AND

.END
