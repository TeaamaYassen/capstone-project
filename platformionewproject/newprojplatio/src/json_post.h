#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>
#include <Client.h>   

bool post_json(Client& client,
               const char* host,
               uint16_t port,
               const char* path,
               const JsonDocument& doc);