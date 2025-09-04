#include <Wire.h>
#include "RTClib.h"

RTC_DS3231 rtc;

int sensorPin = 7;   // Pin de salida D0 del HW-006
int sensorState = 0;

void setup() {
  Serial.begin(9600);
  pinMode(sensorPin, INPUT);

  if (!rtc.begin()) {
    Serial.println("No se encuentra RTC");
    while (1);
  }

  if (rtc.lostPower()) {
    Serial.println("RTC perdió energía, ajustando fecha/hora...");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__))); 
  }
}

void loop() {
  sensorState = digitalRead(sensorPin);

  if (sensorState == HIGH) {  // El sensor detecta
    DateTime now = rtc.now();

    Serial.print("PCB: ");
    Serial.print(now.year(), DEC);
    Serial.print('/');
    Serial.print(now.month(), DEC);
    Serial.print('/');
    Serial.print(now.day(), DEC);
    Serial.print(" ");
    Serial.print(now.hour(), DEC);
    Serial.print(':');
    Serial.print(now.minute(), DEC);
    Serial.print(':');
    Serial.println(now.second(), DEC);

    delay(500); // Evitar repeticiones muy rápidas
  }
}

