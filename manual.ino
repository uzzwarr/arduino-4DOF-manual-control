#include <Servo.h>

Servo servo1; // D7 ← A0
Servo servo2; // D8 ← A2 
Servo servo3; // D10 ← A4 
Servo servo4; // D12 ← A5

const int sampleCount = 5;


const int calibD8_min = 0;
const int calibD8_max = 1023;
const int calibD10_min = 0;
const int calibD10_max = 1023;


const int angleD8_min = 0;  
const int angleD8_max = 180;  
const int angleD10_min = 0;   
const int angleD10_max = 180; 

int readSmooth(int pin) {
  long total = 0;
  for (int i = 0; i < sampleCount; i++) {
    total += analogRead(pin);
    delay(2);
  }
  return total / sampleCount;
}

void setup() {
  servo1.attach(7);
  servo2.attach(8);
  servo3.attach(10);
  servo4.attach(12);
}

void loop() {
  int val1 = readSmooth(A0);
  int val2 = readSmooth(A2); // D8
  int val3 = readSmooth(A4); // D10
  int val4 = readSmooth(A5);

  int ang1 = map(val1, 0, 1023, 0, 180);
  
  int ang2 = map(val2, calibD8_min, calibD8_max, angleD8_min, angleD8_max);
  ang2 = constrain(ang2, angleD8_min, angleD8_max); 
  
  int ang3 = map(val3, calibD10_min, calibD10_max, angleD10_min, angleD10_max);
  ang3 = constrain(ang3, angleD10_min, angleD10_max);
  
  int ang4 = map(val4, 0, 1023, 0, 180);

  servo1.write(ang1);
  servo2.write(ang2);
  servo3.write(ang3);
  servo4.write(ang4);

  delay(20); // delay for stabilization
}