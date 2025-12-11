#include <WiFi.h>
#include <utility>
#include "ICM_20948.h"
#include <esp_now.h>
#include "RandomForest.h"

// enum for the directions
enum Direction {
  STOP,
  FORWARD,
  LEFT,
  RIGHT,
  UNKNOWN
};

typedef struct struct_message {
    Direction value;
    uint32_t timestamp;
} struct_message;



// Pin definitions
#define FLEX_PIN_INDEX 2
#define FLEX_PIN_THUMB 3
#define SDA_PIN 4
#define SCL_PIN 5
#define AD0_VAL 1 

// Constant parameters
#define FLEX_FILTER_SAMPLES  5
#define GYRO_FILTER_SAMPLES 3       // averaging around 3 samples to get the reading
#define DRIFT_MARGIN 900            // drift tolerance of the flex sensors
#define STABLE_FRAMES 6

// functions
std::pair<int, int> getFilteredFlex();
float getFilteredGyro();
void sendState(Direction state);
void printDir(Direction dir);
