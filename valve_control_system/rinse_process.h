#ifndef RINSE_PROCESS_H
#define RINSE_PROCESS_H

extern void openValves(int valves[], int count);
extern void closeAllValves();

void executeRinseProcess() {
  Serial.println("\n🔄 === RINSE PROCESS STARTED ===");
  Serial.println("5-step rinse sequence with dual valve groups");
  
  // Step 1: Flush flow (10 sec)
  // Group 1: 9, 11, 2, 13 | Group 2: 16, 19, 14, 15 | Common: 1
  Serial.println("Step 1/5: Flush flow");
  closeAllValves();
  int step1_valves[] = {9, 11, 2, 13, 16, 19, 14, 15, 1};
  openValves(step1_valves, 9);
  Serial.println("💡 Lights ON: Group 1 (9,11,2,13) + Group 2 (16,19,14,15) + Common (1)");
  delay(10000);
  
  // Step 2: Reverse rinse (10 sec)
  // Group 1: 10, 12, 2, 13 | Group 2: 18, 17, 14, 15 | Common: 1
  Serial.println("Step 2/5: Reverse rinse");
  closeAllValves();
  int step2_valves[] = {10, 12, 2, 13, 18, 17, 14, 15, 1};
  openValves(step2_valves, 9);
  Serial.println("💡 Lights ON: Group 1 (10,12,2,13) + Group 2 (18,17,14,15) + Common (1)");
  delay(10000);
  
  // Step 3: Deep rinse (45 sec)
  // Group 1: 2, 11, 12 | Group 2: 14, 19, 17 | Common: 1
  Serial.println("Step 3/5: Deep rinse - Extended cleaning");
  closeAllValves();
  int step3_valves[] = {2, 11, 12, 14, 19, 17, 1};
  openValves(step3_valves, 7);
  Serial.println("💡 Lights ON: Group 1 (2,11,12) + Group 2 (14,19,17) + Common (1)");
  Serial.println("⏰ Running for 45 seconds...");
  delay(45000);
  
  // Step 4: Side rinse (20 sec)
  // Group 1: 9, 11, 13 | Group 2: 16, 19, 15 | Common: 1
  Serial.println("Step 4/5: Side rinse");
  closeAllValves();
  int step4_valves[] = {9, 11, 13, 16, 19, 15, 1};
  openValves(step4_valves, 7);
  Serial.println("💡 Lights ON: Group 1 (9,11,13) + Group 2 (16,19,15) + Common (1)");
  delay(20000);
  
  // Step 5: Final rinse (20 sec)
  // Group 1: 10, 12, 13 | Group 2: 18, 17, 15 | Common: 1
  Serial.println("Step 5/5: Final rinse");
  closeAllValves();
  int step5_valves[] = {10, 12, 13, 18, 17, 15, 1};
  openValves(step5_valves, 7);
  Serial.println("💡 Lights ON: Group 1 (10,12,13) + Group 2 (18,17,15) + Common (1)");
  delay(20000);
  
  closeAllValves();
  Serial.println("💡 All lights turned OFF");
  Serial.println("✅ RINSE PROCESS COMPLETED");
  Serial.println("System is clean and ready for next operation\n");
}

#endif