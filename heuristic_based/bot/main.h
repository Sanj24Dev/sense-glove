#include <WiFi.h>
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

// pins
#define IN1 18
#define IN2 19
#define IN3 21
#define IN4 22
#define PWM_PIN1  2
#define PWM_PIN2  3
#define STD_BY  20

// constants
#define SPEED 50

// functions
void setupMotors();
void stopMotors();
void moveForward();
void turnLeft();
void turnRight();
