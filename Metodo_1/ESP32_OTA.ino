/*
Programa para actualizar el ESP via OTA.
Sirve para una unica vez.
La PC y el ESP tienen que estar en la misma red.
En la IDE de arduino en puertos aparecera network port (esperar un rato) y el ESP con el nombre "ESP_OTA"
La contraseña para subir el nuevo script es "1234"
Proceder como de costumbre 
*/

#include <WiFi.h>
#include <ArduinoOTA.h>

// Cambia estos datos por los de tu red Wi-Fi
const char* ssid = "TU_RED_WIFI";
const char* password = "TU_CONTRASEÑA";

const int LED_PIN = 2;  // LED interno del ESP32

void setup() {
  Serial.begin(115200);
  Serial.println("Iniciando...");

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // Conectar al Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_PIN, HIGH);
    delay(250);
    digitalWrite(LED_PIN, LOW);
    delay(250);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi conectado!");
  digitalWrite(LED_PIN, HIGH);  // LED fijo encendido
  Serial.print("Dirección IP: ");
  Serial.println(WiFi.localIP());

  // --- CONFIGURACIÓN OTA ---
  ArduinoOTA.setHostname("ESP_OTA");  // Nombre que aparecerá en el IDE
  ArduinoOTA.setPassword("1234");     // (Opcional) Contraseña para actualizar

  // Callbacks para ver el progreso en el Monitor Serie
  ArduinoOTA.onStart([]() {
    String type = (ArduinoOTA.getCommand() == U_FLASH) ? "sketch" : "filesystem";
    Serial.println("\nIniciando actualización de " + type);
  });

  ArduinoOTA.onEnd([]() {
    Serial.println("\n¡Actualización terminada!");
  });

  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    Serial.printf("Progreso: %u%%\r", (progress / (total / 100)));
  });

  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("Error[%u]: ", error);
    if (error == OTA_AUTH_ERROR) Serial.println("Fallo de autenticación");
    else if (error == OTA_BEGIN_ERROR) Serial.println("Fallo al iniciar");
    else if (error == OTA_CONNECT_ERROR) Serial.println("Fallo de conexión");
    else if (error == OTA_RECEIVE_ERROR) Serial.println("Fallo de recepción");
    else if (error == OTA_END_ERROR) Serial.println("Fallo al terminar");
  });

  // Iniciar el servicio OTA
  ArduinoOTA.begin();
  Serial.println("OTA listo. Esperando actualizaciones...");
}

void loop() {
  // ESTA LÍNEA ES OBLIGATORIA. Mantiene el servicio OTA escuchando
  ArduinoOTA.handle();
}
