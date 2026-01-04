#include "thingProperties.h"

// Pins
#define PIR_PIN 2
#define SMOKE_PIN 3
#define BUZZER_PIN 4

void setup() {
  Serial.begin(115200);
  delay(1500);

  pinMode(PIR_PIN, INPUT);
  pinMode(SMOKE_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);

  Serial.println("✅ Setup complete, waiting for events...");
}

void loop() {
  ArduinoCloud.update();

  // Read sensors
  bool motion = digitalRead(PIR_PIN);
  bool smoke = digitalRead(SMOKE_PIN);

  // Update cloud variables
  intruderAlert = motion;
  smokeAlert = smoke;

  // Logic:
  // If dashboard switch = OFF → buzzer must stay OFF
  if (!alarmControl) {
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("🔕 Buzzer OFF (dashboard override)");
  } 
  else {
    // Dashboard = ON → allow sensors to control buzzer
    if (motion || smoke) {
      digitalWrite(BUZZER_PIN, HIGH);
      Serial.println("🔔 Buzzer ON (motion/smoke detected)");
    } else {
      digitalWrite(BUZZER_PIN, LOW);
      Serial.println("🔕 Buzzer OFF (no danger)");
    }
  }

  delay(200);
}

// Callback: runs when dashboard switch changes
void onAlarmControlChange() {
  Serial.print("Alarm control set to: ");
  Serial.println(alarmControl ? "ON (sensors active)" : "OFF (override, muted)");
}
