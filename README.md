# Sense glove
#### A gesture recognition glove

SenseGlove is a wearable gesture recognition system designed to provide an intuitive control for individuals with limited mobility. The system uses a flex sensor equipped glove to translate hand gestures into commands that can drive an external robot (eg, wheelchair).
<br>
The glove recognises 4 gestures: FORWARD (index pointing), STOP (fist), LEFT (thumb pointing left), and RIGHT (thumb pointing right). The gestures are recognized using 2 flex sensors and an IMU. The sensor readings are input to a random forest classifier model to classify the command. These commands are sent over ESP-NOW to a RC car controlled by a second ESP32.

## System Overview
### Glove wearable device
The glove has 2 flex sensors (index and thumb fingers) and a 6-axis IMU mounted on it. These sensors are connected to an ESP32C6 board. The MCU collects the sensor data, calculates a moving average of the reading, and classifies the gesture using heuristics and a state machine. Using this system, data is collected, and a random forest classifier is trained to identify the gesture more precisely.
| Peripheral       | Interface | Purpose                          |
|------------------|-----------|----------------------------------|
| Flex sensor × 2  | Analog    | To capture the flex in the finger |
| 6-DoF IMU        | I²C       | To capture the tilting of the hand |

### Bot device
The second ESP32 is mounted on a robot chassis and is responsible for receiving the command and motor control. The firmware runs on RTOS. The ESP-NOW receive callback populates the queue with incoming command. The motor control task reads the latest command from the queue and drives the bot. This architecture prevents blocking in the callback function, and guarantees deterministic motor updates due to periodicity of RTOS tasks.
| Peripheral       | Interface | Purpose                          |
|------------------|-----------|----------------------------------|
| Motor driver     | PWM       | To actuate the motors            |

## How to run this project
For the glove, do the following circuitry, and flash the program in glove.ino from either the heuristic_based folder or ml_based folder. The heuritics based firmware makes use of state machine to determine the gesture, while the ml_based firmware uses a Random Forest classifier to indetify the gesture.
![Heuristic firmware design](heuristics.drawio.png)
![ML firmware design](ml.drawio.png)
![Glove Circuit](glove_circuitry.drawio.png)

For the bot, upload the bot.ino program from the bot folder. 
![Bot Circuit](bot.drawio.png)






