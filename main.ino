/*
  iot-energy-meter - v1 firmware scaffold
  ESP32 + PZEM-004T: read voltage, current, power and energy,
  and serve a simple auto-refreshing web dashboard on local Wi-Fi.

  SAFETY WARNING: The PZEM-004T connects to MAINS voltage, which can
  kill. This sketch is a learning scaffold, not a certified meter.
  Never wire mains circuits unless trained and supervised. Keep mains
  and low-voltage sides isolated, use an enclosure and fuse, and never
  touch the circuit while energized. Illustration only.

  Libraries (install via Arduino Library Manager):
    - PZEM004Tv30
    - Adafruit SSD1306 + Adafruit GFX (optional OLED)
*/

#include <WiFi.h>
#include <WebServer.h>
#include <PZEM004Tv30.h>

// ---- User settings -------------------------------------------------------
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// PZEM-004T on Serial2: RX = GPIO16, TX = GPIO17 (low-voltage side only)
#define PZEM_RX_PIN 16
#define PZEM_TX_PIN 17

PZEM004Tv30 pzem(Serial2, PZEM_RX_PIN, PZEM_TX_PIN);
WebServer server(80);

// Latest readings, updated in loop()
float voltage = 0, current = 0, power = 0, energy = 0;
float frequency = 0, powerFactor = 0;
bool meterOk = false;

String dashboardHtml() {
  String page = "<!DOCTYPE html><html><head><meta charset='utf-8'>";
  page += "<meta http-equiv='refresh' content='3'>";
  page += "<title>IoT Energy Meter</title></head><body>";
  page += "<h1>IoT Energy Meter</h1>";
  if (!meterOk) {
    page += "<p>No reading from PZEM-004T yet. Check wiring (safely!).</p>";
  } else {
    page += "<p>Voltage: <b>" + String(voltage, 1) + " V</b></p>";
    page += "<p>Current: <b>" + String(current, 3) + " A</b></p>";
    page += "<p>Power: <b>" + String(power, 1) + " W</b></p>";
    page += "<p>Energy: <b>" + String(energy, 3) + " kWh</b></p>";
    page += "<p>Frequency: " + String(frequency, 1) + " Hz</p>";
    page += "<p>Power factor: " + String(powerFactor, 2) + "</p>";
  }
  page += "</body></html>";
  return page;
}

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Dashboard at http://");
  Serial.println(WiFi.localIP());

  server.on("/", []() { server.send(200, "text/html", dashboardHtml()); });
  server.begin();
}

void loop() {
  server.handleClient();

  // Poll the meter about every 2 seconds
  static unsigned long lastRead = 0;
  if (millis() - lastRead >= 2000) {
    lastRead = millis();
    float v = pzem.voltage();
    if (!isnan(v)) {
      meterOk = true;
      voltage = v;
      current = pzem.current();
      power = pzem.power();
      energy = pzem.energy();
      frequency = pzem.frequency();
      powerFactor = pzem.pf();
      Serial.printf("%.1f V  %.3f A  %.1f W  %.3f kWh\n",
                    voltage, current, power, energy);
    } else {
      meterOk = false;
      Serial.println("PZEM-004T read failed");
    }
  }
}
