# DEI Practical Assignment Codes (F.Y.)

**Subject:** Digital Electronics and Interfacing (DEI)

**Institution:** School of Artificial Intelligence, MIT-ADT University, Rajbaug, Loni-Kalbhor, Pune

**Class:** SOAI-2 (Batch-2)

**Name:** Jayesh

**Enrollment No.:** ADT26SAIB0077

This repository contains the source code, circuit connections and expected outputs for the Arduino and ESP32 laboratory practicals.

## Index of Practicals

1. [LED Blinking using Arduino UNO](#1-led-blinking-using-arduino-uno)  
2. [RGB LED Blinking](#2-rgb-led-blinking)  
3. [Interface Switch to Control LED](#3-interface-switch-to-control-led)  
4. [Interface Potentiometer to Read Analog Value](#4-interface-potentiometer-to-read-analog-value)  
5. [Interface Ultrasonic Sensor](#5-interface-ultrasonic-sensor)  
6. [Interface 16x2 LCD with 4-bit Data](#6-interface-16x2-lcd-with-4-bit-data)  
7. [TMP36 Temperature Sensor](#7-tmp36-temperature-sensor)  
8. [MAX7219 LED Dot Matrix](#8-max7219-led-dot-matrix)  
9. [0.96 inch OLED Display](#9-096-inch-oled-display)  
10. [MPU6050 Accel-Gyro to Display X, Y and Z](#10-mpu6050-accel-gyro-to-display-x-y-and-z)  
11. [LED Blinking using ESP32](#11-led-blinking-using-esp32)  

## 1. LED Blinking using Arduino UNO

**File:** `LED_Blinking.ino`

### Objective

To interface an LED with Arduino UNO and blink it at a 1 second interval.

### Circuit Connections

LED anode (+) to pin 8 through a 220 ohm resistor; LED cathode (-) to GND.

### Code

```cpp
// C++ code
void setup()
{
  pinMode(8, OUTPUT);
}

void loop()
{
  digitalWrite(8, HIGH);
  delay(1000); // Wait for 1000 millisecond(s)
  digitalWrite(8, LOW);
  delay(1000); // Wait for 1000 millisecond(s)
}
```

### Output

The LED turns ON for 1 second and OFF for 1 second, repeatedly.

## 2. RGB LED Blinking

**File:** `RGB_LED_Blinking.ino`

### Objective

To blink red, yellow and green LEDs one by one using digital pins as power and virtual ground.

### Circuit Connections

Red LED anode to pin 13, cathode to pin 10; yellow anode to pin 12, cathode to pin 9; green anode to pin 11, cathode to pin 8, each with a series resistor.

### Code

```cpp
// Positive (Anode) pins
const int redPin = 13;
const int yellowPin = 12;
const int greenPin = 11;

// Negative (Cathode) pins acting as Ground
const int redGnd = 10;
const int yellowGnd = 9;
const int greenGnd = 8;

void setup() {
  // Set all used pins as outputs
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  
  pinMode(redGnd, OUTPUT);
  pinMode(yellowGnd, OUTPUT);
  pinMode(greenGnd, OUTPUT);

  // Set the "ground" pins LOW permanently
  digitalWrite(redGnd, LOW);
  digitalWrite(yellowGnd, LOW);
  digitalWrite(greenGnd, LOW);
}

void loop() {
  // Turn Red ON
  digitalWrite(redPin, HIGH);
  delay(500);
  digitalWrite(redPin, LOW);

  // Turn Yellow ON
  digitalWrite(yellowPin, HIGH);
  delay(500);
  digitalWrite(yellowPin, LOW);

  // Turn Green ON
  digitalWrite(greenPin, HIGH);
  delay(500);
  digitalWrite(greenPin, LOW);
}
```

### Output

Red, yellow and green LEDs turn ON one after another in a repeating sequence.

## 3. Interface Switch to Control LED

**File:** `Switch_to_control_LED.ino`

### Objective

To control an LED using a push button switch.

### Circuit Connections

Switch between pin 2 and GND (internal pull-up enabled); LED anode to pin 13 through 220 ohm, cathode to GND.

### Code

```cpp
const int buttonPin = 2; 
const int ledPin = 13;   

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP); // Uses internal resistor
}

void loop() {
  int buttonState = digitalRead(buttonPin);
  
  // LOW means the button is pressed (due to pull-up)
  if (buttonState == LOW) { 
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }
}
```

### Output

LED stays ON while the switch is pressed and turns OFF when released.

## 4. Interface Potentiometer to Read Analog Value

**File:** `Potentiometer_to_read_analog_value.ino`

### Objective

To read the analog (ADC) value of a potentiometer.

### Circuit Connections

Potentiometer outer pins to 5V and GND; middle (wiper) pin to A0.

### Code

```cpp
void setup() {
  Serial.begin(9600); // Initialize serial communication
}

void loop() {
  int sensorValue = analogRead(A0); // Read the ADC value
  Serial.print("ADC Value: ");
  Serial.println(sensorValue);
  delay(500); 
}
```

### Output

Serial Monitor shows the ADC value (0-1023) as the knob is turned.

## 5. Interface Ultrasonic Sensor

**File:** `Ultrasonic_sensor.ino`

### Objective

To measure distance using an ultrasonic (PING) sensor on a single pin.

### Circuit Connections

Sensor SIG pin to pin 7, VCC to 5V, GND to GND.

### Code

```cpp
const int pingPin = 7;

void setup() {
  // initialize serial communication:
  Serial.begin(9600);
}

void loop() {
  // establish variables for duration of the ping, and the distance result
  // in inches and centimeters:
  long duration, inches, cm;

  // The PING))) is triggered by a HIGH pulse of 2 or more microseconds.
  // Give a short LOW pulse beforehand to ensure a clean HIGH pulse:
  pinMode(pingPin, OUTPUT);
  digitalWrite(pingPin, LOW);
  delayMicroseconds(2);
  digitalWrite(pingPin, HIGH);
  delayMicroseconds(5);
  digitalWrite(pingPin, LOW);

  // The same pin is used to read the signal from the PING))): a HIGH pulse
  // whose duration is the time (in microseconds) from the sending of the ping
  // to the reception of its echo off of an object.
  pinMode(pingPin, INPUT);
  duration = pulseIn(pingPin, HIGH);

  // convert the time into a distance
  inches = microsecondsToInches(duration);
  cm = microsecondsToCentimeters(duration);

  Serial.print(inches);
  Serial.print("in, ");
  Serial.print(cm);
  Serial.print("cm");
  Serial.println();

  delay(100);
}

long microsecondsToInches(long microseconds) {
  return microseconds / 74 / 2;
}

long microsecondsToCentimeters(long microseconds) {
  return microseconds / 29 / 2;
}
```

### Output

Serial Monitor displays distance in inches and centimetres.

## 6. Interface 16x2 LCD with 4-bit Data

**File:** `16x2_LED_With_4-bit_Data.ino`

### Objective

To display name and enrollment number on a 16x2 LCD in 4-bit mode.

### Circuit Connections

RS to pin 12, E to pin 11, D4-D7 to pins 5, 4, 3, 2; VDD to 5V, VSS/RW to GND, V0 through potentiometer for contrast.

### Code

```cpp
#include <LiquidCrystal.h>

LiquidCrystal lcd_1(12, 11, 5, 4, 3, 2);

void setup()
{
  lcd_1.begin(16, 2); // Set up the number of columns and rows on the LCD.

  // Print your name on the first row (row 0)
  lcd_1.print("Jayesh");

  // Set the cursor to column 0, line 1 (the second row)
  lcd_1.setCursor(0, 1);
  
  // Print your roll number
  lcd_1.print("ADT26SAIB0077"); 
}

void loop()
{
  // The loop stays empty because the text does not need to update continuously
}
```

### Output

LCD displays name on the first row and enrollment number on the second row.

## 7. TMP36 Temperature Sensor

**File:** `TMP_36_TEMPRATURE_sensor.ino`

### Objective

To measure temperature using the TMP36 sensor and turn ON an LED above 25 degree C.

### Circuit Connections

TMP36 output (middle pin) to A0, VCC to 5V, GND to GND; LED anode to pin 7 through 220 ohm, cathode to GND.

### Code

```cpp
const int tempPin = A0;  // TMP36 middle pin
const int ledPin = 7;    // LED connection

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  // Read the analog value from the sensor
  int reading = analogRead(tempPin);
  
  // Convert the reading to voltage (assuming 5V reference)
  float voltage = reading * (5.0 / 1024.0);
  
  // Convert the voltage to temperature in Celsius
  float temperatureC = (voltage - 0.5) * 100.0;
  
  Serial.print("Temperature: ");
  Serial.print(temperatureC);
  Serial.println(" C");
  
  // Turn on the LED if the temperature is above 25 degrees Celsius
  if (temperatureC > 25.0) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }
  
  delay(1000); // Wait 1 second before the next reading
}
```

### Output

Serial Monitor displays temperature in degree C; LED turns ON when temperature is above 25 C.

## 8. MAX7219 LED Dot Matrix

**File:** `MAX_7219-4_pin_LED_Dot_matrix.ino`

### Objective

To scroll text on a MAX7219 4-in-1 LED dot matrix using the MD_Parola library.

### Circuit Connections

MAX7219 VCC to 5V, GND to GND, DIN to pin 11, CLK to pin 13, CS to pin 10.

### Code

```cpp
#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 4
#define CS_PIN 10

MD_Parola myDisplay = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

void setup() {
  myDisplay.begin();
  myDisplay.setIntensity(5);
  myDisplay.displayClear();
  myDisplay.displayText("Hello World", PA_CENTER, 75, 0, PA_SCROLL_RIGHT, PA_SCROLL_RIGHT);
}

void loop() {
  if (myDisplay.displayAnimate()) {
    myDisplay.displayReset();
  }
}
```

### Output

'Hello World' scrolls across the 4 dot matrix modules.

## 9. 0.96 inch OLED Display

**File:** `0.96_INCH_OLED-Display.ino`

### Objective

To display name, enrollment number and class on a 0.96 inch SSD1306 OLED using I2C.

### Circuit Connections

OLED VCC to 5V, GND to GND, SDA to A4, SCL to A5.

### Code

```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(9600);
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 8);
  display.println("Name : Jayesh");

  display.setCursor(0, 28);
  display.println("Enroll : ADT26SAIB0077");

  display.setCursor(0, 48);
  display.println("Class : SOAI-2 (Batch-2)");

  display.display();
}

void loop() {
}
```

### Output

OLED displays name, enrollment number and class.

## 10. MPU6050 Accel-Gyro to Display X, Y and Z

**File:** `MPU6050_ACCEGYRO_To_display_X_Y_Z.ino`

### Objective

To read accelerometer and gyroscope values from the MPU6050 using I2C register access.

### Circuit Connections

MPU6050 VCC to 5V, GND to GND, SDA to A4, SCL to A5.

### Code

```cpp
#include <Wire.h>

constexpr uint8_t MPU_ADDR = 0x68;
constexpr float ACCEL_SCALE = 9.80665f / 16384.0f;
constexpr float GYRO_SCALE = 1.0f / 131.0f;

void writeReg(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission(true);
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  writeReg(0x6B, 0x00); // Wake up MPU6050
  writeReg(0x1C, 0x00); // Configure accelerometer (+/-2g)
  writeReg(0x1B, 0x00); // Configure gyroscope (+/-250 deg/s)
}

void loop() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B); // Starting register for ACCEL_XOUT_H
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, static_cast<uint8_t>(14), static_cast<uint8_t>(true));

  if (Wire.available() == 14) {
    int16_t ax = (Wire.read() << 8) | Wire.read();
    int16_t ay = (Wire.read() << 8) | Wire.read();
    int16_t az = (Wire.read() << 8) | Wire.read();
    Wire.read(); Wire.read(); // Skip temperature registers
    int16_t gx = (Wire.read() << 8) | Wire.read();
    int16_t gy = (Wire.read() << 8) | Wire.read();
    int16_t gz = (Wire.read() << 8) | Wire.read();

    Serial.print(F("Acc [m/s^2]: "));
    Serial.print(ax * ACCEL_SCALE, 2); Serial.print(F(", "));
    Serial.print(ay * ACCEL_SCALE, 2); Serial.print(F(", "));
    Serial.print(az * ACCEL_SCALE, 2);

    Serial.print(F(" | Gyro [deg/s]: "));
    Serial.print(gx * GYRO_SCALE, 2); Serial.print(F(", "));
    Serial.print(gy * GYRO_SCALE, 2); Serial.println(gz * GYRO_SCALE, 2);
  }
  delay(100);
}
```

### Output

Serial Monitor (115200 baud) shows X, Y, Z acceleration and gyro values.

## 11. LED Blinking using ESP32

**File:** `LED_blinking_using_ESP32.ino`

### Objective

To blink the onboard LED of the ESP32 board.

### Circuit Connections

Onboard LED is connected internally to GPIO 2; no external wiring needed.

### Code

```cpp
#define ONBOARD_LED 2

void setup() {
  pinMode(ONBOARD_LED, OUTPUT);
}

void loop() {
  digitalWrite(ONBOARD_LED, HIGH);
  delay(1000);
  digitalWrite(ONBOARD_LED, LOW);
  delay(1000);
}
```

### Output

The onboard LED turns ON and OFF every 1 second.
