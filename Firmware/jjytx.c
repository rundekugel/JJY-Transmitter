//JJY Transmitter 
//For testing onky

#include <Wire.h>
#include "RTClib.h"

RTC_DS3231 rtc;

// Pin für 40 kHz (Timer1 -> D9 beim Arduino Nano/Uno)
const int carrierPin = 9;

// ===== 40 kHz EIN/AUS =====
void carrierOn() {
  // Timer1 aktivieren (40 kHz PWM)
  TCCR1A = _BV(COM1A0); // Toggle OC1A
}

void carrierOff() {
  // Ausgang LOW
  TCCR1A = 0;
  digitalWrite(carrierPin, LOW);
}

// ===== Setup =====
void setup() {
  pinMode(carrierPin, OUTPUT);
  
  // Timer1 konfigurieren für 40 kHz
  // 16 MHz / (2 * 200) = 40 kHz
  TCCR1A = 0;
  TCCR1B = _BV(WGM12) | _BV(CS10); // CTC Mode, Prescaler 1
  OCR1A = 199;

  Wire.begin();
  rtc.begin();

  // EINMALIG setzen (auskommentieren nach Upload!)
  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
}

// ===== Hilfsfunktion: Bit senden =====
void sendBit(int type) {
  // type: 0, 1 oder 2 (Marker)

  if (type == 0) {
    carrierOn();
    delay(200);
    carrierOff();
    delay(800);
  }
  else if (type == 1) {
    carrierOn();
    delay(500);
    carrierOff();
    delay(500);
  }
  else { // Marker
    carrierOn();
    delay(800);
    carrierOff();
    delay(200);
  }
}

// ===== BCD Kodierung =====
void sendBCD(int value, int bits) {
  for (int i = 0; i < bits; i++) {
    if (value & (1 << i)) {
      sendBit(1);
    } else {
      sendBit(0);
    }
  }
}

// ===== Loop =====
void loop() {
  DateTime now = rtc.now();

  int minute = now.minute();
  int hour = now.hour();

  // ===== Start Marker =====
  sendBit(2);

  // ===== Minute (BCD) =====
  sendBCD(minute % 10, 4);     // Einer
  sendBCD(minute / 10, 3);     // Zehner

  sendBit(2); // Marker

  // ===== Stunde (BCD) =====
  sendBCD(hour % 10, 4);
  sendBCD(hour / 10, 2);

  sendBit(2); // Marker

  // ===== Rest der Minute auffüllen =====
  // (vereinfachtes Signal, nicht vollständiges JJY)
  for (int i = 0; i < 60 - 20; i++) {
    sendBit(0);
  }
}
