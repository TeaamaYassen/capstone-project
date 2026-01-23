#pragma once
#include <Arduino.h>
#include <Client.h>   // for Client type

bool ethernet_begin();
bool ethernet_ready();
String ethernet_ip();
Client& ethernet_client();
