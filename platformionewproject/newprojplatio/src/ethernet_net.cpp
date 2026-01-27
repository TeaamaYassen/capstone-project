#include "ethernet_net.h"
#include <SPI.h>
#include <Ethernet_Generic.h>

// --- SET THESE TO YOUR WIRING ---
static const int PIN_SCK  = 8;
static const int PIN_MISO = 1;
static const int PIN_MOSI = 10;
static const int PIN_CS   = 7;

static EthernetClient ethClient;
static byte mac[] = { 0x02, 0x32, 0xC3, 0x00, 0x00, 0x01 };

// --- WRAPPER: makes EthernetServer non-abstract on ESP32 ---
class FixedEthernetServer : public EthernetServer {
public:
  using EthernetServer::EthernetServer;     // inherit constructors
  void begin(uint16_t port = 0) override {  // implement required pure virtual
    (void)port;
    EthernetServer::begin();                // call Ethernet_Generic's begin()
  }
};

static FixedEthernetServer server(80);

bool ethernet_begin() {
  SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_CS);
  Ethernet.init(PIN_CS);

  Serial.println("Ethernet DHCP...");
  if (Ethernet.begin(mac) == 0) {
    Serial.println("DHCP failed");
    return false;
  }

  Serial.print("IP: ");
  Serial.println(Ethernet.localIP());
  return true;
}

bool ethernet_ready() {
  IPAddress ip = Ethernet.localIP();
  return ip[0] != 0;
}

String ethernet_ip() {
  return Ethernet.localIP().toString();
}

Client& ethernet_client() {
  return ethClient;
}

// -----------------------------
// Method 4: HTTP server
// -----------------------------
bool ethernet_web_begin() {
  server.begin(80); // now valid
  Serial.println("Web server started on port 80");
  return true;
}

static void drain_http_headers(EthernetClient& client) {
  unsigned long start = millis();
  int state = 0; // detects \r\n\r\n

  while (client.connected() && (millis() - start) < 1200) {
    while (client.available()) {
      char c = client.read();
      if (state == 0 && c == '\r') state = 1;
      else if (state == 1 && c == '\n') state = 2;
      else if (state == 2 && c == '\r') state = 3;
      else if (state == 3 && c == '\n') return;
      else state = 0;
    }
  }
}

void ethernet_web_poll() {
  EthernetClient client = server.available();
  if (!client) return;

  Serial.println("HTTP client connected");
  drain_http_headers(client);

  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/plain");
  client.println("Connection: close");
  client.println();
  client.println("ESP32 Ethernet is alive.");
  client.print("IP: ");
  client.println(Ethernet.localIP());

  delay(2);
  client.stop();
  Serial.println("HTTP client disconnected");
}
