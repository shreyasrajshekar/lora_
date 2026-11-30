// Step 2: IR receive dump. Point a remote at the VS1838B and press a button.
#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>

const uint16_t kRecvPin = IR_RX_PIN;
const uint16_t kCaptureBuffer = 1024;  // AC remotes send long frames
const uint8_t  kTimeout = 50;          // ms of silence = end of frame

IRrecv irrecv(kRecvPin, kCaptureBuffer, kTimeout, true);
decode_results results;

void setup() {
  Serial.begin(115200);
  delay(500);
  irrecv.setUnknownThreshold(12);
  irrecv.enableIRIn();
  Serial.printf("IR RX ready on GPIO%d. Press a remote button.\n", kRecvPin);
}

void loop() {
  if (irrecv.decode(&results)) {
    Serial.println("---- frame ----");
    Serial.print(resultToHumanReadableBasic(&results));
    Serial.print(resultToSourceCode(&results));   // raw timings array
    Serial.println();
    irrecv.resume();
  }
  yield();
}
