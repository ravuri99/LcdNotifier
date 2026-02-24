#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// -------- LCD --------
LiquidCrystal_I2C lcd(0x27, 16, 2);

// -------- WiFi --------
const char* ssid = "Nareshk";
const char* password = "Naresh1@$";

// -------- Web Server --------
ESP8266WebServer server(80);

// -------- Root Route --------
void handleRoot() {
  server.send(200, "text/plain", "ESP8266 LCD Server Running");
}

// -------- Message Route --------
void handleMessage() {
  if (server.hasArg("text")) {

    String message = server.arg("text");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("iPhone Alert:");

    lcd.setCursor(0, 1);
    lcd.print(message.substring(0, 16));
  }

  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(115200);

  // I2C pins (D6=SDA, D5=SCL)
  Wire.begin(D6, D5);

  lcd.init();
  lcd.backlight();
  lcd.print("Connecting...");

  // Connect WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    //cde
  }

  Serial.println("");
  Serial.println("WiFi Connected");
  Serial.println(WiFi.localIP());

  lcd.clear();
  lcd.print("IP:");
  lcd.setCursor(0, 1);
  lcd.print(WiFi.localIP());

  // Routes
  server.on("/", handleRoot);
  server.on("/msg", handleMessage);

  server.begin();
  Serial.println("Server Started");
}

void loop() {
  server.handleClient();
}