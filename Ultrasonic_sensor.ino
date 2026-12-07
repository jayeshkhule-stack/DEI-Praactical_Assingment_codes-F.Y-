// Aim: Measure distance using HC-SR04 ultrasonic sensor.
// Trig -> pin 9, Echo -> pin 10.
const int trigPin=9, echoPin=10;
void setup(){ pinMode(trigPin,OUTPUT); pinMode(echoPin,INPUT); Serial.begin(9600); }
void loop(){
  digitalWrite(trigPin,LOW); delayMicroseconds(2);
  digitalWrite(trigPin,HIGH); delayMicroseconds(10);
  digitalWrite(trigPin,LOW);
  long duration = pulseIn(echoPin,HIGH);
  float distance = duration * 0.034 / 2; // cm, speed of sound
  Serial.print("Distance: "); Serial.print(distance); Serial.println(" cm");
  delay(500);
}
