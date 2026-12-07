// Aim: Turn LED ON/OFF using a push button switch.
// Switch -> pin 2 (INPUT_PULLUP), LED -> pin 13.
const int switchPin = 2, ledPin = 13;
void setup() { pinMode(switchPin, INPUT_PULLUP); pinMode(ledPin, OUTPUT); }
void loop() {
  // With INPUT_PULLUP, pressed switch reads LOW.
  digitalWrite(ledPin, digitalRead(switchPin) == LOW ? HIGH : LOW);
}
