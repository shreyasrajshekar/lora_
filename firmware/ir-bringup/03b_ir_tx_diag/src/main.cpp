// Diagnostic: GPIO5 slow blink (1s on / 1s off). IR LED should glow steadily on camera.
#include <Arduino.h>
void setup() {
  Serial.begin(115200);
  pinMode(5, OUTPUT);
  pinMode(35, OUTPUT);
}
void loop() {
  digitalWrite(5, HIGH); digitalWrite(35, HIGH);
  Serial.println("GPIO5 HIGH");
  delay(1000);
  digitalWrite(5, LOW); digitalWrite(35, LOW);
  Serial.println("GPIO5 LOW");
  delay(1000);
}
