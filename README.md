Null keyboard adapter for IBM 5550
=================

I obtained an IBM 5550 without a keyboard nor monitor. If it passes the keyboard identification, I can control the machine with a serial cable. So, I made it.

The code is derived from ps2-to-xt-adapter by asig. Use the Arduino IDE to build the code and upload it to an Arduino Uno. 

Pinout of IBM 5550 keyboard connector
------------------------
Like the IBM PC-XT keyboard, a 5-pin DIN plug is used for that. The only difference between them is that 5550's have a speaker line to play the beep.

1. Clock
2. Data
3. Speaker
4. Ground
5. +5V
