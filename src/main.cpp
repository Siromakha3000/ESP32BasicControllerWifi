#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "CarBot";
const char* password = "12345678";

WebServer server(80);

// Motor pins
int IN1 = 23;
int IN2 = 22;
int IN3 = 1;
int IN4 = 3;


// State machine for car movement
enum CarState {
  STOP,
  FORWARD,
  BACKWARD,
  LEFT,
  RIGHT
};

CarState currentState = STOP;
CarState lastState = STOP;

void applyState(CarState state) {
  switch (state) {
    case RIGHT:
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
      break;
    case LEFT:
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
      break;
    case FORWARD:
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
      break;
    case BACKWARD:
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
      break;
    case STOP:
    default:
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, LOW);
      break;
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  WiFi.softAP(ssid, password);
  Serial.println("WiFi hotspot started");
  Serial.println(WiFi.softAPIP());

  server.on("/", []() {
    server.send(200, "text/html",
      "<h1>CarBot Control</h1>"
      "<button onclick=\"location.href='/forward'\">Forward</button>"
      "<button onclick=\"location.href='/backward'\">Backward</button>"
      "<button onclick=\"location.href='/left'\">Left</button>"
      "<button onclick=\"location.href='/right'\">Right</button>"
      "<button onclick=\"location.href='/stop'\">Stop</button>"
    );
  });


  server.on("/forward", []() { currentState = FORWARD; server.send(200, "text/plain", "Forward"); });
  server.on("/backward", []() { currentState = BACKWARD; server.send(200, "text/plain", "Backward"); });
  server.on("/left", []() { currentState = LEFT; server.send(200, "text/plain", "Left"); });
  server.on("/right", []() { currentState = RIGHT; server.send(200, "text/plain", "Right"); });
  server.on("/stop", []() { currentState = STOP; server.send(200, "text/plain", "Stop"); });

  server.begin();
  // move_forward(); // Start moving forward immediately
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
  // Only update motors if state changed
  if (currentState != lastState) {
    applyState(currentState);
    lastState = currentState;
  }
}
