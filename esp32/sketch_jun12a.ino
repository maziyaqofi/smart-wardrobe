#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <time.h>

#define GREEN_LED 25
#define YELLOW_LED 26
#define RED_LED 27

#define WIFI_SSID "Langit Langit"
#define WIFI_PASSWORD "bismillahdulu"

#define API_KEY "AIzaSyAzOWIE4-5O_ruYuFIL9Zu7PuheDYWnuuA"
#define DATABASE_URL "https://smart-wardrobe-iot-default-rtdb.asia-southeast1.firebasedatabase.app/"

const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 7 * 3600;
const int daylightOffset_sec = 0;

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define DHTPIN 15
#define DHTTYPE DHT22

#define GREEN_LED 25
#define YELLOW_LED 26
#define RED_LED 27

DHT dht(DHTPIN, DHTTYPE);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

bool signupOK = false;

void setup() {
  Serial.begin(115200);

  dht.begin();

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(WHITE);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  Serial.println();
  Serial.println("WiFi Connected!");
  Serial.println(WiFi.localIP());

  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

  Serial.println("Syncing time...");
  struct tm timeinfo;

  while (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to obtain time");
    delay(1000);
  }

  Serial.println("Time synced!");

  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;

  if (Firebase.signUp(&config, &auth, "", "")) {
    Serial.println("Firebase signup OK");
    signupOK = true;
  } else {
    Serial.printf("Firebase signup failed: %s\n", config.signer.signupError.message.c_str());
  }

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

}

String getFormattedTime() {
  struct tm timeinfo;

  if (!getLocalTime(&timeinfo)) {
    return "Time Error";
  }

  char timeString[20];
  strftime(timeString, sizeof(timeString), "%d %b %H:%M", &timeinfo);

  return String(timeString);
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT22 gagal dibaca");
    delay(2000);
    return;
  }

  String status;
  String recommendation;

  if (temperature < 30 && humidity < 70) {
    status = "SAFE";
    recommendation = "Condition Good";

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, LOW);
  }
  else if (temperature > 35 || humidity > 80) {
    status = "DANGER";
    recommendation = "Risk Detected";

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, HIGH);
  }
  else {
    status = "WARNING";
    recommendation = "Monitor Condition";

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(RED_LED, LOW);
  }

  display.clearDisplay();
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println("SMART WARDROBE");

  display.setCursor(0, 16);
  display.print("Temp : ");
  display.print(temperature);
  display.println(" C");

  display.setCursor(0, 28);
  display.print("Hum  : ");
  display.print(humidity);
  display.println(" %");

  display.setCursor(0, 42);
  display.print("Status: ");
  display.println(status);

  display.setCursor(0, 56);
  display.print("Tips: ");
  display.println(recommendation);

  display.display();

  if (Firebase.ready() && signupOK) {
    Firebase.RTDB.setFloat(&fbdo, "/smartWardrobe/temperature", temperature);
    Firebase.RTDB.setFloat(&fbdo, "/smartWardrobe/humidity", humidity);
    Firebase.RTDB.setString(&fbdo, "/smartWardrobe/status", status);
    Firebase.RTDB.setString(&fbdo, "/smartWardrobe/recommendation", recommendation);

    FirebaseJson historyData;
    historyData.set("temperature", temperature);
    historyData.set("humidity", humidity);
    historyData.set("status", status);
    historyData.set("recommendation", recommendation);
    historyData.set("timestamp", getFormattedTime());

    if (Firebase.RTDB.pushJSON(&fbdo, "/history", &historyData)) {
      Serial.println("History saved");
    } else {
      Serial.print("History failed: ");
      Serial.println(fbdo.errorReason());
    }

    Serial.println("Data sent to Firebase");
  } else {
    Serial.println("Firebase not ready");
  }

  delay(3000);
}