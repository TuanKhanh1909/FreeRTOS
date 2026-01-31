#include <Arduino.h>

//Chuỗi văn bản để in ra
const char msg[] = "Toi la sinh vien Bach Khoa, dang hoc RTOS. ";

//Handle để quản lý Task
TaskHandle_t task1_handle = NULL;
TaskHandle_t task2_handle = NULL;

//Task 1: In chuỗi văn bản (Ưu tiên thấp - Priority 1)
void startTask1(void *parameter){
  int msg_len = strlen(msg);
  while (1){
    Serial.println();
    for (int i = 0; i < msg_len; i++){
      Serial.print(msg[i]);
      delay(10); //Tạo độ trễ nhỏ để quan sát sự chen ngang
    }
    Serial.println();
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

//Task 2: In dấu * (Ưu tiên cao - Priority 2)
void startTask2(void *parameter){
  while (1)
  {
    Serial.print("*");
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

void setup() {
  //Dùng baudrate thấp (300) để thấy sự chen ngang bằng mắt thường
  Serial.begin(300);
  vTaskDelay(1000 / portTICK_PERIOD_MS);
  Serial.println("\n---Demo RTOS Scheduling ---");

  //Tạo task 1
  xTaskCreatePinnedToCore(startTask1, "Task 1", 1024, NULL, 1, &task1_handle, 1);

  //Tạo task 2 (Độ ưu tiên cao hơn)
  xTaskCreatePinnedToCore(startTask2, "Task 2", 1024, NULL, 2, &task2_handle, 1);
}

void loop() {
  vTaskDelay(2000 / portTICK_PERIOD_MS);
  if(task2_handle != NULL){
    Serial.println("\n[He thong] Tam dung Task 2 ...");
    vTaskSuspend(task2_handle);
  }

  vTaskDelay(2000 / portTICK_PERIOD_MS);
  if(task2_handle != NULL){
    Serial.println("\n[He thong] Tiep tuc Task 2...");
    vTaskResume(task2_handle);
  }
}

