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
