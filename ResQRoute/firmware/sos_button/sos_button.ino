/*
 * ResQRoute - SOS Button (PHONE VERSION)  |  ESP32 + 1 push button + 2 LEDs
 * ---------------------------------------------------------------
 * The phone dashboard does the voice recording, GPS and shows the hospital.
 * This ESP32 only:
 *   1. tells the server when the physical SOS button is pressed
 *   2. shows the result with LEDs
 *
 * LED meaning (red = GPIO25, green = GPIO26):
 *   IDLE        both off
 *   RECORDING   red steady          (phone is recording the voice note)
 *   PENDING     red slow blink      (SOS sent, waiting for a hospital)
 *   ACCEPTED    green steady        (hospital accepted - the phone shows its name)
 *   DECLINED    red fast blink      (every hospital declined)
 *   NOPHONE     red/green alternate (phone dashboard is not open / not connected)
 *   NOSERVER    both fast blink     (ESP32 cannot reach the server)
 *   Blue on-board LED = WiFi connected.
 *
 * Board: ESP32 Dev Module. No extra libraries needed (WiFi + HTTPClient come with the ESP32 core).
 * PROTOTYPE ONLY - not a certified medical/emergency device.
 */
#include <WiFi.h>
#include <HTTPClient.h>

// ====================== EDIT THESE ======================
const char* WIFI_SSID        = "YOUR_WIFI_NAME";
const char* WIFI_PASS        = "YOUR_WIFI_PASSWORD";
const char* SERVER_HOST      = "192.168.1.50";   // IP address of the PC running `npm start`
const uint16_t SERVER_PORT   = 5000;
const char* AMBULANCE_NUMBER = "AMB-DEMO-01";    // must be the same as the number on the phone dashboard
const char* DEVICE_KEY       = "";               // only if you set DEVICE_KEY in the server's .env
// ========================================================

#define PIN_BUTTON   27   // push button between GPIO27 and GND
#define PIN_RED      25   // red LED   (through 220 ohm resistor)
#define PIN_GREEN    26   // green LED (through 220 ohm resistor)
#define PIN_WIFI_LED  2   // on-board blue LED

String phase = "IDLE";
String hospital = "";
bool serverOk = true;
uint32_t lastPoll = 0;
bool lastBtn = HIGH;
uint32_t lastBtnChange = 0;

String baseUrl() { return String("http://") + SERVER_HOST + ":" + SERVER_PORT; }

void addKey(HTTPClient& http) { if (strlen(DEVICE_KEY)) http.addHeader("X-Device-Key", DEVICE_KEY); }

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  uint32_t t = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t < 15000) {
    digitalWrite(PIN_WIFI_LED, !digitalRead(PIN_WIFI_LED));
    delay(250);
  }
  digitalWrite(PIN_WIFI_LED, WiFi.status() == WL_CONNECTED);
}

bool sendPress() {                         // tell the server the button was pressed
  HTTPClient http;
  http.setTimeout(3000);
  http.begin(baseUrl() + "/api/device/press");
  http.addHeader("Content-Type", "application/json");
  addKey(http);
  int code = http.POST(String("{\"ambulanceNumber\":\"") + AMBULANCE_NUMBER + "\"}");
  http.end();
  return code == 200;
}

void pollStatus() {                        // ask the server what the LEDs should show
  HTTPClient http;
  http.setTimeout(3000);
  http.begin(baseUrl() + "/api/device/status?ambulanceNumber=" + AMBULANCE_NUMBER);
  addKey(http);
  int code = http.GET();
  if (code == 200) {
    String body = http.getString();        // line 1 = phase, line 2 = hospital name
    int nl = body.indexOf('\n');
    phase = (nl < 0 ? body : body.substring(0, nl));
    hospital = (nl < 0 ? "" : body.substring(nl + 1));
    phase.trim(); hospital.trim();
    serverOk = true;
  } else {
    serverOk = false;
  }
  http.end();
}

void blinkBoth(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(PIN_RED, HIGH); digitalWrite(PIN_GREEN, HIGH); delay(80);
    digitalWrite(PIN_RED, LOW);  digitalWrite(PIN_GREEN, LOW);  delay(80);
  }
}

void showLeds() {                          // non-blocking LED patterns
  uint32_t now = millis();
  bool red = false, green = false;
  if (!serverOk)                 { red = green = (now / 150) % 2; }
  else if (phase == "RECORDING") { red = true; }
  else if (phase == "PENDING")   { red = (now / 600) % 2; }
  else if (phase == "ACCEPTED")  { green = true; }
  else if (phase == "DECLINED")  { red = (now / 150) % 2; }
  else if (phase == "NOPHONE")   { bool a = (now / 800) % 2; red = a; green = !a; }
  digitalWrite(PIN_RED, red);
  digitalWrite(PIN_GREEN, green);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);       // button to GND: pressed = LOW (no resistor needed)
  pinMode(PIN_RED, OUTPUT); pinMode(PIN_GREEN, OUTPUT); pinMode(PIN_WIFI_LED, OUTPUT);
  blinkBoth(2);                            // power-on test: both LEDs flash twice
  connectWiFi();
  Serial.println(WiFi.localIP());
}

void loop() {
  connectWiFi();

  // --- button (debounced) ---
  bool b = digitalRead(PIN_BUTTON);
  if (b != lastBtn && millis() - lastBtnChange > 50) {
    lastBtnChange = millis();
    lastBtn = b;
    if (b == LOW) {                        // pressed
      digitalWrite(PIN_RED, HIGH); digitalWrite(PIN_GREEN, HIGH);   // instant feedback
      bool ok = sendPress();
      Serial.println(ok ? "SOS button -> server OK" : "SOS button -> server FAILED");
      if (!ok) { serverOk = false; blinkBoth(4); }
      lastPoll = 0;                        // refresh status right away
    }
  }

  // --- status every 1 second ---
  if (millis() - lastPoll > 1000) {
    lastPoll = millis();
    pollStatus();
  }

  showLeds();
}
