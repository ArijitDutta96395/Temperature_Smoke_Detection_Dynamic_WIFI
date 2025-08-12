#define BLYNK_TEMPLATE_ID "TMPL2Q-BQJVmG"
#define BLYNK_TEMPLATE_NAME "Smoke sensor"
#define BLYNK_AUTH_TOKEN "SvsgjMlY0yNSClq-YenSnhRf6jVjgcYN"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <WiFiManager.h> // WiFiManager library for dynamic WiFi connection

// DHT library for reading DHT11 sensor data
#include <DHT.h>

#define DHTPIN 4      // Pin where the DHT11 sensor is connected
#define DHTTYPE DHT11 // DHT 11 sensor type
DHT dht(DHTPIN, DHTTYPE); // Initialize the DHT sensor

char auth[] = BLYNK_AUTH_TOKEN;

BlynkTimer timer;

const int smokeA0 = 0; //GPIO 0
int sensorThres = 100;
int data;

// WiFiManager setup to handle dynamic Wi-Fi connection
WiFiManager wm;

void sendSensor() {
  Blynk.virtualWrite(V0, data); // Send smoke sensor data to Blynk app
  
  if (data > 300) {
    Blynk.logEvent("smoke_detected", "Smoke detected!");
  }
}

void sendDHTData() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  Blynk.virtualWrite(V1, temperature);  // Send temperature to Blynk
  Blynk.virtualWrite(V2, humidity);     // Send humidity to Blynk
}

void setup() {
  Serial.begin(115200);

  // WiFiManager, Local initialization. Once it's done, we don't need it anymore.
  wm.autoConnect("AutoConnectAP", "password"); // Start WiFiManager AP if no Wi-Fi credentials are saved
  
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Failed to connect to Wi-Fi");
    return;
  } else {
    Serial.println("Connected to Wi-Fi!");
  }

  Blynk.begin(auth, WiFi.SSID().c_str(), WiFi.psk().c_str());
  dht.begin(); // Initialize DHT sensor

  // Set up the timer for sending sensor data every 2.5 seconds
  timer.setInterval(2500L, sendSensor);  // MQ2 Sensor data
  timer.setInterval(10000L, sendDHTData); // DHT sensor data
}

void loop() {
  data = analogRead(smokeA0); // Read MQ2 sensor value
  Serial.println(data);
  
  Blynk.run();
  timer.run();
}