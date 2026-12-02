// Tarik Ibrir
// ESP32-C6: read the LM35 (through the op-amp + divider) using the raw ADC,
// print it in the Serial Monitor, and show it on a web page.
// Board setup: Tools -> USB CDC On Boot -> Enabled (so Serial Monitor works over USB-C)

#include <WiFi.h>
#include <WebServer.h>
#include "secrets.h"   // holds WIFI_SSID and WIFI_PASS (not uploaded, see secrets_example.h)

// ---- Circuit and ADC constants ----
const int   PIN_LM35       = 1;       // GPIO1 (ADC1, keeps working while Wi-Fi is on)
const float GAIN           = 3.72;    // op-amp gain (adjust to the measured value of your resistors)
const float DIVIDER        = 2.0;     // the 2 equal resistors halve the voltage
const float ADC_VREF_V     = 3.1;     // ADC full-scale voltage (V)
const float ADC_RESOLUTION = 4096.0;  // 12-bit ADC: 2^12 steps

WebServer server(80);                 // a small web server on port 80

float latestTempC = 0;                // newest temperature, shared with the web page
unsigned long lastReadTime = 0;       // remembers when we last measured

// Reads the ADC 10 times, averages, and undoes the divider + gain.
// Also prints the details in the Serial Monitor.
float readTemperatureC() {
  float sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(PIN_LM35);                 // raw ADC number, 0 to 4095
    delay(5);
  }
  float avgAdc      = sum / 10.0;                              // average out the noise
  float pinVolts    = avgAdc * (ADC_VREF_V / ADC_RESOLUTION);  // number -> volts at the pin
  float sensorVolts = pinVolts * DIVIDER / GAIN;               // undo divider and gain
  float tempC       = sensorVolts / 0.01;                      // LM35: 10 mV per degree C
  float tempF       = tempC * 9.0 / 5.0 + 32.0;                // convert to Fahrenheit

  Serial.print("ADC: ");
  Serial.print(avgAdc, 1);
  Serial.print("  |  Pin voltage: ");
  Serial.print(pinVolts, 3);
  Serial.print(" V  |  Temperature: ");
  Serial.print(tempC, 1);
  Serial.print(" C  ~  ");
  Serial.print(tempF, 1);
  Serial.println(" F");

  return tempC;
}

// The web page. It asks the ESP32 for a new reading every 2 seconds,
// so the page updates by itself without reloading.
const char* PAGE = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>ESP32 Temperature</title>
  <style>
    body { font-family: sans-serif; text-align: center; background: #f0f4f8; margin-top: 15vh; }
    .card { display: inline-block; background: white; padding: 30px 50px;
            border-radius: 16px; box-shadow: 0 4px 12px rgba(0,0,0,0.15); }
    #c { font-size: 3.5rem; margin: 0; }
    #f { font-size: 1.5rem; color: #666; margin: 8px 0 0; }
  </style>
</head>
<body>
  <div class="card">
    <h2>Room temperature</h2>
    <p id="c">--</p>
    <p id="f">--</p>
  </div>
  <script>
    async function update() {
      try {
        const r = await fetch('/temp');
        const d = await r.json();
        document.getElementById('c').textContent = d.c.toFixed(1) + ' \u00B0C';
        document.getElementById('f').textContent = d.f.toFixed(1) + ' \u00B0F';
      } catch (e) {
        document.getElementById('c').textContent = 'No connection';
      }
    }
    update();
    setInterval(update, 2000);
  </script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", PAGE);
}

// Sends the newest stored temperature to the browser as JSON
void handleTemp() {
  float f = latestTempC * 9.0 / 5.0 + 32.0;
  String json = "{\"c\":" + String(latestTempC, 1) + ",\"f\":" + String(f, 1) + "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  delay(100);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! Open this address in your browser: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/temp", handleTemp);
  server.begin();

  latestTempC = readTemperatureC();  // first reading so the page isn't empty
}

void loop() {
  server.handleClient();             // answer any browser that asks

  // Take a new measurement every 2 seconds (without freezing the web server)
  if (millis() - lastReadTime >= 2000) {
    lastReadTime = millis();
    latestTempC = readTemperatureC();  // measures, prints to Serial, stores the result
  }
}
