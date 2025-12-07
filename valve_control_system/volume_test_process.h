#ifndef VOLUME_TEST_PROCESS_H
#define VOLUME_TEST_PROCESS_H

extern void openValves(int valves[], int count);
extern void closeAllValves();
extern float getCurrentWeight();
extern void tareScale();

float tbv_measurement_1 = 0.0;
float tbv_measurement_2 = 0.0;

void executeVolumeTestProcess() {
  Serial.println("\n📏 === VOLUME TEST (TBV) PROCESS STARTED ===");

  // Step 1: Fill prep (5 sec)
  Serial.println("Step 1/10: Fill preparation (Station 1)");
  closeAllValves();
  int step1_valves[] = {6, 99, 8, 12};
  openValves(step1_valves, 4);
  delay(5000);

  // Step 2: Flush/zero setup (5 sec)
  Serial.println("Step 2/10: Flush and zero setup");
  closeAllValves();
  int step2_valves[] = {6, 99, 7, 3, 10, 11};
  openValves(step2_valves, 6);
  tareScale();
  Serial.print("Load Cell after tare: ");
  Serial.print(getCurrentWeight(), 2);
  Serial.println(" g");
  delay(5000);

  // Step 3: Validation (5 sec)
  Serial.println("Step 3/10: System validation");
  closeAllValves();
  int step3_valves[] = {5, 6};
  openValves(step3_valves, 2);
  Serial.print("Current weight: ");
  Serial.print(getCurrentWeight(), 2);
  Serial.println(" g");
  delay(5000);

  // Step 4: Fill for TBV (20 sec)
  Serial.println("Step 4/10: Fill for TBV measurement (Station 1)");
  closeAllValves();
  int step4_valves[] = {5, 99, 8, 10, 3};
  openValves(step4_valves, 5);
  delay(20000);

  // Step 5: First TBV measurement
  Serial.println("Step 5/10: First TBV measurement (Station 1)");
  closeAllValves();
  int step5_valves[] = {5, 6};
  openValves(step5_valves, 2);
  delay(5000);
  tbv_measurement_1 = getCurrentWeight();
  Serial.print("Station 1 TBV: ");
  Serial.print(tbv_measurement_1, 2);
  Serial.println(" g");

  // Step 6: Flush (5 sec)
  Serial.println("Step 6/10: System flush (Station 2 prep)");
  closeAllValves();
  int step6_valves[] = {6, 99, 20, 17};
  openValves(step6_valves, 4);
  delay(5000);

  // Step 7: Drain (5 sec)
  Serial.println("Step 7/10: System drain");
  closeAllValves();
  int step7_valves[] = {6, 99, 7, 3, 18, 19};
  openValves(step7_valves, 6);
  tareScale();
  Serial.print("Load Cell after drain: ");
  Serial.print(getCurrentWeight(), 2);
  Serial.println(" g");
  delay(5000);

  // Step 8: Final validation (5 sec)
  Serial.println("Step 8/10: Final validation");
  closeAllValves();
  int step8_valves[] = {5, 6};
  openValves(step8_valves, 2);
  Serial.print("Current weight: ");
  Serial.print(getCurrentWeight(), 2);
  Serial.println(" g");
  delay(5000);

  // Step 9: Second fill (20 sec)
  Serial.println("Step 9/10: Second fill for TBV (Station 2)");
  closeAllValves();
  int step9_valves[] = {5, 99, 20, 18, 3};
  openValves(step9_valves, 5);
  delay(20000);

  // Step 10: Second TBV measurement
  Serial.println("Step 10/10: Second TBV measurement (Station 2)");
  closeAllValves();
  int step10_valves[] = {5, 6};
  openValves(step10_valves, 2);
  delay(5000);
  tbv_measurement_2 = getCurrentWeight();
  Serial.print("Station 2 TBV: ");
  Serial.print(tbv_measurement_2, 2);
  Serial.println(" g");

  closeAllValves();

  // TBV Analysis
  Serial.println("\n=== TBV ANALYSIS RESULTS ===");
  Serial.print("Station 1 TBV: ");
  Serial.print(tbv_measurement_1, 2);
  Serial.println(" g");

  Serial.print("Station 2 TBV: ");
  Serial.print(tbv_measurement_2, 2);
  Serial.println(" g");

  float avg_tbv = (tbv_measurement_1 + tbv_measurement_2) / 2.0;
  Serial.print("Average TBV: ");
  Serial.print(avg_tbv, 2);
  Serial.println(" g");

  float difference = abs(tbv_measurement_1 - tbv_measurement_2);
  Serial.print("Difference: ");
  Serial.print(difference, 2);
  Serial.println(" g");

  // Test Results
  Serial.println("\n=== TEST RESULTS ===");
  bool station1_pass = (tbv_measurement_1 >= 60.0);
  bool station2_pass = (tbv_measurement_2 >= 60.0);
  bool overall_pass = station1_pass && station2_pass;

  Serial.print("Station 1: ");
  if (station1_pass) {
    Serial.println("PASS - TBV >= 60 g");
  } else {
    Serial.println("FAIL - TBV < 60 g");
  }

  Serial.print("Station 2: ");
  if (station2_pass) {
    Serial.println("PASS - TBV >= 60 g");
  } else {
    Serial.println("FAIL - TBV < 60 g");
  }

  Serial.print("Overall:   ");
  if (overall_pass) {
    Serial.println("TBV TEST PASSED");
  } else {
    Serial.println("TBV TEST FAILED");
  }

  Serial.println("\nVOLUME TEST PROCESS COMPLETED\n");
}

#endif
