#include <Arduino.h>
#include "light_colours.h"
#include <iostream>
#include <chrono>
#include <ArduinoJson.h>
#include "ethernet_net.h"
#include "json_post.h"

// ================== PINS ==================
// NOTE: Make sure these do NOT overlap with W5500 SPI pins
int red = 6;
int green = 7;
int PIR = 2;
int echo_pin = 8;
int trig_pin = 9;

// ================== SENSOR VARS ==================
int PIR_val = 0;
float duration, distance;

// ================== LIGHT VARS ==================
double Tms = 1.0;
double duty = 0.1;

// ================== ETHERNET TIMING ==================
static unsigned long lastSendMs = 0;
static const unsigned long SEND_PERIOD_MS = 2000;

// ================== SERVER CONFIG ==================
// TODO: change to your backend
static const char* SERVER_HOST = "192.168.1.50";
static const uint16_t SERVER_PORT = 8080;
static const char* SERVER_PATH = "/api/occupancy";

void setup() {
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(PIR, INPUT);
  pinMode(echo_pin, INPUT);
  pinMode(trig_pin, OUTPUT);

  Serial.begin(115200);
  delay(200);

  Serial.println("Booting ESP32-C3...");

  // -------- Ethernet bring-up --------
  if (!ethernet_begin()) {
    Serial.println("Ethernet init FAILED");
  } else {
    Serial.print("Ethernet IP: ");
    Serial.println(ethernet_ip());
  }
}

void loop() {

  // ==================================================
  // SENSOR LOGIC (currently simple PIR-based)
  // ==================================================
  bool occupied = false;

  PIR_val = digitalRead(PIR);
  if (PIR_val == HIGH) {
    occupied = true;
  }

  // ==================================================
  // LED INDICATOR (non-blocking)
  // ==================================================
  if (occupied) {
    digitalWrite(red, HIGH);
    digitalWrite(green, LOW);
  } else {
    digitalWrite(red, LOW);
    digitalWrite(green, HIGH);
  }

  // ==================================================
  // JSON EXPORT OVER ETHERNET
  // ==================================================
  unsigned long now = millis();
  if (now - lastSendMs >= SEND_PERIOD_MS) {
    lastSendMs = now;

    if (!ethernet_ready()) {
      Serial.println("Ethernet not ready (no IP yet)");
      return;
    }

    StaticJsonDocument<256> doc;
    doc["occupied"] = occupied;
    doc["device"]   = "esp32-c3";
    doc["ip"]       = ethernet_ip();
    doc["ts_ms"]    = now;

Serial.print("POST occupancy -> ");
bool ok = post_json(ethernet_client(), SERVER_HOST, SERVER_PORT, SERVER_PATH, doc);
Serial.println(ok ? "OK" : "FAILED");

  }

  // ==================================================
  // Your ultrasonic / microwave logic can go back here
  // (kept commented for now)
  // ==================================================

  /*
  digitalWrite(trig_pin, HIGH);
  duration = pulseIn(echo_pin, HIGH);
  distance = (duration * 0.0343) / 2;

  if (distance < 500) {
    red_light(Tms, duty, red);
  } else {
    green_light(Tms, duty, green);
  }
  */
}
