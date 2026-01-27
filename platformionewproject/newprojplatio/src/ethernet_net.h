#pragma once
#include <Arduino.h>
#include <Client.h>

bool ethernet_begin();
bool ethernet_ready();
String ethernet_ip();
Client& ethernet_client();

// Web server helpers
bool ethernet_web_begin();
void ethernet_web_poll();
