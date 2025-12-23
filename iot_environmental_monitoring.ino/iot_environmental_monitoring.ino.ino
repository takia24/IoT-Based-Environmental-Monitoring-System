
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>

#define DHTPIN 4
#define DHTTYPE DHT22
#define MQ135_PIN 34
#define CO_SENSOR_PIN 35
#define BUZZER_PIN 15

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

DHT dht(DHTPIN, DHTTYPE);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 initialization failed");
    while (true);
  }

  display.clearDisplay();
  Serial.println("IoT Environmental Monitoring System Started");
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int airQualityRaw = analogRead(MQ135_PIN);
  int coSensorRaw = analogRead(CO_SENSOR_PIN);

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT sensor read failed");
    delay(2000);
    return;
  }

  int airQuality = map(airQualityRaw, 0, 4095, 0, 500);
  airQuality = constrain(airQuality, 0, 500);

  if (airQuality > 300) {
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);

  display.print("Temp: "); display.print(temperature); display.println(" C");
  display.print("Humidity: "); display.print(humidity); display.println(" %");
  display.print("Air Quality: "); display.println(airQuality);
  display.print("CO Sensor: "); display.println(coSensorRaw);
  display.display();

  Serial.print("Temp: "); Serial.print(temperature);
  Serial.print(" Humidity: "); Serial.print(humidity);
  Serial.print(" AirQ: "); Serial.print(airQuality);
  Serial.print(" CO: "); Serial.println(coSensorRaw);

  delay(2000);
}
