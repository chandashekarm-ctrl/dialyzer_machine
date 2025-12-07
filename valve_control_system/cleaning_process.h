// cleaning_process.h - Complete cleaning process implementation
#ifndef CLEANING_PROCESS_H
#define CLEANING_PROCESS_H

// External dependencies
extern void openValves(int valves[], int count);
extern void closeAllValves();
extern void tareScale();
extern float getCurrentWeight();
extern void executeRinseProcess();

// Simple weight waiting function for compatibility
void waitForWeightTarget(float target, int timeout_ms, const char* stepName) {
  unsigned long start = millis();
  
  Serial.print("Waiting for weight target: ");
  Serial.print(target, 2);
  Serial.print("g for ");
  Serial.println(stepName);

  while (millis() - start < (unsigned long)timeout_ms) {
    float current = getCurrentWeight();
    
    // Check if target reached (within 2g tolerance)
    if (abs(current - target) <= 2.0) {
      Serial.print("✅ Target reached: ");
      Serial.print(current, 2);
      Serial.print("g for ");
      Serial.println(stepName);
      return;
    }
    
    // Print progress every 3 seconds
    if ((millis() - start) % 3000 < 100) {
      Serial.print("Current: ");
      Serial.print(current, 2);
      Serial.print("g | Target: ");
      Serial.print(target, 2);
      Serial.print("g | Time: ");
      Serial.print((millis() - start) / 1000);
      Serial.println("s");
    }
    
    delay(150);
  }
  
  Serial.print("⚠️ Timeout for ");
  Serial.println(stepName);
}

void executeCleaningProcess() {
  Serial.println("\n=== CLEANING PROCESS STARTED ===");

  // Step 1: Drain mixing tank - Wait until load cell reaches 0g
  Serial.println("Step 1/13: Drain mixing tank until 0g");
  closeAllValves();
  tareScale(); // Set current reading as 0g baseline
  
  // Check current weight - if not 0g, open drain valves
  float current_weight = getCurrentWeight();

  Serial.println("Tank not empty - opening drain valves");
  int step1_valves[] = {6, 99, 7, 21};
  openValves(step1_valves, 4);
    
    // Wait until weight reaches 0g
  waitForWeightTarget(0.0, 20000, "tank drain");

  closeAllValves(); // Close valves once 0g is reached
  Serial.println("Tank emptied to 0g - valves closed");

  // Step 2: Air vent (stabilize) 
  Serial.println("Step 2/13: Air vent system");
  int step2_valves[] = {6, 5};
  openValves(step2_valves, 2);
  delay(1000);
  closeAllValves();

  // Step 3: Add cleaning solution - 0g to 15g, close when reached
  Serial.println("Step 3/13: Add cleaning solution 0g -> 15g");
  int step3_valves[] = {5, 99, 8, 12, 4};
  openValves(step3_valves, 5);
  Serial.println("Lights ON: Valves 5, AP, 8, 12, 4");
  
  // Wait for 15g then close valves
  waitForWeightTarget(15.0, 7000, "cleaning solution");
  closeAllValves(); // Close when 15g reached
  Serial.println("15g cleaning solution added - valves closed");

  // Step 4: Fill with rinse water - 15g to 615g, close when reached
  Serial.println("Step 4/13: Fill with rinse water 15g -> 600g");
  int step4_valves[] = {1, 3, 5, 6};
  openValves(step4_valves, 4);
  
  // Wait for 615g then close valves
  waitForWeightTarget(600.0, 14000, "rinse fill");
  closeAllValves(); // Close when 615g reached
  Serial.println("615g total weight reached - valves closed");
  delay(3000);
  // Step 5: Partial drain - 615g to 315g, close when reached
  Serial.println("Step 5/13: Partial drain 600g -> 300g");
  int step5_valves[] = {6, 99, 7, 3, 2, 14, 15, 13};
  openValves(step5_valves, 8);
  
  // Wait for 315g then close valves
  waitForWeightTarget(300.0, 10000, "partial drain");
  closeAllValves(); // Close when 315g reached
  Serial.println("300g weight reached - valves closed");

  // Step 6: Air vent
  Serial.println("Step 6/13: Air vent tank");
  int step6_valves[] = {6, 5};
  openValves(step6_valves, 2);
  delay(1000);
  closeAllValves();

  // Step 7: Soak Renadean - 30 seconds (chemical action)
  Serial.println("Step 7/13: Soak Renadean in dialysate");
  int step7_valves[] = {11, 12, 17, 19};
  openValves(step7_valves, 4);
  Serial.println("Chemical soaking for 30 seconds...");
  delay(30000);
  closeAllValves();

  // Step 8: Reverse water flush - 45 seconds (mechanical cleaning)
  Serial.println("Step 8/13: Reverse with water");
  int step8_valves[] = {1, 2, 11, 12, 14, 17, 19};
  openValves(step8_valves, 7);
  Serial.println("Reverse flushing for 45 seconds...");
  
  for (int i = 0; i < 45; i += 5) {
    delay(5000);
    Serial.print(".");
    if ((i + 5) % 15 == 0) Serial.println();
  }
  Serial.println("Reverse flush complete");
  closeAllValves();

  // Step 9: Water rinse - 20 seconds (directional cleaning)
  Serial.println("Step 9/13: Water rinse (directional)");
  int step9_valves[] = {1, 10, 12, 2, 13, 18, 17, 14, 15};
  openValves(step9_valves, 9);
  Serial.println("Directional rinse for 20 seconds...");
  delay(20000);
  closeAllValves();

  // Step 10: Blood compartment rinse - 315g to 35g, close when reached
  Serial.println("Step 10/13: Blood compartment rinse 315g -> 35g");
  int step10_valves[] = {6, 99, 7, 3, 10, 12, 13, 18, 17, 15};
  openValves(step10_valves, 10);
  
  // Wait for 35g then close valves
  waitForWeightTarget(35.0, 10000, "blood compartment drain");
  closeAllValves(); // Close when 35g reached
  Serial.println("280g weight reduce");

  // Step 11: Air vent tank
  Serial.println("Step 11/13: Air vent tank");
  int step11_valves[] = {6, 5};
  openValves(step11_valves, 2);
  delay(1000);
  closeAllValves();

  // Step 12: Soak in both blood compartments - 30 seconds
  Serial.println("Step 12/13: Soak in both blood compartments");
  int step12_valves[] = {13, 12, 15, 17};
  openValves(step12_valves, 4);
  Serial.println("Final soaking for 30 seconds...");
  delay(30000);
  closeAllValves();

  // Step 13: End
  Serial.println("Step 13/13: End cleaning");
  closeAllValves();

  // Final weight check
  float final_weight = getCurrentWeight();
  Serial.print("Final weight: ");
  Serial.print(final_weight, 2);
  Serial.println("g");

  Serial.println("CLEANING PROCESS COMPLETED");
  executeRinseProcess();
  Serial.println("Step 1/13: Drain mixing tank until 0g");
  closeAllValves();
  tareScale(); // Set current reading as 0g baseline
  
  // Check current weight - if not 0g, open drain valves


}

// Weight system diagnostics functions
void weightSystemDiagnostics() {
  Serial.println("\n🔧 === WEIGHT SYSTEM DIAGNOSTICS ===");
  
  // Test 1: Basic reading
  Serial.println("Test 1: Basic weight reading");
  float current = getCurrentWeight();
  Serial.print("Current reading: ");
  Serial.print(current, 3);
  Serial.println("g");
  
  // Test 2: Multiple readings stability test
  Serial.println("\nTest 2: Weight stability test (5 readings)");
  float readings[5];
  for (int i = 0; i < 5; i++) {
    readings[i] = getCurrentWeight();
    Serial.print("Reading ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(readings[i], 3);
    Serial.println("g");
    delay(500);
  }
  
  // Calculate stability metrics
  float avg = 0;
  for (int i = 0; i < 5; i++) {
    avg += readings[i];
  }
  avg /= 5;
  
  float max_deviation = 0;
  for (int i = 0; i < 5; i++) {
    float deviation = abs(readings[i] - avg);
    if (deviation > max_deviation) max_deviation = deviation;
  }
  
  Serial.print("Average: ");
  Serial.print(avg, 3);
  Serial.print("g | Max deviation: ");
  Serial.print(max_deviation, 3);
  Serial.println("g");
  
  if (max_deviation < 0.5) {
    Serial.println("Readings are stable");
  } else {
    Serial.println("Readings show instability - check connections");
  }
  
  // Test 3: Tare test
  Serial.println("\nTest 3: Tare function test");
  Serial.println("Taring scale...");
  tareScale();
  delay(2000);
  float after_tare = getCurrentWeight();
  Serial.print("Weight after tare: ");
  Serial.print(after_tare, 3);
  Serial.println("g");
  
  // Test 4: Range check
  Serial.println("\nTest 4: Reading range check");
  if (abs(after_tare) < 5.0) {
    Serial.println("✅ Tare function working correctly");
  } else {
    Serial.println("⚠ Tare function may have issues");
    Serial.println("   Try recalibrating or check physical setup");
  }
  
  Serial.println("===================================\n");
}

#endif