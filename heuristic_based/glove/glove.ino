#include "main.h"

// global variables
uint8_t receiverAddr[] = {0xA0, 0x85, 0xE3, 0xDA, 0xC1, 0xA0};
struct_message to_send;

// arrays to compute moving average
int indexReadings[FLEX_FILTER_SAMPLES] = {0};
int thumbReadings[FLEX_FILTER_SAMPLES] = {0};
int fIndex = 0;
float gyroReadings[GYRO_FILTER_SAMPLES] = {0};
int gIndex = 0;

Direction currentState = FORWARD;

ICM_20948_I2C myICM;


// gesture identification variables
bool index_bent = false;
bool thumb_bent = false;
int index_bend_baseline = 0;
int thumb_bend_baseline = 0;
int index_stable_cnt = 0;
int thumb_stable_cnt = 0;



// ESP-NOW callback
void OnDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  // Serial.print("Last Packet Send Status: ");
  // Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}

std::pair<int, int> getFilteredFlex() {
  indexReadings[fIndex] = analogRead(FLEX_PIN_INDEX);
  thumbReadings[fIndex] = analogRead(FLEX_PIN_THUMB);
  fIndex = (fIndex + 1) % FLEX_FILTER_SAMPLES;

  long index_avg = 0, thumb_avg = 0;
  for (int i = 0; i < FLEX_FILTER_SAMPLES; i++) {
    index_avg += indexReadings[i];
    thumb_avg += thumbReadings[i];
  }
  index_avg /= FLEX_FILTER_SAMPLES;
  thumb_avg /= FLEX_FILTER_SAMPLES;

  return std::make_pair(index_avg, thumb_avg);
}

float getFilteredGyro() {
  if (myICM.dataReady()) {
    myICM.getAGMT();
    gyroReadings[gIndex] = myICM.gyrY();
    gIndex = (gIndex + 1) % GYRO_FILTER_SAMPLES;
  }
  float sum = 0;
  for (int i = 0; i < GYRO_FILTER_SAMPLES; i++) {
    sum += gyroReadings[i];
  }
  return sum / GYRO_FILTER_SAMPLES;
}

void sendState(Direction d) {
  to_send.value = d;
  to_send.timestamp = millis();

  esp_err_t result = esp_now_send(receiverAddr, (uint8_t*)&to_send, sizeof(to_send));
  // if (result == ESP_OK) {
  //   Serial.print("Sent value: ");
  //   printDir(to_send.value);
  //   Serial.println();
  // }
  // else {
  //   Serial.println("Error sending the data");
  // }
}

void printDir(Direction dir) {
    switch(dir) {
        case STOP:  Serial.print(" STOP"); break;
        case FORWARD:  Serial.print(" FORWARD"); break;
        case RIGHT:  Serial.print(" RIGHT"); break;
        case LEFT:  Serial.print(" LEFT"); break;
        default: Serial.print(" UNKNOWN"); break;
    }
}

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println("DEBUG: Intializing WiFi");
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("DEBBUG: Error initializing ESP-NOW");
    return;
  }
  esp_now_register_send_cb(OnDataSent);
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverAddr, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("DEBUG: Failed to add peer");
  }
  Serial.println("DEBUG: WiFi Setup");

  Serial.println("DEBUG: Initializing I2C");
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(400000);
  bool initialized = false;
  while (!initialized) {
    myICM.begin(Wire, AD0_VAL);

    Serial.print(F("DEBUG: Initialization of the sensor returned: "));
    Serial.println(myICM.statusString());
    if (myICM.status != ICM_20948_Stat_Ok) {
      Serial.println("DEBUG: Trying again...");
      delay(500);
    } else {
      initialized = true;
    }
  }
  ICM_20948_fss_t myFSS;
  myFSS.a = gpm2; // ±2g accelerometer
  myICM.setFullScale((ICM_20948_Internal_Acc | ICM_20948_Internal_Gyr), myFSS);
  Serial.println("DEBUG: IMU Setup");

  // Initial reading
  for (int i = 0; i < FLEX_FILTER_SAMPLES; i++) {
    indexReadings[i] = analogRead(FLEX_PIN_INDEX);
    thumbReadings[i] = analogRead(FLEX_PIN_THUMB);
    delay(10);
  }
  Serial.println("DEBUG: Start the FSM");
}

void loop() {
  // put your main code here, to run repeatedly:
  // get readings
  std::pair<int, int> flex = getFilteredFlex();
  int flex_index = flex.first;
  int flex_thumb = flex.second;
  float gyroY = getFilteredGyro();

  if (!index_bent && flex_index < INDEX_CLOSE) {
    index_stable_cnt++;
    if (index_stable_cnt >= STABLE_FRAMES) {
      // stable index bend capture
      index_bent =  true;
      index_stable_cnt = 0;
      index_bend_baseline = flex_index;
    }
  }
  else if (index_bent && flex_index > INDEX_OPEN) {
    index_stable_cnt++;
    if (index_stable_cnt >= STABLE_FRAMES) {
      // stable index open capture
      index_bent =  false;
      index_stable_cnt = 0;
      index_bend_baseline = flex_index;
    }
  }
  else {
    index_stable_cnt = 0;
  }
  // maintain the bend with drift, due to flex sensor properties
  if (index_bent) {
    if (flex_index < index_bend_baseline + DRIFT_MARGIN) {
      
    }
    else {
      index_bent= false;
    }
    // else still bent
  }


  if (!thumb_bent && flex_thumb < THUMB_CLOSE) {
    thumb_stable_cnt++;
    if (thumb_stable_cnt >= STABLE_FRAMES) {
      // stable thumb bend capture
      thumb_bent =  true;
      thumb_stable_cnt = 0;
      thumb_bend_baseline = flex_thumb;
    }
  }
  else if (thumb_bent && flex_thumb > THUMB_OPEN) {
    thumb_stable_cnt++;
    if (thumb_stable_cnt >= STABLE_FRAMES) {
      // stable thumb open capture
      thumb_bent =  false;
      thumb_stable_cnt = 0;
      thumb_bend_baseline = flex_thumb;
    }
  }
  else {
    thumb_stable_cnt = 0;
  }
  // maintain the bend with drift, due to flex sensor properties
  if (thumb_bent) {
    if (flex_thumb < thumb_bend_baseline + DRIFT_MARGIN) {
      
    }
    else {
      thumb_bent= false;
    }
    // else still bent
  }

  // State machine logic
  switch (currentState)
  {
    case STOP:
      if (!index_bent && thumb_bent) {
        currentState = FORWARD;
        sendState(currentState);
      }
      else if (index_bent && !thumb_bent) {
        if (gyroY > RIGHT_ROTATE) {
          currentState = RIGHT;
          sendState(currentState);
        }
        else {
          currentState = LEFT;
          sendState(currentState);
        }
      }
      else {
        currentState = UNKNOWN;
      }
      break;

    case FORWARD:
      if (index_bent && thumb_bent) {
        currentState = STOP;
        sendState(currentState);
      }
      else if (index_bent && !thumb_bent) {
        if (gyroY > RIGHT_ROTATE) {
          currentState = RIGHT;
          sendState(currentState);
        }
        else {
          currentState = LEFT;
          sendState(currentState);
        }
      }
      else {
        currentState = UNKNOWN;
      }
      break;

    case LEFT:
      if (index_bent && thumb_bent) {
        currentState = STOP;
        sendState(currentState);
      }
      else if (!index_bent && thumb_bent) {
        currentState = FORWARD;
        sendState(currentState);
      }
      else if (index_bent && !thumb_bent) {
        if (gyroY > RIGHT_ROTATE) {
          currentState = RIGHT;
          sendState(currentState);
        }
      }
      else {
        currentState = UNKNOWN;
      }
      break;

    case RIGHT:
      if (index_bent && thumb_bent) {
        currentState = STOP;
        sendState(currentState);
      }
      else if (!index_bent && thumb_bent) {
        currentState = FORWARD;
        sendState(currentState);
      }
      else if (index_bent && !thumb_bent) {
        if (gyroY < LEFT_ROTATE) {
          currentState = LEFT;
          sendState(currentState);
        }
      }
      else {
        currentState = UNKNOWN;
      }
      break;

    case UNKNOWN:
      if (index_bent && thumb_bent) {
        currentState = STOP;
        sendState(currentState);
      }
      else if (!index_bent && thumb_bent) {
        currentState = FORWARD;
        sendState(currentState);
      }
      else if (index_bent && !thumb_bent) {
        if (gyroY > RIGHT_ROTATE) {
          currentState = RIGHT;
          sendState(currentState);
        }
        else {
          currentState = LEFT;
          sendState(currentState);
        }
      }
      else {
        currentState = UNKNOWN;
      }
      break;

    default:
      currentState = UNKNOWN;
      break;
  }

  if (currentState != UNKNOWN) {
    // Serial.print("Index bent: ");
    // Serial.print(index_bent);
    // Serial.print(" | Thumb bent: ");
    // Serial.print(thumb_bent);
    // Serial.print(" | Flex Index: ");
    // Serial.print(flex_index);
    // Serial.print(" | Flex Thumb: ");
    // Serial.print(flex_thumb);
    // Serial.print(" | GyroY: ");
    // Serial.print(gyroY);
    // Serial.print(" | State: ");
    printDir(currentState);
    Serial.println();
  }

  delay(40);
}
