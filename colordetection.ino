#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define S0 4
#define S1 5
#define S2 6
#define S3 7
#define sensorOut 8

int redFrequency = 0;
int greenFrequency = 0;
int blueFrequency = 0;

void setup()
{
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(sensorOut, INPUT);

  // Frequency scaling 20%
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Color Detector");
  delay(2000);
  lcd.clear();
}

void loop()
{
  // Read RED
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  redFrequency = pulseIn(sensorOut, LOW);

  // Read GREEN
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  greenFrequency = pulseIn(sensorOut, LOW);

  // Read BLUE
  digitalWrite(S2, LOW);
  digitalWrite(S3, HIGH);
  blueFrequency = pulseIn(sensorOut, LOW);

  // Serial Monitor
  Serial.print("R=");
  Serial.print(redFrequency);
  Serial.print(" G=");
  Serial.print(greenFrequency);
  Serial.print(" B=");
  Serial.println(blueFrequency);

  String color = "UNKNOWN";

  // RED
  if (redFrequency >= 25 && redFrequency <= 40 &&
      greenFrequency >= 80 && greenFrequency <= 110 &&
      blueFrequency >= 70 && blueFrequency <= 100)
  {
    color = "RED";
  }

  // GREEN
  else if (redFrequency >= 40 && redFrequency <= 60 &&
           greenFrequency >= 40 && greenFrequency <= 60 &&
           blueFrequency >= 50 && blueFrequency <= 72)
  {
    color = "GREEN";
  }

  // BLUE
  else if (redFrequency >= 65 && redFrequency <= 96 &&
           greenFrequency >= 50 && greenFrequency <= 75 &&
           blueFrequency >= 30 && blueFrequency <= 50)
  {
    color = "BLUE";
  }

  // ORANGE
  else if (redFrequency >= 10 && redFrequency <= 17 &&
           greenFrequency >= 40 && greenFrequency <= 60 &&
           blueFrequency >= 40 && blueFrequency <= 60)
  {
    color = "ORANGE";
  }

  // YELLOW
  else if (redFrequency >= 15 && redFrequency <= 25 &&
           greenFrequency >= 20 && greenFrequency <= 35 &&
           blueFrequency >= 35 && blueFrequency <= 50)
  {
    color = "YELLOW";
  }

  // WHITE
  else if (redFrequency >= 18 && redFrequency <= 26 &&
           greenFrequency >= 20 && greenFrequency <= 30 &&
           blueFrequency >= 18 && blueFrequency <= 26)
  {
    color = "WHITE";
  }

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Detected Color");

  lcd.setCursor(0, 1);
  lcd.print(color);

  delay(500);
}