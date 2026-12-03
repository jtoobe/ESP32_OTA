#include "ota_web.h"

void setup() {
   Serial.begin(115200);
  Serial.println("Iniciando...");
  setupOTA();
  Serial.println("Versión 1.0");
}

void loop() {
  handleOTA();
  Serial.println("Hola v1");
  delay(2000);
}