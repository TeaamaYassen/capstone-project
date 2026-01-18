#include "json_post.h"
#include <Ethernet_Generic.h>

bool post_json(const char* host, uint16_t port, const char* path, const JsonDocument& doc) {
  EthernetClient client;
  if (!client.connect(host, port)) {
    Serial.println("POST connect failed");
    return false;
  }

  String body;
  serializeJson(doc, body);

  client.print(String("POST ") + path + " HTTP/1.1\r\n");
  client.print(String("Host: ") + host + "\r\n");
  client.print("Content-Type: application/json\r\n");
  client.print(String("Content-Length: ") + body.length() + "\r\n");
  client.print("Connection: close\r\n\r\n");
  client.print(body);

  client.stop();
  return true;
}
