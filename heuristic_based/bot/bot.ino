#include "main.h"

struct_message incomingData;
Direction currDir = STOP;
QueueHandle_t dirQueue;
int queueSize = 5;

void OnDataRecv(const esp_now_recv_info_t *recv_info, const uint8_t *data, int len) {
  struct_message *receivedData = (struct_message*)data;
  Direction dir = receivedData->value;
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;
  xQueueSendFromISR(dirQueue, &dir, &xHigherPriorityTaskWoken);
  portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void MoveBotTask(void* pvParameters) {
  (void) pvParameters;
  Direction receivedDir;
  for (;;) {
    if (xQueueReceive(dirQueue, &receivedDir, portMAX_DELAY) == pdTRUE) {
      if (currDir != receivedDir) {
        switch (receivedDir)
        {
        case FORWARD: moveForward(); break;
        case LEFT: turnLeft(); break;
        case RIGHT: turnRight(); break;
        case STOP: stopMotors(); break;
        default:
          stopMotors();
          break;
        }
        currDir = receivedDir;
      }
    }
    vTaskDelay(pdMS_TO_TICKS(100)); 
  }
}


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  delay(500);

  Serial.println("DEBUG: Motor setup");
  setupMotors();

  Serial.println("DEBUG: Intializing WiFi");
  WiFi.mode(WIFI_STA);
  // Serial.print("\nReceiver MAC Address: ");
  // Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("DEBUG: Error initializing ESP-NOW");
    return;
  }
  esp_now_register_recv_cb(OnDataRecv);
  Serial.println("DEBUG: WiFi Setup");

  moveForward();

  dirQueue = xQueueCreate(queueSize, sizeof(Direction));
  if (dirQueue == NULL) {
    Serial.println("DEBUG: Failed to create queue!");
    while(1);  
  }

  xTaskCreate(MoveBotTask, "MoveBotTask", 2048, NULL, 2, NULL);  
}

void loop() {
  // put your main code here, to run repeatedly:
  // do nothing
}
