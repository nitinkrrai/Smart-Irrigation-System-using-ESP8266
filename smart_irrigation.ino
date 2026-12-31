#include <DHT.h>

// ==========================================
// Pin Definitions (NodeMCU ESP8266)
// ==========================================
#define RELAY_PIN 12           // D6 (GPIO12) - 5V Active-LOW relay IN (VCC -> VIN)
#define RAIN_SENSOR_PIN 5      // D1 (GPIO5)  - Digital rain sensor D0
#define DHTPIN 2               // D4 (GPIO2)  - DHT11 data (10K pull-up to 3.3V if bare)
#define LDR_PIN 14             // D5 (GPIO14) - Digital LDR node (10K divider to GND)
#define SOIL_MOISTURE_PIN A0   // A0          - Analog soil moisture sensor

#define LED_PIN LED_BUILTIN    // Active-LOW onboard status LED

// ==========================================
// Sensor & Control Configuration
// ==========================================
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

const int SOIL_DRY_THRESHOLD = 500;
const int SOIL_SAMPLES = 10;
const unsigned long LOOP_DELAY_MS = 3000;

void setPumpState(bool turnOn) {
  if (turnOn) {
    digitalWrite(LED_PIN, LOW);
    // Open-drain emulation: drive LOW only when activating the 5V coil
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, LOW);
  } else {
    digitalWrite(LED_PIN, HIGH);
    // High-impedance release prevents 3.3V/5V latch-up on active-LOW relays
    pinMode(RELAY_PIN, INPUT);
  }
}

int readSmoothedSoilMoisture() {
  long total = 0;
  for (int i = 0; i < SOIL_SAMPLES; i++) {
    total += analogRead(SOIL_MOISTURE_PIN);
    delay(10);
  }
  return static_cast<int>(total / SOIL_SAMPLES);
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(SOIL_MOISTURE_PIN, INPUT);
  pinMode(RAIN_SENSOR_PIN, INPUT_PULLUP);
  pinMode(LDR_PIN, INPUT);

  setPumpState(false);

  dht.begin();
  delay(2000);
  Serial.println("\n=== Smart Irrigation System Initialized ===");
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  int rainState = digitalRead(RAIN_SENSOR_PIN);
  int ldrState = digitalRead(LDR_PIN);
  int soilRaw = readSmoothedSoilMoisture();

  bool noRain = (rainState == HIGH);
  bool isNight = (ldrState == HIGH);
  bool soilDry = (soilRaw > SOIL_DRY_THRESHOLD);

  bool pumpOn = soilDry && noRain && isNight;
  setPumpState(pumpOn);

  Serial.println("----------------------------------------");
  if (!isnan(temperature) && !isnan(humidity)) {
    Serial.print("Temp: ");
    Serial.print(temperature);
    Serial.print(" C | Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");
  } else {
    Serial.println("DHT11: Read error");
  }

  Serial.print("Soil: ");
  Serial.print(soilRaw);
  Serial.println(soilDry ? " [DRY]" : " [WET]");

  Serial.print("Rain: ");
  Serial.print(rainState);
  Serial.println(noRain ? " [NO RAIN]" : " [RAINING]");

  Serial.print("LDR:  ");
  Serial.print(ldrState);
  Serial.println(isNight ? " [NIGHT]" : " [DAY]");

  Serial.print("Pump: ");
  Serial.println(pumpOn ? "ON" : "OFF");
  Serial.println("----------------------------------------\n");

  delay(LOOP_DELAY_MS);
}
