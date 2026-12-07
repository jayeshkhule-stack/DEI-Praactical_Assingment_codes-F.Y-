// Aim: Read analog value from a potentiometer on A0 (0-1023)
// and convert it to voltage (0-5V).
void setup(){ Serial.begin(9600); }
void loop(){
  int value = analogRead(A0);
  float voltage = value * (5.0 / 1023.0);
  Serial.print("Analog value: "); Serial.print(value);
  Serial.print("  Voltage: "); Serial.print(voltage); Serial.println(" V");
  delay(500);
}
