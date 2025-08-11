#include <WiFiS3.h>
#include <WebServer.h>
#include "secrets.h"
#include "index_htm.h"
#include <TM1637Display.h>

#define CLK 2
#define DIO 3
TM1637Display display(CLK, DIO);

WebServer server(80);

// Sensor-Pins
const int trigPin = 7;
const int echoPin = 8;

// Logik
int Distancetrigger = 15;
int Openhowmuch = 0;

void setup() {
  Serial.begin(115200);
  WiFi.begin(SECRET_SSID, SECRET_PASS);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nVerbunden mit IP: " + WiFi.localIP().toString());

  display.setBrightness(1);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // HTML-Seite
  server.on("/", []() {
    server.send(200, "text/html", index_html);
  });

  // Daten vom Browser empfangen
  server.on("/set", []() {
    if (server.hasArg("trigger")) {
      Distancetrigger = server.arg("trigger").toInt();
      Serial.println("Neuer Trigger: " + String(Distancetrigger));
    }
    server.send(200, "text/plain", "OK");
  });

  // Daten an Browser senden
  server.on("/data", []() {
    long duration;
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    duration = pulseIn(echoPin, HIGH);
    int cm = duration / 29 / 2;

    int percent = map(cm, 5, 30, 100, 0);
    percent = constrain(percent, 0, 100);

    String json = "{\"distance\":" + String(cm) +
                  ",\"triggered\":" + String(Openhowmuch) +
                  ",\"percent\":" + String(percent) + "}";
    server.send(200, "application/json", json);
  });

  server.begin();
  Serial.println("HTTP-Server gestartet");
}

void loop() {
  server.handleClient();

  // Sensor + Display
  long duration;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  int cm = duration / 29 / 2;

  if (cm < Distancetrigger) {
    display.showNumberDec(8888, false);
    Openhowmuch++;
    delay(4000);
    display.clear();
  } else {
    display.showNumberDec(Openhowmuch);
  }

  delay(500);
}
