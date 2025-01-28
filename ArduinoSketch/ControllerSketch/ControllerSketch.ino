#include <Bluepad32.h>

// PIN CONNECTIONS
#define MOTOR_PIN1 15 // Motor 1 an Pin 15
#define MOTOR_PIN2 16 // Motor 2 an Pin 16
#define MOTOR_PIN3 13 // Motor 3 an Pin 13
#define MOTOR_PIN4 12 // Motor 4 an Pin 12

// PWM-Einstellungen
int pwmChannel1 = 0;
int pwmChannel2 = 1;
int pwmChannel3 = 2;
int pwmChannel4 = 3;
int pwmFrequency = 5000;
int pwmResolution = 8;

// Failsafe-Einstellungen
unsigned long lastUpdateTime = 0; // Zeitstempel der letzten Controller-Aktivität
const unsigned long failsafeTimeout = 20000; // Timeout für Failsafe in Millisekunden

ControllerPtr myControllers[BP32_MAX_GAMEPADS];

// Funktion, um die Motoren zu stoppen
void stopMotors() {
  ledcWrite(pwmChannel1, 0);
  ledcWrite(pwmChannel2, 0);
  ledcWrite(pwmChannel3, 0);
  ledcWrite(pwmChannel4, 0);
  Serial.println("Motors stopped");
}

// Funktion, die aufgerufen wird, wenn ein Controller verbunden wird
void onConnectedController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == nullptr) {
      myControllers[i] = ctl;
      Serial.println("Controller connected");
      break;
    }
  }
}

// Funktion, die aufgerufen wird, wenn ein Controller getrennt wird
void onDisconnectedController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == ctl) {
      myControllers[i] = nullptr;
      Serial.println("Controller disconnected");
      break;
    }
  }
  stopMotors(); // Stoppe die Motoren sofort bei Trennung
}

// Funktion zur Verarbeitung der Gamepad-Eingaben
void processGamepad(ControllerPtr ctl) {
  lastUpdateTime = millis(); // Aktualisiere den Zeitstempel

  // Lese den Wert der R2-Taste (Bremswert) und setze volle PWM-Skala (0–255)
  //int motorSpeed = ctl->brake() > 0 ? map(ctl->brake(), 0, 1023, 0, 255) : 0;
  int motorSpeed = (ctl->buttons() & 0x0080) ? 255 : 0;

  // Debug-Ausgabe für Motorsteuerung
  Serial.print("Motor speed set to: ");
  Serial.println(motorSpeed);

  // Setze die PWM für alle Motoren
  ledcWrite(pwmChannel1, motorSpeed);
  ledcWrite(pwmChannel2, motorSpeed);
  ledcWrite(pwmChannel3, motorSpeed);
  ledcWrite(pwmChannel4, motorSpeed);
}

void setup() {
  // Definiere die PWM-Kanäle
  ledcSetup(pwmChannel1, pwmFrequency, pwmResolution);
  ledcSetup(pwmChannel2, pwmFrequency, pwmResolution);
  ledcSetup(pwmChannel3, pwmFrequency, pwmResolution);
  ledcSetup(pwmChannel4, pwmFrequency, pwmResolution);

  // Verbinde PWM-Kanäle mit Pins
  ledcAttachPin(MOTOR_PIN1, pwmChannel1);
  ledcAttachPin(MOTOR_PIN2, pwmChannel2);
  ledcAttachPin(MOTOR_PIN3, pwmChannel3);
  ledcAttachPin(MOTOR_PIN4, pwmChannel4);

  Serial.begin(921600); // Serieller Monitor für Debugging
  Serial.println("Setup complete");

  // Bluepad32 initialisieren und Callbacks setzen
  BP32.setup(&onConnectedController, &onDisconnectedController);
  BP32.forgetBluetoothKeys(); // Lösche alte Verbindungen
}

void loop() {
  // Bluetooth-Daten aktualisieren
  if (BP32.update()) {
    for (auto ctl : myControllers) {
      if (ctl && ctl->isConnected()) {
        processGamepad(ctl);
      }
    }
  }

  // Überprüfe, ob der Failsafe-Timeout überschritten wurde
  if (millis() - lastUpdateTime > failsafeTimeout) {
    Serial.println("Failsafe triggered, stopping motors...");
    stopMotors(); // Stoppe Motoren, wenn keine Daten empfangen werden
  }

  delay(10); // Stabilisierung
}


/*
http://drazzy.com/package_drazzy.com_index.json
https://raw.githubusercontent.com/ricardoquesada/esp32-arduino-lib-builder/master/bluepad32_files/package_esp32_bluepad32_index.json
lamgsam gas geben ansonsten unerwünschtes verhalten der Rotoren
*/
