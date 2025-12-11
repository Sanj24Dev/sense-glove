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

  float features[] = {flex_index, flex_thumb, gyroY};
  float conf;
  int gesture = predict(features, &conf);


  if (conf >= 1.0) {
    printDir(Direction(gesture));
    Serial.println();
    sendState(Direction(gesture));
  }

  delay(40);
}
