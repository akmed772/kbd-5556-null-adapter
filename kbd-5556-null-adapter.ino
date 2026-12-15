/*
 * Convert PS/2 keyboard to IBM PC/XT keyboard.
 * 
 * Copyright (c) 2018 Andreas Signer <asigner@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 * 
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 * 
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#define DEBUG
#define P_PC_CLK  4
#define P_PC_DATA 5
#define LED 13

void waitPin(int pin, int val) {
  while(digitalRead(pin) != val);
}

void setup() {

#ifdef DEBUG
  Serial.begin(115200);
#endif  

  pinMode(P_PC_CLK, INPUT_PULLUP);  
  pinMode(P_PC_DATA, OUTPUT);
  digitalWrite(P_PC_DATA, 0);

  // Blink a little to let people know that we entered setup()
  pinMode(LED, OUTPUT);
  for (int i = 0; i < 3; i++) {
    delay(100);
    digitalWrite(LED, HIGH);
    delay(100);
    digitalWrite(LED, LOW);    
  }
}

#define SKEW 0.8
#define PC_SEND_BIT(b, nextB, dataDelay, clockLow) \
  digitalWrite(P_PC_DATA, (b)); \
  digitalWrite(P_PC_CLK,  0); \
  delayMicroseconds((dataDelay*SKEW)); \
  digitalWrite(P_PC_DATA, (nextB)); \
  delayMicroseconds(((clockLow-dataDelay)*SKEW)); \
  digitalWrite(P_PC_CLK, 1); \
  delayMicroseconds(70*SKEW);

void pcSend(uint8_t b) {

  // This tries to emulate the original IBM 5150 behavior
  // as closely as possible, including the 2 start bits.
  // The timings are taken from a 5160 keyboard, but it
  // because the other instructions also take some time,
  // PC_SEND_BIT will skew the timings a little.
  
  #ifdef DEBUG
  Serial.print("--> 5150: 0x"); Serial.println(b, HEX);
  #endif      

  uint8_t b0 = (b >> 0) & 1;
  uint8_t b1 = (b >> 1) & 1;
  uint8_t b2 = (b >> 2) & 1;
  uint8_t b3 = (b >> 3) & 1;
  uint8_t b4 = (b >> 4) & 1;
  uint8_t b5 = (b >> 5) & 1;
  uint8_t b6 = (b >> 6) & 1;
  uint8_t b7 = (b >> 7) & 1;
  
  PC_SEND_BIT(0,  1,  5, 120);
  PC_SEND_BIT(1,  b0, 25, 30);
  PC_SEND_BIT(b0, b1, 25, 30);
  PC_SEND_BIT(b1, b2, 25, 30);
  PC_SEND_BIT(b2, b3, 25, 30);
  PC_SEND_BIT(b3, b4, 25, 30);
  PC_SEND_BIT(b4, b5, 25, 30);
  PC_SEND_BIT(b5, b6, 25, 30);
  PC_SEND_BIT(b6, b7, 25, 30);
  PC_SEND_BIT(b7, 0,  25, 30);  
}

void checkHostReset() {
 // pinMode(P_PC_CLK, INPUT_PULLUP);
  uint8_t clk = digitalRead(P_PC_CLK);
  if (clk == 0) {
    delay(10);
    clk = digitalRead(P_PC_CLK);
    if (clk == 0) {//Is CLK low held >10ms?
      //Received keyboard soft reset
      digitalWrite(LED, HIGH);
      
      //Pull CLK low and release DATA
      pinMode(P_PC_CLK,  OUTPUT); 
      pinMode(P_PC_DATA, INPUT_PULLUP);
      digitalWrite(P_PC_CLK, 0);

      //read DATA input
      for (int i=0;i<9;i++) {
        delayMicroseconds(50);
        digitalWrite(P_PC_CLK, 1);
        delayMicroseconds(50);
        digitalWrite(P_PC_CLK, 0);
      }
      pinMode(P_PC_CLK, INPUT_PULLUP);
      delayMicroseconds(50);
      pinMode(P_PC_DATA, OUTPUT);
      digitalWrite(P_PC_DATA, 0);

      //Reply own keyboard ID
      delay(300);//300ms wait for keyboard BAT
      
      pinMode(P_PC_CLK, OUTPUT);  
      pcSend(0xA5);//Send keyboard ID A5-00-10
      pcSend(0x00);
      pcSend(0x10);
      pinMode(P_PC_CLK, INPUT_PULLUP);
      digitalWrite(P_PC_DATA, 0);
      digitalWrite(LED, LOW);
    }
  }
}

void loop() { 
  delay(1);
  checkHostReset();
}
