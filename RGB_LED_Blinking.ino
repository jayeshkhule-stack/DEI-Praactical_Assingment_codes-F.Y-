// Aim: Blink an RGB LED in red, green and blue colours.
// R -> 9, G -> 10, B -> 11 (PWM pins, common cathode).
const int r=9,g=10,b=11;
void setColour(int R,int G,int B){ analogWrite(r,R); analogWrite(g,G); analogWrite(b,B); }
void setup(){ pinMode(r,OUTPUT); pinMode(g,OUTPUT); pinMode(b,OUTPUT); }
void loop(){
  setColour(255,0,0); delay(1000);
  setColour(0,255,0); delay(1000);
  setColour(0,0,255); delay(1000);
  setColour(255,255,0); delay(1000);
}
