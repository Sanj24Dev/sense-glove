#include <WiFi.h>
#include <utility>
#include "ICM_20948.h"
#include <esp_now.h>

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

// thresholds
#define INDEX_OPEN      3000
#define INDEX_CLOSE     2600
#define THUMB_OPEN      3000
#define THUMB_CLOSE     2800
#define RIGHT_ROTATE           200
#define LEFT_ROTATE            -200

// functions
std::pair<int, int> getFilteredFlex();
float getFilteredGyro();
void sendState(Direction state);
void printDir(Direction dir);
