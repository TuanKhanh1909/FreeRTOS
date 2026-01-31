#include <Arduino.h>

//1. Khai báo Handle cho Binary Semaphore
SemaphoreHandle_t xBinarySemaphore;

//Task A: Producer (Người phát tín hiệu)
void producerTask(void *parameter){
  while(1){
    Serial.println("Task A : Dang doc du lieu cam bien...");
    vTaskDelay(2000 / portTICK_PERIOD_MS); //Giả lập đọc mất 2 giây

    Serial.println("Task A: Da co du lieu! Dang phat tin hieu cho Task B.");

    //2. Give Semamphore để ra hiệu
    xSemaphoreGive(xBinarySemaphore);
    vTaskDelay(500 / portTICK_PERIOD_MS);
  }
}

//Task B: Consumer (Người nhận tín hiệu)
void consumerTask(void *parameter){
  while (1){
    //3. Đợi tín hiệu từ Semaphore (đợi mãi mãi - portMAX_DELAY)
    if(xSemaphoreTake(xBinarySemaphore, portMAX_DELAY) == pdTRUE){
      Serial.println("---> Task B: Da nhan tin hieu! Dang xu ly tinh toan");
      vTaskDelay(500 / portTICK_PERIOD_MS); //Giả lập xử lý
      Serial.println("---> Task B: Hoan tat");
    }
  }
}
void setup() {
  Serial.begin(115200);
  vTaskDelay(1000 / portTICK_PERIOD_MS);

  //4. Tạo Binary Semaphore
  //Lưu ý: Binary Semaphore sau khi tạo sẽ mặc định ở trạng thái 0 (phải Give mới có)
  xBinarySemaphore = xSemaphoreCreateBinary();

  if (xBinarySemaphore != NULL){
    xTaskCreatePinnedToCore(producerTask, "Producer", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(consumerTask, "Consumer", 2048, NULL, 1, NULL, 1);
  }
}

void loop() {
  // put your main code here, to run repeatedly:
}

