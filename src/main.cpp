#include <Arduino.h>

#include <WiFi.h>

const char* ssid = "hola";
const char* password = "Kf4Us1Mm3m";

WiFiServer server(80);

void setup() {
  Serial.begin(115200);
  pinMode(2, OUTPUT);    // Pin del relevador
  digitalWrite(2, HIGH); // Empezar apagado (lógica inversa)

  Serial.print("Conectando a ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi conectado.");
  Serial.println("Direccion IP: ");
  Serial.println(WiFi.localIP()); // Esta IP la anotaremos
  server.begin();
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    String currentLine = "";
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        if (c == '\n') {
          if (currentLine.length() == 0) {
            // Respuesta HTTP
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println();
            client.print("<h1 'style=color:gray;'>Control de Armario de Angel</h1>");
            client.print("<p><a href=\"/H\"><button style='height:50px;width:100px'>ENCENDER</button></a></p>");
            client.print("<p><a href=\"/L\"><button style='height:50px;width:100px'>APAGAR</button></a></p>");
            client.println();
            break;
          } else {
            currentLine = "";
          }
        } else if (c != '\r') {
          currentLine += c;
        }

        // Control del relevador según el link presionado
        if (currentLine.endsWith("GET /L")) digitalWrite(2, HIGH); // Apaga
        if (currentLine.endsWith("GET /H")) digitalWrite(2, LOW);  // Enciende
      }
    }
    client.stop();
  }
}