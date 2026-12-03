#ifndef OTA_WEB_H
#define OTA_WEB_H

#include <WiFi.h>
#include <WebServer.h>
#include <HTTPUpdateServer.h>

// Configuración - cambia estos valores
const char* OTA_SSID = "BrazoRobot";
const char* OTA_PASSWORD = "easyrobot";
const char* OTA_USER = "admin";
const char* OTA_PASS = "admin123";

const int LED_PIN = 2;  // LED interno del ESP32

WebServer otaServer(80);
HTTPUpdateServer httpUpdater;

const char* otaHtmlIndex = 
"<!DOCTYPE html><html><head>"
"<meta charset='UTF-8'>"
"<title>ESP32 OTA</title>"
"<style>"
"body{font-family:Arial;text-align:center;margin-top:50px;background:#f0f0f0;}"
".container{background:white;padding:30px;border-radius:10px;display:inline-block;box-shadow:0 0 10px rgba(0,0,0,0.1);}"
"h2{color:#333;}"
"input[type=file]{margin:15px 0;padding:10px;}"
"input[type=submit]{background:#4CAF50;color:white;padding:10px 30px;border:none;border-radius:5px;cursor:pointer;font-size:16px;}"
"input[type=submit]:hover{background:#45a049;}"
".info{margin-top:20px;color:#666;font-size:14px;}"
"</style>"
"</head><body>"
"<div class='container'>"
"<h2>🔧 ESP32 - Actualización OTA</h2>"
"<form method='POST' action='/update' enctype='multipart/form-data'>"
"<p>Selecciona el archivo .bin del firmware:</p>"
"<input type='file' name='firmware' accept='.bin' required><br>"
"<input type='submit' value='Actualizar Firmware'>"
"</form>"
"<div class='info'>"
"<p>IP: <strong>%IP%</strong></p>"
"</div>"
"</div>"
"</body></html>";

void setupOTA() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(OTA_SSID, OTA_PASSWORD);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  
  Serial.println("Conectando al Wi-Fi...");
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

  // Reemplazar %IP% en el HTML
  String html = otaHtmlIndex;
  html.replace("%IP%", WiFi.localIP().toString());

  otaServer.on("/", HTTP_GET, [html]() {
    otaServer.send(200, "text/html", html);
  });

  httpUpdater.setup(&otaServer, "/update", OTA_USER, OTA_PASS);
  
  otaServer.begin();
  Serial.println("Servidor OTA iniciado");
  Serial.println("Abre: http://" + WiFi.localIP().toString());
}

void handleOTA() {
  otaServer.handleClient();
}

#endif