#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <Bluepad32.h>

// WLAN-Konfiguration
const char* ssid = "Wuhan LAN";
const char* password = "mhxUWtethf4j";

// Erstelle einen AsyncWebServer auf Port 80 und einen WebSocket-Endpoint /ws
AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

// Globaler Controller-Zeiger (wir nehmen hier nur den ersten verbundenen Controller)
ControllerPtr controller = nullptr;

// Bluepad32 Callback: Controller verbunden
void onConnectedController(ControllerPtr ctl) {
  controller = ctl;
  Serial.println("Controller connected");
  ws.textAll("Controller connected");
}

// Bluepad32 Callback: Controller getrennt
void onDisconnectedController(ControllerPtr ctl) {
  controller = nullptr;
  Serial.println("Controller disconnected");
  ws.textAll("Controller disconnected");
}

// WebSocket-Event-Callback (für Debugging)
void onWsEvent(AsyncWebSocket *server, AsyncWebSocketClient *client,
               AwsEventType type, void *arg, uint8_t *data, size_t len) {
  if (type == WS_EVT_CONNECT) {
    Serial.printf("WebSocket client #%u connected from %s\n", client->id(), client->remoteIP().toString().c_str());
  } else if (type == WS_EVT_DISCONNECT) {
    Serial.printf("WebSocket client #%u disconnected\n", client->id());
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi!");
  Serial.println("IP: " + WiFi.localIP().toString());

  // WebSocket-Setup
  ws.onEvent(onWsEvent);
  server.addHandler(&ws);

  // Bereitstellung einer einfachen HTML-Seite, die sich mit dem WebSocket verbindet
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    const char html[] PROGMEM = R"rawliteral(
      <!DOCTYPE html>
      <html>
      <head>
        <meta charset="utf-8">
        <title>ESP32 Controller Log</title>
      </head>
      <body>
        <h1>ESP32 Controller Log</h1>
        <pre id="log"></pre>
        <script>
          var ws = new WebSocket('ws://' + location.host + '/ws');
          ws.onmessage = function(event) {
            document.getElementById('log').innerHTML += event.data + "\n";
          };
        </script>
      </body>
      </html>
    )rawliteral";
    request->send_P(200, "text/html", html);
  });
  server.begin();

  // Bluepad32 initialisieren
  BP32.setup(&onConnectedController, &onDisconnectedController);
  BP32.forgetBluetoothKeys();
}

void loop() {
  // Aktualisiere Bluepad32 (prüft, ob neue Controller-Events vorliegen)
  if (BP32.update()) {
    // Wenn ein Controller verbunden ist, lese dessen Input aus und sende ihn per WebSocket
    if (controller && controller->isConnected()) {
      int axisX = controller->axisX();     // Bereich: -511 bis 511
      int axisY = controller->axisY();     // Bereich: -511 bis 511
      int throttleVal = controller->throttle(); // Typischerweise 0 bis 1023
      uint16_t buttons = controller->buttons();
      
      String msg = "Controller state: axisX=" + String(axisX) +
                   ", axisY=" + String(axisY) +
                   ", throttle=" + String(throttleVal) +
                   ", buttons=0x" + String(buttons, HEX);
      Serial.println(msg);
      ws.textAll(msg);
    }
  }
  delay(100);
}
