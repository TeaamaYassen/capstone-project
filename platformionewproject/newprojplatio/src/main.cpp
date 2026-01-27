#include <Arduino.h>
#include "ethernet_net.h"

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n=== Ethernet Bring-Up Test ===");

  for (int i = 0; i < 10; i++) {
    if (ethernet_begin()) break;
    Serial.println("Retrying in 2s...");
    delay(2000);
  }

  Serial.print("Ethernet IP: ");
  Serial.println(ethernet_ip());

  if (ethernet_ready()) {
    ethernet_web_begin();
    Serial.print("Open in browser: http://");
    Serial.println(ethernet_ip());
  }
}

void loop() {
  ethernet_web_poll();

  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 5000) {
    lastPrint = millis();
    Serial.print("Ethernet ready: ");
    Serial.println(ethernet_ready() ? "YES" : "NO");
  }
}
