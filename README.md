Null keyboard adapter for IBM 5550
=================

I obtained an IBM 5550 without a keyboard nor a monitor. If it could pass the keyboard identification, I could control the machine with a serial cable. So, I made it.

The code is derived from [ps2-to-xt-adapter](https://github.com/asig/ps2-to-xt-adapter) by asig. Use the Arduino IDE to build the code and upload it to an Arduino Uno. 

Pinout of IBM 5550 keyboard connector
------------------------
Like the IBM PC-XT keyboard, a 5-pin DIN plug is used. The only difference between two is that the 5550 have a speaker line to play the beep.

1. Clock
2. Data
3. Speaker
4. Ground
5. +5V

Wire connection between 5550 and Arduino
------------------------

~~~
Wire connection:

IBM 5550    Arduino
   1 --------- 4
   2 --------- 5
   4 --------- GND ----------------
   5 --------- +5V                 |
               13  --- 1k ohm --- LED (for debug)

Female 5-pin DIN:
    ------
  /        \
 /          \
| 3o      1o |
 \ 5o    4o /
  \   2o   /  
    ------
~~~
