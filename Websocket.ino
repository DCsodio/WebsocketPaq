#include <WiFi.h>
#include <WebSocketsClient.h>
#include <ArduinoJson.h>

#define TX_PIN 5 // Pin TX del ESP32-C6
#define RX_PIN 4  // Pin RX (solo si querés recibir, sino no es necesario)

const char* ssid     = "TU_SSID";
const char* password = "TU_PASSWORD";

WebSocketsClient webSocket;

// Callback para eventos del WebSocket
void webSocketEvent(WStype_t type, uint8_t * payload, size_t length) {
  switch(type) {
    case WStype_CONNECTED:
      Serial.println("Conectado al servidor WebSocket");
      // Apenas conecta, mandamos un JSON de ejemplo
      break;

    case WStype_TEXT:
      Serial.printf("Texto recibido: %s\n", payload);
      mandarUart(payload);

      break;

    case WStype_DISCONNECTED:
      Serial.println("Desconectado del servidor");
      break;
  }
}

void sendJsonData(String accion, int hipo, int catop, int catad, int posx, int posy) {
  // Crear documento JSON
  StaticJsonDocument<200> doc;
  doc["accion"]  =accion;
  doc["hipo"]  = hipo;
  doc["catop"] = catop;
  doc["catad"] = catad;
  doc["posx"]  = posx;
  doc["posy"]  = posy;

  // Serializar a string
  String jsonStr;
  serializeJson(doc, jsonStr);

  // Enviar por WebSocket
  webSocket.sendTXT(jsonStr);

  Serial.print("JSON enviado: ");
  Serial.println(jsonStr);
}
void mandarUart(uint8_t * payload){  
  Serial.print((char*)payload);  

}
void setup() {
  Serial1.begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);

  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado");

  // Conectar al servidor WebSocket
  webSocket.begin("192.168.1.100", 81, "/"); // Cambiá IP y puerto
  webSocket.onEvent(webSocketEvent);
}

void loop() {
  
  webSocket.loop();

   if (Serial.available()) {
    String msg = Serial.readStringUntil('\n');  // leo hasta salto de línea

    StaticJsonDocument<200> doc;   // reserva memoria en stack
    DeserializationError error = deserializeJson(doc, msg);

    if (error) {
      Serial.print("Error parseando JSON: ");
      Serial.println(error.f_str());
      return;
    }

    String accion = doc["accion"];
    int hipo  = doc["hipo"];
    int catop = doc["catop"];
    int catad = doc["catad"];
    int posx = doc["posx"];
    int posy = doc["posy"];
    sendJsonData(accion, hipo, catop, catad, posx, posy);
  }
  if
  // Ejemplo: mandar JSON cada 5 segundos
  static unsigned long lastSend = 0;
  
}