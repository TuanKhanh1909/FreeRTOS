#include <Arduino.h>

//1. Định nghĩa cấu trúc dữ liệu cảm biến
struct  SensorData
{
  int sensorID;
  float value;
  char unit[5];
};

static const uint8_t queue_len = 10;
static QueueHandle_t sensor_queue;

void senderTask(void *parameter){
  SensorData data;
  data.sensorID = 12345678;
  strcpy(data.unit, "degC");
  while (1){
    //Giả lập đọc nhiệt độ
    data.value = 25.0 + (random(0, 100) / 10.0);

    //Gửi cả struct vào Queue
    if(xQueueSend(sensor_queue, &data, 0) == pdTRUE){
      Serial.println("Sent sensor data package.");
    }
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

void receiverTask(void *parameter){
  SensorData receivedData;
  while(1){
    //Nhận cả struct từ Queue
    if (xQueueReceive(sensor_queue, &receivedData, portMAX_DELAY) == pdTRUE){
      Serial.print("Data Received -> ID: ");
      Serial.print(receivedData.sensorID);
      Serial.print(" | value: ");
      Serial.print(receivedData.value);
      Serial.println(receivedData.unit);
    }
  }
}
void setup() {
  Serial.begin(115200);
  
  //2. Khởi tạo Queue với kích thước của struct
  sensor_queue = xQueueCreate(queue_len, sizeof(SensorData));

  if(sensor_queue != NULL){
    xTaskCreatePinnedToCore(senderTask, "Sender", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(receiverTask, "Receiver", 2048, NULL, 1, NULL, 1);
  }
}

void loop() {
  // put your main code here, to run repeatedly:
}
