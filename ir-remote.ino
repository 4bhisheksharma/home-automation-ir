#include <IRremote.hpp>
#include <Preferences.h>

const int IR_PIN = 15;

// Relay pins
const int RELAY1_PIN = 4;   // First relay (original)
const int RELAY2_PIN = 2;   // Second relay (D2)

// ----------- RELAY 1 -----------
const uint32_t RELAY1_TOGGLE = 0xFF000F7;
const uint32_t RELAY1_ON     = 0x2FD00F7;
const uint32_t RELAY1_OFF    = 0xEF100F7;

// ----------- RELAY 2 -----------
const uint32_t RELAY2_TOGGLE = 0x9F600F7;
const uint32_t RELAY2_ON     = 0x00000000;
const uint32_t RELAY2_OFF    = 0x00000000;
// ----------------------------------------------------

bool relay1State = false;
bool relay2State = false;

Preferences preferences;

void setup() {
  Serial.begin(115200);
  Serial.println("Starting Dual Relay IR Control");

  preferences.begin("relay-state", false);

  // Load saved states
  relay1State = preferences.getBool("r1", false);
  relay2State = preferences.getBool("r2", false);

  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);

  digitalWrite(RELAY1_PIN, relay1State ? HIGH : LOW);
  digitalWrite(RELAY2_PIN, relay2State ? HIGH : LOW);

  Serial.println(relay1State ? "Relay1 ON" : "Relay1 OFF");
  Serial.println(relay2State ? "Relay2 ON" : "Relay2 OFF");

  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
  Serial.println("IR receiver started");
}

void loop() {
  if (IrReceiver.decode()) {
    uint32_t code = IrReceiver.decodedIRData.decodedRawData;

    //  prints every IR press
    Serial.print("Protocol: ");
    Serial.print(getProtocolString(IrReceiver.decodedIRData.protocol));
    Serial.print(" | Code: 0x");
    Serial.println(code, HEX);

    if (IrReceiver.decodedIRData.flags != IRDATA_FLAGS_IS_REPEAT) {
      handleIR(code);
    }

    IrReceiver.resume();
  }
  delay(50);
}

void handleIR(uint32_t code) {

  // -------- RELAY 1 logic --------
  if (code == RELAY1_TOGGLE) {
    relay1State = !relay1State;
    Serial.println("Relay1 TOGGLE");
  }
  else if (code == RELAY1_ON) {
    relay1State = true;
    Serial.println("Relay1 ON");
  }
  else if (code == RELAY1_OFF) {
    relay1State = false;
    Serial.println("Relay1 OFF");
  }

  // -------- RELAY 2 logic--------
  else if (code == RELAY2_TOGGLE) {
    relay2State = !relay2State;
    Serial.println("Relay2 TOGGLE");
  }
  else if (code == RELAY2_ON) {
    relay2State = true;
    Serial.println("Relay2 ON");
  }
  else if (code == RELAY2_OFF) {
    relay2State = false;
    Serial.println("Relay2 OFF");
  }

  else {
    Serial.println("Unknown button");
    return;
  }

  updateRelays();
}

void updateRelays() {
  digitalWrite(RELAY1_PIN, relay1State ? HIGH : LOW);
  digitalWrite(RELAY2_PIN, relay2State ? HIGH : LOW);

  // Save states
  preferences.putBool("r1", relay1State);
  preferences.putBool("r2", relay2State);
}