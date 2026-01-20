#pragma once
#include <Arduino.h>

bool ethernet_begin();
bool ethernet_ready();
String ethernet_ip();
Client& ethernet_client();
