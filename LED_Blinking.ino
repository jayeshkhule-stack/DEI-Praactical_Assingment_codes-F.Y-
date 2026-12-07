// Aim: Blink an LED connected to pin 13 with a 1 second delay.
const int ledPin = 13;
void setup() { pinMode(ledPin, OUTPUT); }
void loop() {
  digitalWrite(ledPin, HIGH); delay(1000); // LED ON
  digitalWrite(ledPin, LOW);  delay(1000); // LED OFF
}
