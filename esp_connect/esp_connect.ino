#include <WiFi.h>
#include <HTTPClient.h>
const char* ssid = "Inteli.Iot";
const char* password = "%(Yk(sxGMtvFEs.3";
const char* ubidotsToken = "BBUS-yNmdDPCmtQPUNUJDlrXKG8s4YVXIs6";
const char* deviceLabel = "esp32"; // Nome do device no Ubidots
void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi ..");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(1000);
  }
  Serial.println(WiFi.localIP());
}
void setup() {
  Serial.begin(115200);
  initWiFi();
}
void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    int rssi = WiFi.RSSI();
    unsigned long tempo = millis() / 1000; // tempo em segundos
    String url = "http://industrial.api.ubidots.com/api/v1.6/devices/";
    url += deviceLabel;
    String payload = "{\"sinal\":";
    payload += rssi;
    payload += ",\"tempo\":";
    payload += tempo;
    payload += "}";
    http.begin(url);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("X-Auth-Token", ubidotsToken);
    int httpResponseCode = http.POST(payload);
    http.end();
  } else {
    Serial.println("WiFi desconectado");
    initWiFi();
  }
  delay(8000); // envia a cada 8 segundos
}