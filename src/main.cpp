// #include <Arduino.h>
// #include <WiFi.h>
// #include <WebServer.h>

// const char* ssid = "CarBot";
// const char* password = "12345678";

// WebServer server(80);

// // Motor pins
// int IN1 = 35;
// int IN2 = 34;
// int IN3 = 27;
// int IN4 = 25;

// // Motor control functions
// void move_forward() {
//   digitalWrite(IN1, HIGH);
//   digitalWrite(IN2, LOW);
//   digitalWrite(IN3, HIGH);
//   digitalWrite(IN4, LOW);
// }
// void move_backward() {
//   digitalWrite(IN1, LOW);
//   digitalWrite(IN2, HIGH);
//   digitalWrite(IN3, LOW);
//   digitalWrite(IN4, HIGH);
// }
// void move_left() {
//   digitalWrite(IN1, LOW);
//   digitalWrite(IN2, HIGH);
//   digitalWrite(IN3, HIGH);
//   digitalWrite(IN4, LOW);
// }
// void move_right() {
//   digitalWrite(IN1, HIGH);
//   digitalWrite(IN2, LOW);
//   digitalWrite(IN3, LOW);
//   digitalWrite(IN4, HIGH);
// }
// void stopMotors() {
//   digitalWrite(IN1, LOW);
//   digitalWrite(IN2, LOW);
//   digitalWrite(IN3, LOW);
//   digitalWrite(IN4, LOW);
// }

// void setup() {
//   Serial.begin(115200);

//   pinMode(IN1, OUTPUT);
//   pinMode(IN2, OUTPUT);
//   pinMode(IN3, OUTPUT);
//   pinMode(IN4, OUTPUT);
//   digitalWrite(IN1, LOW);
//   digitalWrite(IN2, LOW);
//   digitalWrite(IN3, LOW);
//   digitalWrite(IN4, LOW);

//   WiFi.softAP(ssid, password);
//   Serial.println("WiFi hotspot started");
//   Serial.println(WiFi.softAPIP());

//   server.on("/", []() {
//     server.send(200, "text/html",
//       "<h1>CarBot Control</h1>"
//       "<button onclick=\"location.href='/forward'\">Forward</button>"
//       "<button onclick=\"location.href='/backward'\">Backward</button>"
//       "<button onclick=\"location.href='/left'\">Left</button>"
//       "<button onclick=\"location.href='/right'\">Right</button>"
//       "<button onclick=\"location.href='/stop'\">Stop</button>"
//     );
//   });

//   server.on("/forward", []() { move_forward(); server.send(200, "text/plain", "Forward"); });
//   server.on("/backward", []() { move_backward(); server.send(200, "text/plain", "Backward"); });
//   server.on("/left", []() { move_left(); server.send(200, "text/plain", "Left"); });
//   server.on("/right", []() { move_right(); server.send(200, "text/plain", "Right"); });
//   server.on("/stop", []() { stopMotors(); server.send(200, "text/plain", "Stop"); });

//   server.begin();
//   // move_forward(); // Start moving forward immediately
//   Serial.println("HTTP server started");
// }

// void loop() {
//   server.handleClient();
// }
