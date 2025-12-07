// =========================================================
// FINAL DIALYZER CONTROLLER (FLUTTER CONNECTED - HC05)
// Supports: Rinse, Clean, Affusion, TBV (Volume Test)
// JSON PROTOCOL FOR FLUTTER APP
// =========================================================

#include "Arduino.h"
#include "HX711.h"
#include "valve_lights.h"

// Global scale object (required by your process headers)
HX711 scale;

// ---------------------------------------------------------
// VALVE PIN MAPPING FOR ARDUINO MEGA
// ---------------------------------------------------------
struct ValvePinMap {
  uint8_t pin;
  uint8_t valve;
};

const ValvePinMap valve_pin_map[] = {
  {53, 12}, {51, 9},  {49, 13}, {47, 2},  {45, 11}, {43, 10},
  {41, 17}, {39, 16}, {36, 14}, {37, 15}, {34, 19}, {32, 18},
  {31, 4},  {30, 99}, {29, 21}, {28, 1},  {27, 5},  {26, 6},
  {25, 20}, {24, 3},  {23, 8},  {22, 7}
};

const uint8_t TOTAL_VALVES = sizeof(valve_pin_map) / sizeof(ValvePinMap);

// ---------------------------------------------------------
// BLUETOOTH (HC-05) SETUP
// ---------------------------------------------------------
#define BT Serial1
const unsigned long BT_BAUD = 9600;

// ---------------------------------------------------------
// LOAD CELL CONFIG
// ---------------------------------------------------------
const int LOADCELL_DOUT_PIN = 3;
const int LOADCELL_SCK_PIN  = 2;
float calibration_factor = -7050;

// ---------------------------------------------------------
bool system_initialized = false;
bool process_running = false;
String current_process = "";

// ---------------------------------------------------------
// REQUIRED FUNCTION DECLARATIONS FOR HEADER FILES
// ---------------------------------------------------------
void openValves(int valves[], int count);
void closeAllValves();
void tareScale();
float getCurrentWeight();

// ---------------------------------------------------------
// INCLUDE PROCESS FILES
// ---------------------------------------------------------
#include "affusion_process.h"
#include "cleaning_process.h"
#include "rinse_process.h"
#include "volume_test_process.h"

// =========================================================
// JSON SENDERS (Flutter-friendly)
// =========================================================

void sendBTStatus(const String &msg) {
  BT.print("{\"type\":\"status\",\"message\":\"");
  BT.print(msg);
  BT.println("\"}");
}

void sendBTError(const String &msg) {
  BT.print("{\"type\":\"error\",\"message\":\"");
  BT.print(msg);
  BT.println("\"}");
}

void sendBTWeight(float w) {
  BT.print("{\"type\":\"weight\",\"value\":");
  BT.print(w, 1);
  BT.println("}");
}

void sendBTProcessUpdate(const String &name, const String &stage, int progress) {
  BT.print("{\"type\":\"process\",\"name\":\"");
  BT.print(name);
  BT.print("\",\"stage\":\"");
  BT.print(stage);
  BT.print("\",\"progress\":");
  BT.print(progress);
  BT.println("}");
}

// =========================================================
// VALVE CONTROL FUNCTIONS
// =========================================================

int getValvePin(uint8_t valve) {
  for (uint8_t i = 0; i < TOTAL_VALVES; i++) {
    if (valve_pin_map[i].valve == valve) {
      return valve_pin_map[i].pin;
    }
  }
  return -1;
}

void initValvePins() {
  for (uint8_t i = 0; i < TOTAL_VALVES; i++) {
    pinMode(valve_pin_map[i].pin, OUTPUT);
    digitalWrite(valve_pin_map[i].pin, LOW);
  }
}

void openValves(int valves[], int count) {
  for (int i = 0; i < count; i++) {
    int vp = getValvePin(valves[i]);
    if (vp >= 0) {
      digitalWrite(vp, HIGH);
      turnOnValveLight(valves[i]);
    }
  }
}

void closeAllValves() {
  for (uint8_t i = 0; i < TOTAL_VALVES; i++) {
    digitalWrite(valve_pin_map[i].pin, LOW);
  }
  turnOffAllLights();
}

// =========================================================
// LOAD CELL FUNCTIONS
// =========================================================

float getCurrentWeight() {
  if (!scale.is_ready()) return 0;
  scale.set_scale(calibration_factor);
  return scale.get_units(5);
}

void tareScale() {
  scale.tare();
  delay(1000);
  sendBTWeight(0);
  sendBTStatus("Tare Complete");
}

// =========================================================
// PROCESS WRAPPERS (for Flutter commands)
// =========================================================

void executeRinseProcessWithWeightCheck() {
  if (!system_initialized) return sendBTError("Init required");

  process_running = true;
  sendBTProcessUpdate("Rinse", "Starting", 0);
  executeRinseProcess();
  sendBTProcessUpdate("Rinse", "Complete", 100);

  process_running = false;
}

void executeCleaningProcessWithWeightCheck() {
  if (!system_initialized) return sendBTError("Init required");

  process_running = true;
  sendBTProcessUpdate("Clean", "Starting", 0);
  executeCleaningProcess();
  sendBTProcessUpdate("Clean", "Complete", 100);

  process_running = false;
}

void executeAffusionProcessWithWeightCheck() {
  if (!system_initialized) return sendBTError("Init required");

  process_running = true;
  sendBTProcessUpdate("Affusion", "Starting", 0);
  executeAffusionProcess();
  sendBTProcessUpdate("Affusion", "Complete", 100);

  process_running = false;
}

void executeVolumeTestProcessWithWeightCheck() {
  if (!system_initialized) return sendBTError("Init required");

  process_running = true;
  sendBTProcessUpdate("TBV", "Starting", 0);
  executeVolumeTestProcess();
  sendBTProcessUpdate("TBV", "Complete", 100);

  process_running = false;
}

// =========================================================
// COMMAND HANDLER
// (Flutter → Arduino)
// =========================================================

bool readLine(Stream &s, String &buffer) {
  while (s.available()) {
    char c = s.read();
    if (c == '\r') continue;
    if (c == '\n') return true;
    buffer += c;
  }
  return false;
}

void handleCommand(String cmd) {
  cmd.trim();
  cmd.toLowerCase();

  if (cmd == "init") {
    tareScale();
    system_initialized = true;
    sendBTStatus("System Ready");
  }
  else if (cmd == "rinse")  executeRinseProcessWithWeightCheck();
  else if (cmd == "clean")  executeCleaningProcessWithWeightCheck();
  else if (cmd == "affusion") executeAffusionProcessWithWeightCheck();
  else if (cmd == "test")   executeVolumeTestProcessWithWeightCheck();
  else if (cmd == "stop") {
    process_running = false;
    closeAllValves();
    sendBTStatus("Stopped");
  }
  else if (cmd == "weight") sendBTWeight(getCurrentWeight());
  else if (cmd == "tare")   tareScale();
  else sendBTError("Unknown cmd");
}

// =========================================================
// SETUP
// =========================================================

void setup() {
  Serial.begin(115200);
  BT.begin(BT_BAUD);

  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  scale.set_scale(calibration_factor);
  scale.tare();

  initializeLights();
  initValvePins();

  sendBTStatus("Dialyzer Booted");
}

// =========================================================
// MAIN LOOP
// =========================================================

void loop() {
  static String s1, s2;

  if (readLine(Serial, s1)) { handleCommand(s1); s1 = ""; }
  if (readLine(BT, s2))     { handleCommand(s2); s2 = ""; }

  static unsigned long last = 0;
  if (process_running && millis() - last > 2000) {
    sendBTWeight(getCurrentWeight());
    last = millis();
  }
}
