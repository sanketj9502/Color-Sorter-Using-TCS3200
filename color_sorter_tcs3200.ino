#include<LiquidCrystal.h>
LiquidCrystal lcd(14,15,16,17,18,19);

#include<Servo.h>
Servo s;

#define S0 4
#define S1 5
#define S2 7
#define S3 6
#define sensorOut 8

// Stores frequency read by the photodiodes
int redFrequency = 0;
int greenFrequency = 0;
int blueFrequency = 0;

int i = 0;
int k = 0;
void setup() {
  // Setting the outputs
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  
  // Setting the sensorOut as an input
  pinMode(sensorOut, INPUT);
  
  // Setting frequency scaling to 20%
  digitalWrite(S0,HIGH);
  digitalWrite(S1,LOW);
  
   // Begins serial communication 
  Serial.begin(9600);
  s.attach(9);
  lcd.begin(16,2);
}
void loop() {
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("RED    : ");lcd.print(i);
  lcd.setCursor(0,1);
  lcd.print("YELLOW : ");lcd.print(k);
  digitalWrite(S2,LOW);
  digitalWrite(S3,LOW);
  redFrequency = pulseIn(sensorOut, LOW);
  delay(100);
  digitalWrite(S2,HIGH);
  digitalWrite(S3,HIGH);
  greenFrequency = pulseIn(sensorOut, LOW);
  Serial.println(greenFrequency);
  if(greenFrequency < 120 && greenFrequency > 115)
  {k++; s.write(90);
  Serial.println("YELLOW");delay(4000);
  }
   if(greenFrequency > 150)
  {i++; s.write(0);
  Serial.println("RED");delay(4000);
  }
  delay(100);
  digitalWrite(S2,LOW);
  digitalWrite(S3,HIGH);
  blueFrequency = pulseIn(sensorOut, LOW);
  delay(100);
}
