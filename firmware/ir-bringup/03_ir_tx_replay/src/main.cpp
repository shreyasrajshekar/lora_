// Step 3: IR transmit test. Sends Sony power (0xA90, 12 bit) at boot+3s and on PRG button.
#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>

#define PRG_PIN 0
#define LED_PIN 35

IRsend irsend(IR_TX_PIN);

void sendPower() {
  Serial.println("Sending Sony 0xA90 (12 bit) x3");
  digitalWrite(LED_PIN, HIGH);
  irsend.sendSony(0xA90, 12, 2);   // 1 send + 2 repeats, like the real remote
  digitalWrite(LED_PIN, LOW);
}

void setup() {
  Serial.begin(115200);
  pinMode(PRG_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  irsend.begin();
  Serial.printf("IR TX ready on GPIO%d. Sending in 3s; press PRG to resend.\n", IR_TX_PIN);
  delay(3000);
  sendPower();
}

void loop() {
  if (digitalRead(PRG_PIN) == LOW) {
    sendPower();
    delay(1500);   // debounce / avoid re-toggling the TV
  }
  delay(20);
}
