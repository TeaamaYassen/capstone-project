#include "json_post.h"

bool post_json(Client& client,
               const char* host,
               uint16_t port,
               const char* path,
               const JsonDocument& doc)
{
  String payload;
  serializeJson(doc, payload);

  if (!client.connect(host, port)) {
    return false;
  }

  client.print(String("POST ") + path + " HTTP/1.1\r\n");
  client.print(String("Host: ") + host + "\r\n");
  client.print("Content-Type: application/json\r\n");
  client.print(String("Content-Length: ") + payload.length() + "\r\n");
  client.print("Connection: close\r\n\r\n");
  client.print(payload);

  // optional: read response or just close
  client.stop();
  return true;
}
