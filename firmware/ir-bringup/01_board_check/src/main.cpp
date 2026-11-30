// Step 1: board check - serial, LED, OLED. No LoRa transmit here.
#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

#define VEXT_PIN 36   // LOW = OLED power on
#define LED_PIN  35
#define OLED_SDA 17
#define OLED_SCL 18
#define OLED_RST 21

U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R0, OLED_RST, OLED_SCL, OLED_SDA);

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(VEXT_PIN, OUTPUT);
  digitalWrite(VEXT_PIN, LOW);
  delay(100);
  oled.begin();
  oled.setFont(u8g2_font_6x10_tf);
}

void loop() {
  static uint32_t n = 0;
  digitalWrite(LED_PIN, n & 1);
  oled.clearBuffer();
  oled.drawStr(0, 12, "Heltec V3 OK");
  char buf[32];
  snprintf(buf, sizeof buf, "tick %lu", (unsigned long)n);
  oled.drawStr(0, 28, buf);
  snprintf(buf, sizeof buf, "chip %s", ESP.getChipModel());
  oled.drawStr(0, 44, buf);
  oled.sendBuffer();
  Serial.printf("tick %lu  chip=%s  freeheap=%u\n", (unsigned long)n++, ESP.getChipModel(), ESP.getFreeHeap());
  delay(1000);
}
