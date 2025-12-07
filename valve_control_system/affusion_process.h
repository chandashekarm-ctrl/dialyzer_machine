// affusion_process.h - Time-based control only (NO load cell dependency)
#ifndef AFFUSION_PROCESS_H
#define AFFUSION_PROCESS_H

// External declarations
extern void openValves(int valves[], int count);
extern void closeAllValves();
extern float getCurrentWeight();
extern void tareScale();
extern HX711 scale;

// ===== Utility: Time-based step with logs =====
void runTimedStep(int duration_seconds, const char* stepName) {

  Serial.print("[START] ");
  Serial.print(stepName);
  Serial.print(" (");
  Serial.print(duration_seconds);
  Serial.println(" sec)");

  unsigned long start_time = millis();
  unsigned long dur = duration_seconds * 1000;

  while (millis() - start_time < dur) {

    unsigned long elapsed = millis() - start_time;

    if (elapsed % 3000 < 120) {
      Serial.print("  ⏳ ");
      Serial.print(elapsed / 1000);
      Serial.print("/");
      Serial.println(duration_seconds);

      if (scale.is_ready()) {
        float dummy_w = getCurrentWeight();
        Serial.print("  📟 Load cell (display): ");
        Serial.print(dummy_w, 2);
        Serial.println(" g");
      }
    }

    delay(200);
  }

  Serial.print("[DONE] ");
  Serial.println(stepName);
}



//====================================================
//                AFFUSION PROCESS
//====================================================

void executeAffusionProcess() {

  Serial.println("\n==============================");
  Serial.println("      AFFUSION PROCESS");
  Serial.println("  Time-based control (No LC)");
  Serial.println("==============================");

  // ---------- Pre-Rinse Stage ----------
  Serial.println("\nRinse Stage 1 (10 sec)");
  closeAllValves();
  {
    int v[] = {9, 11, 2, 13, 16, 19, 14, 15, 1};
    openValves(v, 9);
  }
  delay(10000);

  Serial.println("Rinse Stage 2 (10 sec)");
  closeAllValves();
  {
    int v[] = {10, 12, 2, 13, 18, 17, 14, 15, 1};
    openValves(v, 9);
  }
  delay(10000);


  // ---------------------------------------------
  // Step 1: Empty System
  // ---------------------------------------------
  Serial.println("\nStep 1/12: Empty system");
  closeAllValves();
  tareScale();
  {
    int v[] = {6, 99, 7, 21};
    openValves(v, 4);
  }
  runTimedStep(5, "Step 1 - Drain");
  closeAllValves();


  // ---------------------------------------------
  // Step 2: Air Vent
  // ---------------------------------------------
  Serial.println("\nStep 2/12: Air vent");
  {
    int v[] = {6, 5};
    openValves(v, 2);
  }
  runTimedStep(4, "Step 2 - Air vent");
  closeAllValves();


  // ---------------------------------------------
  // Step 3: Load Affusion Mix
  // ---------------------------------------------
  Serial.println("\nStep 3/12: Load affusion mix");
  {
    int v[] = {5, 99, 8, 12, 4};
    openValves(v, 5);
  }
  runTimedStep(13, "Step 3 - Affusion Mix");
  closeAllValves();


  // ---------------------------------------------
  // Step 4: Add Full Volume
  // ---------------------------------------------
  Serial.println("\nStep 4/12: Add full volume");
  {
    int v[] = {6, 5, 3, 1};
    openValves(v, 4);
  }
  runTimedStep(20, "Step 4 - Full Volume");
  closeAllValves();


  // ---------------------------------------------
  // Step 5: Partial Drain
  // ---------------------------------------------
  Serial.println("\nStep 5/12: Partial drain");
  {
    int v[] = {6, 99, 7, 3, 2, 13, 14, 15};
    openValves(v, 8);
  }
  runTimedStep(3, "Step 5 - Partial Drain");
  closeAllValves();


  // ---------------------------------------------
  // Step 6: More Draining
  // ---------------------------------------------
  Serial.println("\nStep 6/12: More draining");
  {
    int v[] = {6, 99, 7, 3, 11, 12, 2, 17, 19, 14};
    openValves(v, 10);
  }
  runTimedStep(3, "Step 6 - More Draining");
  closeAllValves();


  // ---------------------------------------------
  // Step 7: Gradual Draining
  // ---------------------------------------------
  Serial.println("\nStep 7/12: Gradual draining");
  {
    int v[] = {6, 99, 7, 3, 10, 12, 13, 18, 17, 15};
    openValves(v, 10);
  }
  runTimedStep(4, "Step 7 - Gradual Draining");
  closeAllValves();


  // ---------------------------------------------
  // Step 8: Pause / Check
  // ---------------------------------------------
  Serial.println("\nStep 8/12: Pause/check");
  {
    int v[] = {6, 99, 7, 3, 10, 18};
    openValves(v, 6);
  }
  runTimedStep(4, "Step 8 - Pause Check");
  closeAllValves();


  // ---------------------------------------------
  // Step 9: Continue Draining
  // ---------------------------------------------
  Serial.println("\nStep 9/12: Continue draining");
  {
    int v[] = {6, 99, 7, 3, 10, 12, 18, 17};
    openValves(v, 8);
  }
  runTimedStep(3, "Step 9 - Continue Draining");
  closeAllValves();


  // ---------------------------------------------
  // Step 10: Near End Flow
  // ---------------------------------------------
  Serial.println("\nStep 10/12: Near end flow");
  {
    int v[] = {6, 99, 7, 3, 9, 11, 16, 19};
    openValves(v, 8);
  }
  runTimedStep(3, "Step 10 - Near End Flow");
  closeAllValves();


  // ---------------------------------------------
  // Step 11: Final Phase
  // ---------------------------------------------
  Serial.println("\nStep 11/12: Final Phase");
  {
    int v[] = {6, 99, 7, 3, 10, 12, 17, 18};
    openValves(v, 8);
  }
  runTimedStep(4, "Step 11 - Final Phase");
  closeAllValves();


  // ---------------------------------------------
  // Step 12: Air Vent
  // ---------------------------------------------
  Serial.println("\nStep 12/12: End of Affusion (Air Vent)");
  {
    int v[] = {5, 6, 12, 17};
    openValves(v, 4);
  }
  runTimedStep(2, "Step 12 - Air Vent");
  closeAllValves();


  Serial.println("\n=== AFFUSION PROCESS COMPLETE ===");
}

#endif
