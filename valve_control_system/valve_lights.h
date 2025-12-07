#ifndef VALVE_LIGHTS_H
#define VALVE_LIGHTS_H

#include "Arduino.h"

// Light indication pins for valves (Arduino Mega)
// Using digital pins 44-53 and analog pins A0-A11 (used as digital)
const int light_pins[] = {
  44, // Light for Valve 01
  45, // Light for Valve 02  
  46, // Light for Valve 03
  47, // Light for Valve 04
  48, // Light for Valve 05
  49, // Light for Valve 06
  50, // Light for Valve 07
  51, // Light for Valve 08
  52, // Light for Valve 09
  53, // Light for Valve 10
  A0, // Light for Valve 11 (analog pins can be used as digital)
  A1, // Light for Valve 12
  A2, // Light for Valve 13
  A3, // Light for Valve 14
  A4, // Light for Valve 15
  A5, // Light for Valve 16
  A6, // Light for Valve 17
  A7, // Light for Valve 18
  A8, // Light for Valve 19
  A9, // Light for Valve 20
  A10,// Light for Valve 21
  A11 // Light for AP Valve (99)
};

// Valve number to light pin index mapping
int getValveLightIndex(int valve_num) {
  switch(valve_num) {
    case 1: return 0;   // Pin 44
    case 2: return 1;   // Pin 45
    case 3: return 2;   // Pin 46
    case 4: return 3;   // Pin 47
    case 5: return 4;   // Pin 48
    case 6: return 5;   // Pin 49
    case 7: return 6;   // Pin 50
    case 8: return 7;   // Pin 51
    case 9: return 8;   // Pin 52
    case 10: return 9;  // Pin 53
    case 11: return 10; // Pin A0
    case 12: return 11; // Pin A1
    case 13: return 12; // Pin A2
    case 14: return 13; // Pin A3
    case 15: return 14; // Pin A4
    case 16: return 15; // Pin A5
    case 17: return 16; // Pin A6
    case 18: return 17; // Pin A7
    case 19: return 18; // Pin A8
    case 20: return 19; // Pin A9
    case 21: return 20; // Pin A10
    case 99: return 21; // AP valve - Pin A11
    default: return -1;
  }
}

// Initialize all light pins
void initializeLights() {
  Serial.println("💡 Initializing valve indicator lights...");
  
  for (int i = 0; i < 22; i++) {
    pinMode(light_pins[i], OUTPUT);
    digitalWrite(light_pins[i], LOW); // Start with all lights off
  }
  
  // Test sequence - flash all lights
  Serial.println("🌟 Running light test sequence...");
  for (int test = 0; test < 3; test++) {
    // Turn all lights on
    for (int i = 0; i < 22; i++) {
      digitalWrite(light_pins[i], HIGH);
    }
    delay(200);
    
    // Turn all lights off
    for (int i = 0; i < 22; i++) {
      digitalWrite(light_pins[i], LOW);
    }
    delay(200);
  }
  
  // Individual light test
  Serial.println("🔍 Testing individual lights...");
  for (int i = 0; i < 22; i++) {
    digitalWrite(light_pins[i], HIGH);
    delay(50);
    digitalWrite(light_pins[i], LOW);
  }
  
  Serial.println("✅ Valve lights initialized successfully");
  Serial.println("22 LED indicators ready for valve status display");
}

// Turn on light for specific valve
void turnOnValveLight(int valve_num) {
  int light_index = getValveLightIndex(valve_num);
  if (light_index >= 0) {
    digitalWrite(light_pins[light_index], HIGH);
  }
}

// Turn off light for specific valve
void turnOffValveLight(int valve_num) {
  int light_index = getValveLightIndex(valve_num);
  if (light_index >= 0) {
    digitalWrite(light_pins[light_index], LOW);
  }
}

// Turn off all valve lights
void turnOffAllLights() {
  for (int i = 0; i < 22; i++) {
    digitalWrite(light_pins[i], LOW);
  }
}

// Turn on lights for multiple valves
void turnOnValveLights(int valves[], int count) {
  for (int i = 0; i < count; i++) {
    turnOnValveLight(valves[i]);
  }
}

// Display current light status
void displayLightStatus() {
  Serial.println("\n💡 === VALVE LIGHT STATUS ===");
  
  int valve_numbers[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 99};
  
  for (int i = 0; i < 22; i++) {
    int valve_num = valve_numbers[i];
    int light_index = getValveLightIndex(valve_num);
    bool light_status = digitalRead(light_pins[light_index]);
    
    if (valve_num == 99) {
      Serial.print("Light AP: ");
    } else {
      Serial.print("Light ");
      if (valve_num < 10) Serial.print("0");
      Serial.print(valve_num);
      Serial.print(": ");
    }
    
    Serial.print(light_status ? "🟡 ON " : "⚫ OFF");
    Serial.print(" (Pin ");
    if (light_pins[light_index] >= A0) {
      Serial.print("A");
      Serial.print(light_pins[light_index] - A0);
    } else {
      Serial.print(light_pins[light_index]);
    }
    Serial.println(")");
  }
  
  // Count active lights
  int active_lights = 0;
  for (int i = 0; i < 22; i++) {
    if (digitalRead(light_pins[i])) active_lights++;
  }
  
  Serial.println("==============================");
  Serial.print("Active lights: ");
  Serial.println(active_lights);
  Serial.println("==============================\n");
}

// Blink light for specific valve (useful for identification)
void blinkValveLight(int valve_num, int blinks = 3) {
  int light_index = getValveLightIndex(valve_num);
  if (light_index >= 0) {
    Serial.print("⚡ Blinking light for valve ");
    if (valve_num == 99) {
      Serial.println("AP");
    } else {
      Serial.println(valve_num);
    }
    
    bool original_state = digitalRead(light_pins[light_index]);
    
    for (int i = 0; i < blinks; i++) {
      digitalWrite(light_pins[light_index], HIGH);
      delay(300);
      digitalWrite(light_pins[light_index], LOW);
      delay(300);
    }
    
    // Restore original state
    digitalWrite(light_pins[light_index], original_state);
  }
}

// Light pattern for process indication
void processLightPattern(String process_name) {
  Serial.print("🌈 Running light pattern for: ");
  Serial.println(process_name);
  
  // Different patterns for different processes
  if (process_name == "RINSE") {
    // Blue wave pattern - sequential activation
    for (int wave = 0; wave < 2; wave++) {
      for (int i = 0; i < 22; i++) {
        digitalWrite(light_pins[i], HIGH);
        delay(50);
        digitalWrite(light_pins[i], LOW);
      }
    }
  }
  else if (process_name == "CLEAN") {
    // Red flash pattern - all at once
    for (int flash = 0; flash < 4; flash++) {
      for (int i = 0; i < 22; i++) {
        digitalWrite(light_pins[i], HIGH);
      }
      delay(200);
      for (int i = 0; i < 22; i++) {
        digitalWrite(light_pins[i], LOW);
      }
      delay(200);
    }
  }
  else if (process_name == "VOLTEST" || process_name == "TEST") {
    // Green alternating pattern
    for (int alt = 0; alt < 6; alt++) {
      // Even numbered lights
      for (int i = 0; i < 22; i += 2) {
        digitalWrite(light_pins[i], HIGH);
      }
      delay(300);
      for (int i = 0; i < 22; i += 2) {
        digitalWrite(light_pins[i], LOW);
      }
      
      // Odd numbered lights
      for (int i = 1; i < 22; i += 2) {
        digitalWrite(light_pins[i], HIGH);
      }
      delay(300);
      for (int i = 1; i < 22; i += 2) {
        digitalWrite(light_pins[i], LOW);
      }
    }
  }
  else if (process_name == "AFFUSION") {
    // Purple spiral pattern - inward spiral
    for (int spiral = 0; spiral < 3; spiral++) {
      // Outside to inside
      for (int i = 0; i < 22; i++) {
        digitalWrite(light_pins[i], HIGH);
        delay(80);
      }
      delay(200);
      // Inside to outside
      for (int i = 21; i >= 0; i--) {
        digitalWrite(light_pins[i], LOW);
        delay(80);
      }
      delay(200);
    }
  }
  
  Serial.println("✨ Light pattern completed");
}

// Emergency light pattern
void emergencyLightPattern() {
  Serial.println("🚨 EMERGENCY LIGHT PATTERN ACTIVATED");
  
  for (int emergency = 0; emergency < 10; emergency++) {
    // Fast red flashing
    for (int i = 0; i < 22; i++) {
      digitalWrite(light_pins[i], HIGH);
    }
    delay(100);
    for (int i = 0; i < 22; i++) {
      digitalWrite(light_pins[i], LOW);
    }
    delay(100);
  }
  
  Serial.println("🚨 Emergency pattern completed");
}

// Light sweep for startup/diagnostics
void lightSweep() {
  Serial.println("🔄 Running light sweep...");
  
  // Forward sweep
  for (int i = 0; i < 22; i++) {
    digitalWrite(light_pins[i], HIGH);
    delay(100);
  }
  
  delay(500);
  
  // Backward sweep
  for (int i = 21; i >= 0; i--) {
    digitalWrite(light_pins[i], LOW);
    delay(100);
  }
  
  Serial.println("✅ Light sweep completed");
}

// Identify valve by blinking its light
void identifyValve(int valve_num) {
  Serial.print("🔍 Identifying valve ");
  if (valve_num == 99) {
    Serial.println("AP");
  } else {
    Serial.println(valve_num);
  }
  
  blinkValveLight(valve_num, 5);
}

// Test all lights individually
void testAllLights() {
  Serial.println("🧪 Testing all lights individually...");
  
  for (int i = 0; i < 22; i++) {
    int valve_num;
    if (i < 21) {
      valve_num = i + 1;
    } else {
      valve_num = 99; // AP valve
    }
    
    Serial.print("Testing light for valve ");
    if (valve_num == 99) {
      Serial.println("AP");
    } else {
      Serial.println(valve_num);
    }
    
    digitalWrite(light_pins[i], HIGH);
    delay(500);
    digitalWrite(light_pins[i], LOW);
    delay(200);
  }
  
  Serial.println("✅ All lights tested");
}

#endif