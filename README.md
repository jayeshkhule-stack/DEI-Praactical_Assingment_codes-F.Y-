# DEI Practical Assignment Codes (F.Y.)

**Subject:** Digital Electronics and Interfacing (DEI)

**Institution:** School of Artificial Intelligence, MIT-ADT University, Rajbaug, Loni-Kalbhor, Pune

**Class:** SOAI-1 (Division 2 - Batch II)

**Name:** Jayesh

**PRN / Enrollment No.:** _(to be filled)_

This repository contains the source code, circuit connections and expected outputs for the Arduino and ESP32 laboratory practicals.

## Index of Practicals

1. [LED Blinking using Arduino UNO](#1-led-blinking-using-arduino-uno)  
2. [LED Blinking using ESP32](#2-led-blinking-using-esp32)  
3. [Interface Switch to Control LED](#3-interface-switch-to-control-led)  
4. [RGB LED Blinking](#4-rgb-led-blinking)  
5. [Interface Potentiometer to Read Analog Value](#5-interface-potentiometer-to-read-analog-value)  
6. [TMP36 Temperature Sensor](#6-tmp36-temperature-sensor)  
7. [Interface Ultrasonic Sensor](#7-interface-ultrasonic-sensor)  
8. [MPU6050 Accel-Gyro to Display X, Y and Z](#8-mpu6050-accel-gyro-to-display-x-y-and-z)  
9. [Interface 16x2 LCD with 4-bit Data](#9-interface-16x2-lcd-with-4-bit-data)  
10. [0.96 inch OLED Display](#10-096-inch-oled-display)  
11. [MAX7219 LED Dot Matrix](#11-max7219-led-dot-matrix)  

## 1. LED Blinking using Arduino UNO

**File:** `LED_Blinking.ino`

### Objective

To interface an LED with Arduino UNO and blink it at a 1 second interval.

### Circuit Connections

LED anode (+) to pin 13 through a 220 ohm resistor; LED cathode (-) to GND.

### Code

```cpp
// Aim: Blink an LED connected to pin 13 with a 1 second delay.
const int ledPin = 13;
void setup() { pinMode(ledPin, OUTPUT); }
void loop() {
  digitalWrite(ledPin, HIGH); delay(1000); // LED ON
  digitalWrite(ledPin, LOW);  delay(1000); // LED OFF
}
```

### Output

The LED turns ON for 1 second and OFF for 1 second, repeatedly.

## 2. LED Blinking using ESP32

**File:** `LED_blinking_using_ESP32.ino`

### Objective

To blink the onboard LED of the ESP32 board.

### Circuit Connections

Onboard LED is connected internally to GPIO 2; no external wiring needed.

### Code

```cpp
// Aim: Blink the onboard LED of ESP32 (GPIO 2).
const int ledPin = 2;
void setup() { pinMode(ledPin, OUTPUT); }
void loop() {
  digitalWrite(ledPin, HIGH); delay(500);
  digitalWrite(ledPin, LOW);  delay(500);
}
```

### Output

The onboard LED blinks every 500 ms.

## 3. Interface Switch to Control LED

**File:** `Switch_to_control_LED.ino`

### Objective

To control an LED using a push button switch.

### Circuit Connections

Switch between pin 2 and GND (internal pull-up enabled); LED anode to pin 13 through 220 ohm, cathode to GND.

### Code

```cpp
// Aim: Turn LED ON/OFF using a push button switch.
// Switch -> pin 2 (INPUT_PULLUP), LED -> pin 13.
const int switchPin = 2, ledPin = 13;
void setup() { pinMode(switchPin, INPUT_PULLUP); pinMode(ledPin, OUTPUT); }
void loop() {
  // With INPUT_PULLUP, pressed switch reads LOW.
  digitalWrite(ledPin, digitalRead(switchPin) == LOW ? HIGH : LOW);
}
```

### Output

LED stays ON while the switch is pressed and turns OFF when released.

## 4. RGB LED Blinking

**File:** `RGB_LED_Blinking.ino`

### Objective

To produce different colours using an RGB LED and PWM.

### Circuit Connections

Common cathode RGB LED: R to pin 9, G to pin 10, B to pin 11, each through 220 ohm; common pin to GND.

### Code

```cpp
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
```

### Output

The LED cycles through red, green, blue and yellow, 1 second each.

## 5. Interface Potentiometer to Read Analog Value

**File:** `Potentiometer_to_read_analog_value.ino`

### Objective

To read the analog value of a potentiometer and convert it to voltage.

### Circuit Connections

Potentiometer outer pins to 5V and GND; middle (wiper) pin to A0.

### Code

```cpp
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
```

### Output

Serial Monitor shows analog value (0-1023) and voltage (0-5V) as the knob is turned.

## 6. TMP36 Temperature Sensor

**File:** `TMP_36_TEMPRATURE_sensor.ino`

### Objective

To measure room temperature using the TMP36 analog sensor.

### Circuit Connections

TMP36 VCC to 5V, GND to GND, output pin to A0.

### Code

```cpp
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
```

### Output

Serial Monitor displays temperature in degree Celsius every second.

## 7. Interface Ultrasonic Sensor

**File:** `Ultrasonic_sensor.ino`

### Objective

To measure distance using the HC-SR04 ultrasonic sensor.

### Circuit Connections

HC-SR04 VCC to 5V, GND to GND, Trig to pin 9, Echo to pin 10.

### Code

```cpp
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
```

### Output

Serial Monitor displays the distance of the object in centimetres.

## 8. MPU6050 Accel-Gyro to Display X, Y and Z

**File:** `MPU6050_ACCEGYRO_To_display_X_Y_Z.ino`

### Objective

To read accelerometer X, Y and Z values from the MPU6050 using I2C.

### Circuit Connections

MPU6050 VCC to 5V, GND to GND, SDA to A4, SCL to A5.

### Code

```cpp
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
```

### Output

Serial Monitor shows X, Y and Z acceleration values; values change when the sensor is tilted.

## 9. Interface 16x2 LCD with 4-bit Data

**File:** `16x2_LED_With_4-bit_Data.ino`

### Objective

To display text on a 16x2 LCD in 4-bit mode.

### Circuit Connections

RS to pin 12, E to pin 11, D4-D7 to pins 5, 4, 3, 2; VSS/V0/RW to GND (V0 through potentiometer for contrast), VDD to 5V.

### Code

```cpp
// Aim: Display text on 16x2 LCD in 4-bit mode.
// RS=12, E=11, D4=5, D5=4, D6=3, D7=2.
#include <LiquidCrystal.h>
LiquidCrystal lcd(12,11,5,4,3,2);
void setup(){
  lcd.begin(16,2);
  lcd.print("Hello Jayesh");
  lcd.setCursor(0,1);
  lcd.print("DEI Practical");
}
void loop(){}
```

### Output

LCD displays 'Hello Jayesh' on the first line and 'DEI Practical' on the second line.

## 10. 0.96 inch OLED Display

**File:** `0.96_INCH_OLED-Display.ino`

### Objective

To display text on a 0.96 inch SSD1306 OLED using I2C.

### Circuit Connections

OLED VCC to 5V, GND to GND, SDA to A4, SCL to A5.

### Code

```cpp
// Aim: Display text on 0.96 inch OLED (SSD1306, I2C).
// Libraries: Adafruit SSD1306 + Adafruit GFX.
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 display(128,64,&Wire,-1);
void setup(){
  display.begin(SSD1306_SWITCHCAPVCC,0x3C);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  display.println("Hello Jayesh");
  display.println("DEI Practical");
  display.display();
}
void loop(){}
```

### Output

OLED displays 'Hello Jayesh' and 'DEI Practical'.

## 11. MAX7219 LED Dot Matrix

**File:** `MAX_7219-4_pin_LED_Dot_matrix.ino`

### Objective

To display a pattern on an 8x8 LED dot matrix using the MAX7219 driver.

### Circuit Connections

MAX7219 VCC to 5V, GND to GND, DIN to pin 11, CLK to pin 13, CS to pin 10.

### Code

```cpp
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
```

### Output

A heart pattern blinks on the dot matrix every second.
