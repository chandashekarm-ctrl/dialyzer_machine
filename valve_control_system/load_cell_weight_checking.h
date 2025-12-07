// Load cell tank weight calculation system
#ifndef LOAD_CELL_TANK_CALCULATION_H
#define LOAD_CELL_TANK_CALCULATION_H

#include "Arduino.h"
#include "HX711.h"

// Tank specifications
const float EMPTY_TANK_WEIGHT = 2500.0;  // Empty tank weight in grams (adjust to your tank)
const float MAX_TANK_CAPACITY = 2000.0;  // Maximum fluid capacity in grams
const float LOAD_CELL_CAPACITY = 10000.0; // Load cell maximum capacity in grams

// System state
float system_tare_offset = 0.0;
bool tank_calibrated = false;

extern HX711 scale;

// Get raw load cell reading (total weight on scale)
float getRawLoadCellWeight() {
  if (!scale.is_ready()) {
    Serial.println("Load cell not ready");
    return 0.0;
  }
  
  return scale.get_units(3); // Average of 3 readings
}

// Get fluid weight only (subtracts tank weight)
float getFluidWeight() {
  float total_weight = getRawLoadCellWeight();
  float fluid_weight = total_weight - system_tare_offset;
  
  // Sanity check
  if (fluid_weight < -10.0) {
    Serial.println("Warning: Negative fluid weight detected");
    return 0.0;
  }
  
  if (fluid_weight > MAX_TANK_CAPACITY) {
    Serial.println("Warning: Fluid weight exceeds tank capacity");
    return MAX_TANK_CAPACITY;
  }
  
  return fluid_weight;
}

// Calibrate system with empty tank
void calibrateEmptyTank() {
  Serial.println("=== TANK CALIBRATION ===");
  Serial.println("Ensure tank is completely empty");
  Serial.println("Press any key when ready...");
  
  while (!Serial.available()) {
    delay(100);
  }
  while (Serial.available()) Serial.read(); // Clear buffer
  
  Serial.println("Measuring empty tank weight...");
  delay(2000);
  
  // Take multiple readings for accuracy
  float readings[10];
  for (int i = 0; i < 10; i++) {
    readings[i] = getRawLoadCellWeight();
    delay(500);
    Serial.print("Reading ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(readings[i], 2);
    Serial.println("g");
  }
  
  // Calculate average
  float total = 0;
  for (int i = 0; i < 10; i++) {
    total += readings[i];
  }
  float average = total / 10.0;
  
  // Calculate standard deviation
  float variance = 0;
  for (int i = 0; i < 10; i++) {
    float diff = readings[i] - average;
    variance += diff * diff;
  }
  float std_dev = sqrt(variance / 10.0);
  
  Serial.print("Empty tank weight: ");
  Serial.print(average, 2);
  Serial.print("g ± ");
  Serial.print(std_dev, 2);
  Serial.println("g");
  
  if (std_dev > 5.0) {
    Serial.println("Warning: High variation in readings");
    Serial.println("Check load cell stability and connections");
  }
  
  // Set system tare offset
  system_tare_offset = average;
  tank_calibrated = true;
  
  Serial.println("Tank calibration complete");
  Serial.println("System will now report fluid weight only");
  Serial.println("==============================");
}

// Verify calibration with known fluid weight
void verifyCalibrationWithKnownWeight(float known_fluid_weight) {
  Serial.println("=== CALIBRATION VERIFICATION ===");
  Serial.print("Add exactly ");
  Serial.print(known_fluid_weight, 2);
  Serial.println("g of water to tank");
  Serial.println("Press any key when ready...");
  
  while (!Serial.available()) {
    delay(100);
  }
  while (Serial.available()) Serial.read();
  
  delay(2000);
  float measured_fluid = getFluidWeight();
  float error = measured_fluid - known_fluid_weight;
  float error_percent = (error / known_fluid_weight) * 100.0;
  
  Serial.print("Expected: ");
  Serial.print(known_fluid_weight, 2);
  Serial.println("g");
  Serial.print("Measured: ");
  Serial.print(measured_fluid, 2);
  Serial.println("g");
  Serial.print("Error: ");
  Serial.print(error, 2);
  Serial.print("g (");
  Serial.print(error_percent, 1);
  Serial.println("%)");
  
  if (abs(error) < 10.0) {
    Serial.println("✅ Calibration verified - system accurate");
  } else if (abs(error) < 50.0) {
    Serial.println("⚠️ Moderate error - consider recalibration");
  } else {
    Serial.println("❌ Large error - recalibration required");
  }
  
  Serial.println("=================================");
}

// Display current system status
void displayTankStatus() {
  if (!tank_calibrated) {
    Serial.println("❌ Tank not calibrated - run calibrateEmptyTank() first");
    return;
  }
  
  float raw_weight = getRawLoadCellWeight();
  float fluid_weight = getFluidWeight();
  float tank_weight = raw_weight - fluid_weight;
  
  Serial.println("=== TANK STATUS ===");
  Serial.print("Raw reading: ");
  Serial.print(raw_weight, 2);
  Serial.println("g");
  Serial.print("Tank weight: ");
  Serial.print(tank_weight, 2);
  Serial.println("g");
  Serial.print("Fluid weight: ");
  Serial.print(fluid_weight, 2);
  Serial.println("g");
  Serial.print("Capacity used: ");
  Serial.print((fluid_weight / MAX_TANK_CAPACITY) * 100.0, 1);
  Serial.println("%");
  Serial.println("==================");
}

// Enhanced fluid weight functions that use proper tank calculations
float getCurrentFluidWeight() {
  if (!tank_calibrated) {
    Serial.println("Warning: Tank not calibrated");
    return getRawLoadCellWeight(); // Fallback to raw reading
  }
  return getFluidWeight();
}

// Wait for specific fluid weight target
bool waitForFluidWeight(float target_fluid_weight, int timeout_ms = 30000) {
  if (!tank_calibrated) {
    Serial.println("Error: Tank must be calibrated first");
    return false;
  }
  
  Serial.print("Waiting for fluid weight: ");
  Serial.print(target_fluid_weight, 2);
  Serial.println("g");
  
  unsigned long start_time = millis();
  unsigned long last_print = 0;
  
  while (millis() - start_time < timeout_ms) {
    float current_fluid = getFluidWeight();
    
    // Check if target reached
    if (abs(current_fluid - target_fluid_weight) <= 2.0) {
      Serial.print("✅ Target reached: ");
      Serial.print(current_fluid, 2);
      Serial.println("g fluid weight");
      return true;
    }
    
    // Print progress every 3 seconds
    if (millis() - last_print >= 3000) {
      Serial.print("Current fluid: ");
      Serial.print(current_fluid, 2);
      Serial.print("g | Target: ");
      Serial.print(target_fluid_weight, 2);
      Serial.print("g | Time: ");
      Serial.print((millis() - start_time) / 1000);
      Serial.println("s");
      last_print = millis();
    }
    
    delay(150);
  }
  
  Serial.println("⚠️ Timeout reached");
  return false;
}

// Wait for tank to be empty (near 0g fluid)
bool waitForEmptyTank(int timeout_ms = 15000) {
  return waitForFluidWeight(0.0, timeout_ms);
}

// Diagnostic function to troubleshoot load cell issues
void diagnoseTankLoadCell() {
  Serial.println("=== LOAD CELL DIAGNOSTICS ===");
  
  // Test 1: Raw readings
  Serial.println("Test 1: Raw load cell readings");
  for (int i = 0; i < 5; i++) {
    float raw = getRawLoadCellWeight();
    Serial.print("Raw ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(raw, 2);
    Serial.println("g");
    delay(1000);
  }
  
  // Test 2: Stability
  Serial.println("\nTest 2: Load cell stability");
  float readings[5];
  for (int i = 0; i < 5; i++) {
    readings[i] = getRawLoadCellWeight();
    delay(1000);
  }
  
  float avg = 0;
  for (int i = 0; i < 5; i++) avg += readings[i];
  avg /= 5.0;
  
  float max_deviation = 0;
  for (int i = 0; i < 5; i++) {
    float dev = abs(readings[i] - avg);
    if (dev > max_deviation) max_deviation = dev;
  }
  
  Serial.print("Average: ");
  Serial.print(avg, 2);
  Serial.print("g, Max deviation: ");
  Serial.print(max_deviation, 2);
  Serial.println("g");
  
  if (max_deviation < 1.0) {
    Serial.println("✅ Load cell stable");
  } else {
    Serial.println("❌ Load cell unstable - check connections");
  }
  
  // Test 3: Calibration status
  Serial.println("\nTest 3: Calibration status");
  if (tank_calibrated) {
    Serial.print("✅ Tank calibrated, tare offset: ");
    Serial.print(system_tare_offset, 2);
    Serial.println("g");
    Serial.print("Current fluid weight: ");
    Serial.print(getFluidWeight(), 2);
    Serial.println("g");
  } else {
    Serial.println("❌ Tank not calibrated");
    Serial.println("Run calibrateEmptyTank() first");
  }
  
  Serial.println("==============================");
}

#endif