// Aim: Measure temperature using TMP36 sensor on A0.
// TMP36 gives 10 mV per degree C, with 500 mV offset at 0 C.
void setup(){ Serial.begin(9600); }
void loop(){
  int value = analogRead(A0);
  float voltage = value * (5.0 / 1023.0);
  float tempC = (voltage - 0.5) * 100.0;
  Serial.print("Temperature: "); Serial.print(tempC); Serial.println(" C");
  delay(1000);
}
