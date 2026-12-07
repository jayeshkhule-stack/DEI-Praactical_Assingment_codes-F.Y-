// Aim: Display a pattern on MAX7219 8x8 LED dot matrix.
// DIN=11, CLK=13, CS=10. Library: LedControl.
#include <LedControl.h>
LedControl lc = LedControl(11,13,10,1);
byte heart[8] = {0x00,0x66,0xFF,0xFF,0xFF,0x7E,0x3C,0x18};
void setup(){
  lc.shutdown(0,false);
  lc.setIntensity(0,8);
  lc.clearDisplay(0);
}
void loop(){
  for(int i=0;i<8;i++) lc.setRow(0,i,heart[i]);
  delay(1000);
  lc.clearDisplay(0);
  delay(500);
}
