//library for LCD
#include <LiquidCrystal.h>

const int trigPin = 1;
const int echoPin = 0;
const int red = 2;
const int green = 3;
const int blue = 4;
const int tonePin = 8;

//the speed of sound in cm/microsecond at 20 °c
#define soundSpeed 0.034
//variable to convert cm to inches
#define cmToInch 0.393701
// initialize the library with the numbers of the interface pins
LiquidCrystal lcd(21, 20, 10, 7, 6, 5);

long duration;
float distCm;
float distInch;
int redV;
int greenV;
int blueV;

void setup() {
  // put your setup code here, to run once:
  lcd.begin(16, 2);
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(blue,OUTPUT);
  pinMode(tonePin, OUTPUT);
}

void loop() {
  // Clear trigPin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  // Activate trigpin sends out pulse
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  //deactivate trigPin
  digitalWrite(trigPin, LOW);
  //reads echoPin and returns time traveled in microseconds
  duration = pulseIn(echoPin, HIGH);
  //distance in CM
  distCm = duration * soundSpeed;
  //distance in inches
  distInch = distCm * cmToInch;
  if (distCm < 10){
    lcd.setCursor(0,0);
    lcd.setCursor(0,1);
    lcd.print("Object too close");
  } else if (distCm > 1590){
    lcd.setCursor(0,0);
    lcd.setCursor(0,1);
    lcd.print("Object too far!");
  } else{  
    lcd.setCursor(0,0);
    lcd.print("Cm: ");
    lcd.print(distCm);
    lcd.setCursor(0,1);
    lcd.print("Inches: ");
    lcd.print(distInch);
  }
  // clear the LED
  redV = 0;
  greenV = 0;
  blueV = 0;
  analogWrite(red, 0);
  analogWrite(green, 0);
  analogWrite(blue, 0);
  
  if (distCm >= 50){
    greenV = 255;
    analogWrite(green, greenV);
  }
  else if (distCm < 49 && distCm >= 25 ){
    blueV = 255;
    analogWrite(blue, blueV);
    tone(tonePin, 1000, 200);
  }
  else {
    redV = 255;
    analogWrite(red, redV);
    tone(tonePin, 5000, 200);
  }
  delay(500);
  lcd.clear();
  noTone(tonePin);
  
}
