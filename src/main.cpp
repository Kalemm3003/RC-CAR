#include <WiFi.h>

void setup() {
  Serial.begin(115200);

  // Attendre sérieusement que le port USB soit prêt (max 3 sec)
  unsigned long start = millis();
  while (!Serial && millis() - start < 3000) {
    delay(10);
  }

  Serial.println("=== TEST ESP32-C3 ===");

  // Activation du Wi-Fi en AP
  WiFi.mode(WIFI_AP);
  bool ok = WiFi.softAP("ESP32_TEST", "12345678");

  if (ok) {
    Serial.println("AP OK");
    Serial.print("IP: ");
    Serial.println(WiFi.softAPIP());
  } else {
    Serial.println("AP FAILED");
  }
}

void loop() {
  Serial.println("Loop alive...");
  delay(2000);
}