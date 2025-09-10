#include <ESP8266WiFi.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <Servo.h> // Include the Servo library

const char* ssid = "HARI";
const char* password = "hari$008";

WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 19800, 60000); // IST = UTC +5:30

const int buzzerPin = D5;
const int buttonPin = D6;
const int ledPin = D7;
const int servoPin = D3; // Connect servo signal pin to D8

bool alarmActive = false;
bool alarmDismissed = false;
int lastAlarmDay = -1;

Servo medicineServo;

void setup() {
  Serial.begin(115200);
  pinMode(buzzerPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);

  digitalWrite(buzzerPin, LOW);
  digitalWrite(ledPin, LOW);

  medicineServo.attach(servoPin); // Attach servo
  medicineServo.write(0); // Initial position (box closed)

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  timeClient.begin();
  Serial.println("\n📟 Medicine Reminder System Initialized.");
}

void loop() {
  timeClient.update();

  int hour = timeClient.getHours();
  int minute = timeClient.getMinutes();
  int currentDay = timeClient.getEpochTime() / 86400;

  // Reset alarm for the new day
  if (currentDay != lastAlarmDay) {
    alarmDismissed = false;
    lastAlarmDay = currentDay;
  }

  // Trigger alarm at 08:50 PM
  if (hour == 14 && minute == 17 && !alarmActive && !alarmDismissed) {
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(ledPin, HIGH);
    alarmActive = true;
    Serial.println("💊 ⏰ Time to take your medicine!");
    Serial.println("🔔 Beep! Beep! Beep!");
  }

  // Stop alarm and open box on button press
  if (digitalRead(buttonPin) == LOW && alarmActive) {
    digitalWrite(buzzerPin, LOW);
    digitalWrite(ledPin, LOW);
    alarmActive = false;
    alarmDismissed = true;

    Serial.println("🛑 Alarm stopped. Stay healthy!");
    Serial.println("📦 Opening medicine box...");

    medicineServo.write(90); // Open box
    delay(3000); // Wait 3 seconds (you can change this)
    medicineServo.write(0); // Close box

    delay(1000); // debounce
  }

  delay(1000);
}
