#include "HX711.h"

HX711::HX711() {
  PD_SCK = 2;
  DOUT = 3;
  GAIN = 128;
  OFFSET = 0;
  SCALE = 1.0;
}

HX711::~HX711() {
}

void HX711::begin(byte dout, byte pd_sck, byte gain) {
  PD_SCK = pd_sck;
  DOUT = dout;
  
  pinMode(PD_SCK, OUTPUT);
  pinMode(DOUT, INPUT);
  
  set_gain(gain);
}

bool HX711::is_ready() {
  return digitalRead(DOUT) == LOW;
}

void HX711::set_gain(byte gain) {
  switch (gain) {
    case 128:   // channel A, gain factor 128
      GAIN = 1;
      break;
    case 64:    // channel A, gain factor 64
      GAIN = 3;
      break;
    case 32:    // channel B, gain factor 32
      GAIN = 2;
      break;
    default:    // default to channel A, gain factor 128
      GAIN = 1;
      break;
  }
  
  digitalWrite(PD_SCK, LOW);
  read();  // Force a read to set the gain
}

long HX711::read() {
  // Wait for the chip to become ready
  while (!is_ready()) {
    delay(1);
  }

  unsigned long value = 0;
  uint8_t data[3] = { 0 };
  uint8_t filler = 0x00;

  // Pulse the clock pin 24 times to read the data
  for (uint8_t i = 0; i < 24; i++) {
    digitalWrite(PD_SCK, HIGH);
    delayMicroseconds(1);
    
    // Read one bit from data line
    if (digitalRead(DOUT)) {
      data[2 - (i / 8)] |= (1 << (i % 8));
    }
    
    digitalWrite(PD_SCK, LOW);
    delayMicroseconds(1);
  }

  // Set the channel and the gain factor for the next reading using the clock pin
  for (unsigned int i = 0; i < GAIN; i++) {
    digitalWrite(PD_SCK, HIGH);
    delayMicroseconds(1);
    digitalWrite(PD_SCK, LOW);
    delayMicroseconds(1);
  }

  // Construct the 24-bit signed integer
  if (data[2] & 0x80) {
    filler = 0xFF;
  }
  
  // Construct 32-bit signed integer
  value = ( static_cast<unsigned long>(filler) << 24
            | static_cast<unsigned long>(data[2]) << 16
            | static_cast<unsigned long>(data[1]) << 8
            | static_cast<unsigned long>(data[0]) );

  return static_cast<long>(value);
}

long HX711::read_average(byte times) {
  long sum = 0;
  for (byte i = 0; i < times; i++) {
    sum += read();
    delay(10);  // Small delay between readings
  }
  return sum / times;
}

double HX711::get_value(byte times) {
  return read_average(times) - OFFSET;
}

float HX711::get_units(byte times) {
  return get_value(times) / SCALE;
}

void HX711::tare(byte times) {
  double sum = read_average(times);
  set_offset(sum);
}

void HX711::set_scale(float scale) {
  SCALE = scale;
}

float HX711::get_scale() {
  return SCALE;
}

void HX711::set_offset(long offset) {
  OFFSET = offset;
}

long HX711::get_offset() {
  return OFFSET;
}

void HX711::power_down() {
  digitalWrite(PD_SCK, LOW);
  digitalWrite(PD_SCK, HIGH);
}

void HX711::power_up() {
  digitalWrite(PD_SCK, LOW);
}