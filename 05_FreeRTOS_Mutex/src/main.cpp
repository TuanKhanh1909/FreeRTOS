#include <Arduino.h>

//1.Khai báo biến toàn cục (tài nguyên chung) và Handle Mutex
int shared_var = 0;
SemaphoreHandle_t xMutex;

//Task tăng giá trị biến chung
void incTask(void *parameter){
  while(1){
    //2. Cố gắng lấy Mutex, đợi tối đa 1000ms
    if(xSemaphoreTake(xMutex, 1000 / portTICK_PERIOD_MS) == pdTRUE){

      // --- VÙNG TỚI HẠN (CRITICAL SECTION) ---
      int local_var = shared_var;
      local_var++;
      vTaskDelay(random(10, 100) / portTICK_PERIOD_MS); //Giả lập xử lý nặng
      shared_var = local_var;

      Serial.printf("Task %s: shared_var = %d\n", (char *)parameter, shared_var);

      //3. Trả lại Mutex sau khi dùng xong
      xSemaphoreGive(xMutex);
    }else {
     Serial.printf("Task %s: Khong lay duoc Mutex!\n", (char *)parameter);
    }

    vTaskDelay(500 / portTICK_PERIOD_MS);
  }
}

void setup() {
  Serial.begin(115200);
  vTaskDelay(1000 / portTICK_PERIOD_MS);

  //4. Khởi tạo Mutex
  xMutex = xSemaphoreCreateMutex();

  if(xMutex != NULL){
    //Tạo 2 task cùng tranh giành 1 Mutex
    xTaskCreatePinnedToCore(incTask, "A", 2048, (void *)"A", 1, NULL, 1);
    xTaskCreatePinnedToCore(incTask, "B", 2048, (void *)"B", 1, NULL, 1);
  }
}

void loop() {
  // put your main code here, to run repeatedly:
}
