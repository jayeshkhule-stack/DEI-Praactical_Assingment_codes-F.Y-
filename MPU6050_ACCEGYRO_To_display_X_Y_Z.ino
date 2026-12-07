// Aim: Read accelerometer X, Y, Z values from MPU6050 (I2C).
// Library needed: Adafruit MPU6050 + Adafruit Unified Sensor.
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
Adafruit_MPU6050 mpu;
void setup(){
  Serial.begin(9600);
  if(!mpu.begin()){ Serial.println("MPU6050 not found"); while(1); }
}
void loop(){
  sensors_event_t a,g,temp;
  mpu.getEvent(&a,&g,&temp);
  Serial.print("X: "); Serial.print(a.acceleration.x);
  Serial.print("  Y: "); Serial.print(a.acceleration.y);
  Serial.print("  Z: "); Serial.println(a.acceleration.z);
  delay(500);
}
