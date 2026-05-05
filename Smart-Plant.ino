#include <DHT.h>

// -------- DHT --------
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// -------- Soil --------
#define SOIL_PIN 34

// -------- LED --------
#define LED_PIN 2

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(LED_PIN, OUTPUT);
}

void loop() {

  // -------- Read DHT --------
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  // -------- Read Soil --------
  int soilValue = analogRead(SOIL_PIN);

  // Convert to percentage (adjust later if needed)
  int soilPercent = map(soilValue, 4095, 1500, 0, 100);

  // -------- Display --------
  Serial.println("------ DATA ------");

  if (isnan(temp) || isnan(hum)) {
    Serial.println("DHT ERROR!");
  } else {
    Serial.print("Temp: ");
    Serial.print(temp);
    Serial.println(" °C");

    Serial.print("Humidity: ");
    Serial.print(hum);
    Serial.println(" %");
  }

  Serial.print("Soil: ");
  Serial.print(soilPercent);
  Serial.println(" %");

  // -------- LED Logic --------
  if (soilPercent < 30) {
    digitalWrite(LED_PIN, HIGH); // dry → LED ON
    Serial.println("Soil is DRY 🌵");
  } else {
    digitalWrite(LED_PIN, LOW);
    Serial.println("Soil is OK 🌿");
  }

  Serial.println("------------------\n");

  delay(2000);
}