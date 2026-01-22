#include <WiFiS3.h>
#include <ThingSpeak.h>
#include <DHT.h>

// ---------- WiFi Credentials ----------
const char* ssid = "John";
const char* password = "12345678";

// ---------- ThingSpeak Settings ----------
unsigned long channelID = 3231570;
const char* writeAPIKey = "3FHP0DGEYISO7TXM";

// ---------- Pins & Sensors ----------
#define DHT_PIN 2
#define DHT_TYPE DHT11
const int MQ2Pin = A0;
const int BuzzerPin = 8; // ADDED: Buzzer on Pin 8

DHT dht(DHT_PIN, DHT_TYPE);

// ---------- WiFi & Client ----------
WiFiClient client;
int status = WL_IDLE_STATUS;
const int MAX_WIFI_ATTEMPTS = 10;

void setup() {
  Serial.begin(9600);
  while (!Serial);

  Serial.println("\n--- Arduino UNO R4 WiFi: Smart Fire Alert ---");

  dht.begin();
  pinMode(MQ2Pin, INPUT);
  pinMode(BuzzerPin, OUTPUT); // ADDED: Set buzzer as output

  connectToWiFi();
  ThingSpeak.begin(client);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectToWiFi();
  }

  // Read sensors
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  float gas = analogRead(MQ2Pin);

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
    delay(5000);
    return;
  }

  // ADDED: Calculate Risk Score using your coefficients
  // Formula: (w2 * temp) + (w4 * hum) + (w1 * gas) + intercept
  float risk_score = (-0.0476 * temperature) + (0.0139 * humidity) + (0.0155 * gas) - 1.3413;

  // Ensure score stays within logical bounds (0-10) for display
  if (risk_score < 0) risk_score = 0;
  if (risk_score > 10) risk_score = 10;

  // ADDED: Buzzer Logic (Trigger only if risk > 8)
  if (risk_score > 6) {
    tone(BuzzerPin, 1000); // Send 1KHz sound signal
  } else {
    noTone(BuzzerPin);     // Silence otherwise
  }

  // Print Data
  Serial.print("Temp: "); Serial.print(temperature);
  Serial.print(" C | Hum: "); Serial.print(humidity);
  Serial.print(" % | Gas: "); Serial.print(gas);
  Serial.print(" | RISK SCORE: "); Serial.println(risk_score); // ADDED

  // Send to ThingSpeak
  ThingSpeak.setField(1, temperature);
  ThingSpeak.setField(2, humidity);
  ThingSpeak.setField(3, gas);
  ThingSpeak.setField(4, risk_score); // ADDED: Send risk score to cloud

  int httpCode = ThingSpeak.writeFields(channelID, writeAPIKey);

  if (httpCode == 200) {
    Serial.println("Data sent successfully!");
  } else {
    Serial.print("Error pushing data. HTTP code: "); Serial.println(httpCode);
  }

  delay(15000); // ThingSpeak 15s limit
}

void connectToWiFi() {
  int attempts = 0;
  Serial.print("Connecting to WiFi: "); Serial.println(ssid);
  while (WiFi.status() != WL_CONNECTED && attempts < MAX_WIFI_ATTEMPTS) {
    WiFi.begin(ssid, password);
    delay(3000);
    Serial.print(".");
    attempts++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected!");
  } else {
    Serial.println("\nFailed to connect.");
  }
}