#pragma once
#include <ArduinoJson.h>

bool post_json(const char* host, uint16_t port, const char* path, const JsonDocument& doc);
