#ifndef HX711_h
#define HX711_h

#if ARDUINO >= 100
#include "Arduino.h"
#else
#include "WProgram.h"
#endif

class HX711
{
  private:
    byte PD_SCK;  // Power Down and Serial Clock Input Pin
    byte DOUT;    // Serial Data Output Pin
    byte GAIN;    // Amplification factor
    long OFFSET;  // Used for tare weight
    float SCALE;  // Used to return weight in grams, kg, ounces, whatever

  public:
    // Initialize library with data output pin, clock input pin and gain factor
    // Channel selection is made by passing the appropriate gain:
    // - With a gain factor of 64 or 128, channel A is selected
    // - With a gain factor of 32, channel B is selected
    // The library default is "128" (Channel A)
    HX711();
    
    virtual ~HX711();

    // Initialize HX711 with specific pins
    void begin(byte dout, byte pd_sck, byte gain = 128);

    // Check if HX711 is ready
    // From the datasheet: When output data is not ready for retrieval,
    // digital output pin DOUT is high. Serial clock input PD_SCK should be low.
    // When DOUT goes to low, it indicates data is ready for retrieval.
    bool is_ready();

    // Set the gain factor; takes effect only after a call to read()
    // channel A can be set for a 128 or 64 gain; channel B has a fixed 32 gain
    // depending on the parameter, the channel is also set to either A or B
    void set_gain(byte gain = 128);

    // Waits for the chip to be ready and returns a reading
    long read();

    // Returns an average reading; times = how many times to read
    long read_average(byte times = 10);

    // Returns (read_average() - OFFSET), that is the current value without the tare weight; 
    // times = how many readings to do
    double get_value(byte times = 1);

    // Returns get_value() divided by SCALE, that is the raw value divided by a value obtained via calibration
    // times = how many readings to do
    float get_units(byte times = 1);

    // Set the OFFSET value for tare weight; times = how many times to read the tare value
    void tare(byte times = 10);

    // Set the SCALE value; this value is used to convert the raw data to "human readable" data (measure units)
    void set_scale(float scale = 1.f);

    // Get the current SCALE
    float get_scale();

    // Set OFFSET, the value that's subtracted from the actual reading (tare weight)
    void set_offset(long offset = 0);

    // Get the current OFFSET
    long get_offset();

    // Puts the chip into power down mode
    void power_down();

    // Wakes up the chip after power down mode
    void power_up();
};

#endif /* HX711_h */