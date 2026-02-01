#define BLYNK_TEMPLATE_ID "TMPLVf1aW3MQ"
#define BLYNK_TEMPLATE_NAME "Dinesh"
#define BLYNK_AUTH_TOKEN "n14QbwZKBavMR1b11unCc7i1QYUzMCSi"
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>	

char ssid[] = "Dinesh's 11R 5G";
char pass[] = "123456789";
#define MQ2_SENSOR_PIN 35
#define RAIN_SENSOR_PIN 34
#define GREEN_LED_PIN   14
#define RED_LED_PIN     25
#define WIFI_LED_PIN    2
#define DHT_PIN         4
#define FAN_RELAY_PIN   26 // Define the pin connected to the relay controlling the exhaust fan
#define VPIN_BUTTON_1 V1 
#define VPIN_BUTTON_2 V2
#define VPIN_BUTTON_3 V3
#define VPIN_BUTTON_4 V4
DHT dht(DHT_PIN, DHT11);
BlynkTimer timer;
int MQ2_SENSOR_Value = 0;
int RAIN_SENSOR_Value = 0;
float temperature = 0;
float humidity = 0;
bool isBlynkConnected = false;
void checkBlynkStatus() {
  isBlynkConnected = Blynk.connected();
  digitalWrite(WIFI_LED_PIN, isBlynkConnected ? HIGH : LOW);
}


void readSensors() {
  MQ2_SENSOR_Value = map(analogRead(MQ2_SENSOR_PIN), 0, 4095, 0, 100);
  RAIN_SENSOR_Value = digitalRead(RAIN_SENSOR_PIN);
  if (MQ2_SENSOR_Value > 50 || RAIN_SENSOR_Value == 0) {
    digitalWrite(GREEN_LED_PIN, LOW);
    digitalWrite(RED_LED_PIN, HIGH);
  } else {
    digitalWrite(GREEN_LED_PIN, HIGH);
    digitalWrite(RED_LED_PIN, LOW);
  }
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();
  // Control the exhaust fan
  if (MQ2_SENSOR_Value > 50) {
    digitalWrite(FAN_RELAY_PIN, LOW); // Turn on the exhaust fan
  } else {
    digitalWrite(FAN_RELAY_PIN, HIGH); // Turn off the exhaust fan
  }
}
void sendDataToBlynk() {  
  Blynk.virtualWrite(VPIN_BUTTON_1, MQ2_SENSOR_Value);
  Blynk.virtualWrite(VPIN_BUTTON_2, RAIN_SENSOR_Value == 0 ? "Water Detected!" : "No Water Detected.");
  Blynk.virtualWrite(VPIN_BUTTON_3, temperature);
  Blynk.virtualWrite(VPIN_BUTTON_4, humidity);


  if (MQ2_SENSOR_Value > 50) {
    Blynk.logEvent("gas", "Gas Detected!");
  }
  if (RAIN_SENSOR_Value == 0) {
    Blynk.logEvent("rain", "Water Detected!");
  }
}
void setup() {
  Serial.begin(9600);
  pinMode(MQ2_SENSOR_PIN, INPUT);
  pinMode(RAIN_SENSOR_PIN, INPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(WIFI_LED_PIN, OUTPUT);
  pinMode(FAN_RELAY_PIN, OUTPUT); // Set the pin mode for the exhaust fan relay
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(WIFI_LED_PIN, LOW);
  digitalWrite(FAN_RELAY_PIN, LOW); // Initially turn off the exhaust fan
  WiFi.begin(ssid, pass);
  Blynk.config(BLYNK_AUTH_TOKEN);
  dht.begin();
  timer.setInterval(2000L, checkBlynkStatus);
}



void loop() {
  Blynk.run();
  timer.run();
  readSensors();
  sendDataToBlynk();
}
