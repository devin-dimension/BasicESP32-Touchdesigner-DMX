#include <WiFi.h>
#include <WiFiUDP.h>

const char* ssid     = "addyourwifinamehere";
const char* password = "thisisyourwifipassword";
const char* tdIP     = "thisistheIPofyourcomputerrunningtouchdesigner";
const int   tdPort   = 9000;

const int btn1Pin = 25;
const int btn2Pin = 26;
const int btn3Pin = 27;

WiFiUDP udp;

int btn1State, btn2State, btn3State;
int last1 = -1, last2 = -1, last3 = -1;

void sendOSC(const char* address, float value) {
  char packet[32];
  memset(packet, 0, 32);

  // Address — must be padded to multiple of 4 bytes
  int addrLen = strlen(address);
  memcpy(packet, address, addrLen);
  int addrPad = 4 - (addrLen % 4);
  // Type tag
  int tagIndex = addrLen + addrPad;
  packet[tagIndex]     = ',';
  packet[tagIndex + 1] = 'f';
  // Float value big endian
  int valIndex = tagIndex + 4;
  union { float f; uint8_t b[4]; } u;
  u.f = value;
  packet[valIndex]     = u.b[3];
  packet[valIndex + 1] = u.b[2];
  packet[valIndex + 2] = u.b[1];
  packet[valIndex + 3] = u.b[0];

  udp.beginPacket(tdIP, tdPort);
  udp.write((uint8_t*)packet, valIndex + 4);
  udp.endPacket();
}

void setup() {
  Serial.begin(115200);

  pinMode(btn1Pin, INPUT_PULLUP);
  pinMode(btn2Pin, INPUT_PULLUP);
  pinMode(btn3Pin, INPUT_PULLUP);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP: ");
  Serial.println(WiFi.localIP());

  udp.begin(9001);
}

void loop() {
  // INPUT_PULLUP inverts logic — pressed = 0, so we flip it
  btn1State = !digitalRead(btn1Pin);
  btn2State = !digitalRead(btn2Pin);
  btn3State = !digitalRead(btn3Pin);

  if (btn1State != last1) {
    sendOSC("/btn/1", (float)btn1State);
    last1 = btn1State;
    Serial.print("Button 1: "); Serial.println(btn1State);
  }
  if (btn2State != last2) {
    sendOSC("/btn/2", (float)btn2State);
    last2 = btn2State;
    Serial.print("Button 2: "); Serial.println(btn2State);
  }
  if (btn3State != last3) {
    sendOSC("/btn/3", (float)btn3State);
    last3 = btn3State;
    Serial.print("Button 3: "); Serial.println(btn3State);
  }

  delay(10);
}