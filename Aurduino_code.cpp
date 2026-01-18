#include <WiFi.h>
#include <HTTPClient.h>

#define ROOM_ID 1          // Change for each room
#define AQI_THRESHOLD 100  // Alert threshold
#define RELAY_PIN 5        // Air purifier relay pin

const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";
const char* serverURL = "http://YOUR_SERVER_IP:5000/update";

void setup() {
  Serial.begin(9600);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected");
}

void loop() {
  int aqi = random(50, 180);  // Simulated AQI (replace with sensor reading)

  Serial.print("Room ");
  Serial.print(ROOM_ID);
  Serial.print(" AQI: ");
  Serial.println(aqi);

  if (aqi > AQI_THRESHOLD) {
    digitalWrite(RELAY_PIN, HIGH); // Turn purifier ON
  } else {
    digitalWrite(RELAY_PIN, LOW);  // Turn purifier OFF
  }

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverURL);
    http.addHeader("Content-Type", "application/json");

    String json = "{\"room\":" + String(ROOM_ID) + ",\"aqi\":" + String(aqi) + "}";
    http.POST(json);
    http.end();
  }

  delay(5000);
}
