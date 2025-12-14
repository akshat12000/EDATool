* Half Adder Circuit
.TITLE Half Adder - Digital Logic

* Input signals
V1 A GND PULSE(0 1)
V2 B GND PULSE(0 1)

* Half Adder Logic
* Sum = A XOR B
* Carry = A AND B
U1 A B SUM XOR
U2 A B CARRY AND

.END
