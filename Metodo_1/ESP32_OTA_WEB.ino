#include <WiFi.h>
#include <WebServer.h>
#include <HTTPUpdateServer.h>

const char* ssid = "BrazoRobot";
const char* password = "easyrobot";

const int LED_PIN = 2;  // LED interno del ESP32

WebServer server(80);
HTTPUpdateServer httpUpdater;

// Página principal con el formulario
const char* htmlIndex =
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
  "</style>"
  "</head><body>"
  "<div class='container'>"
  "<h2>🔧 ESP32 - Actualización OTA</h2>"
  "<form method='POST' action='/update' enctype='multipart/form-data'>"
  "<p>Selecciona el archivo .bin del firmware:</p>"
  "<input type='file' name='firmware' accept='.bin' required><br>"
  "<input type='submit' value='Actualizar Firmware'>"
  "</form>"
  "</div>"
  "</body></html>";

void setup(void) {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.println("Conectando al Wi-Fi...");
  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_PIN, HIGH);
    delay(250);
    digitalWrite(LED_PIN, LOW);
    delay(250);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("Wi-Fi conectado!");
  digitalWrite(LED_PIN, HIGH);  // LED fijo encendido
  Serial.print("Dirección IP: ");
  Serial.println(WiFi.localIP());

  // Página principal
  server.on("/", HTTP_GET, []() {
    server.send(200, "text/html", htmlIndex);
  });

  // Configurar el actualizador OTA con usuario y contraseña
  // Cambia "admin" y "admin123" por los que quieras
  httpUpdater.setup(&server, "/update", "admin", "admin123");

  server.begin();
  Serial.println("Servidor HTTP iniciado");
  Serial.println("Abre el navegador en: http://" + WiFi.localIP().toString());
}

void loop(void) {
  server.handleClient();
  delay(1);
}