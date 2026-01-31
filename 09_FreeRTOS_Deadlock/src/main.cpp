#include <Arduino.h>

SemaphoreHandle_t mutex1;
SemaphoreHandle_t mutex2;

void task1(void *parameter){
  while(1){
    //---TUÂN THỦ THỨ TỰ: Lấy 1 trước, rồi đến 2 ---

    //1. Lấy Mutex 1
    xSemaphoreTake(mutex1, portMAX_DELAY);
    Serial.println("Task 1: Da lay Mutex 1");

    //Giả lập xử lý để tạo cơ hội cho Task 2 chạy (nếu có thể)
    vTaskDelay(100 / portTICK_PERIOD_MS);

    Serial.println("Task 1: Dang doi Mutex 2...");
    
    //2. Lấy Mutex 2
    xSemaphoreTake(mutex2, portMAX_DELAY);

    //--- VÙNG TỚI HẠN (Có cả 2 khóa) ---
    Serial.println("Task 1: Da lay duoc ca 2 Mutex -> An toi (Xong viec)");

    //3. Trả khóa (Thứ tự trả không quan trọng, nhưng thường trả ngược lại)
    xSemaphoreGive(mutex2);
    xSemaphoreGive(mutex1);

    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

void task2(void *parameter){
 while (1) {
    // --- SỬA ĐỔI QUAN TRỌNG Ở ĐÂY ---
    // Trước đây: Lấy 2 trước -> Gây Deadlock
    // Bây giờ: Tuân thủ thứ tự -> Phải lấy Mutex 1 trước, y hệt Task 1
    
    // 1. Cố gắng lấy Mutex 1
    xSemaphoreTake(mutex1, portMAX_DELAY);
    Serial.println("Task 2: Da lay Mutex 1");

    vTaskDelay(100 / portTICK_PERIOD_MS);

    Serial.println("Task 2: Dang doi Mutex 2...");
    
    // 2. Lấy Mutex 2
    xSemaphoreTake(mutex2, portMAX_DELAY);
    
    // --- VÙNG TỚI HẠN ---
    Serial.println("Task 2: Da lay duoc ca 2 Mutex -> An toi (Xong viec)");
    
    // 3. Trả khóa
    xSemaphoreGive(mutex2);
    xSemaphoreGive(mutex1);
    
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}
void setup() {
  Serial.begin(115200);
  vTaskDelay(1000 / portTICK_PERIOD_MS);

  mutex1 = xSemaphoreCreateMutex();
  mutex2 = xSemaphoreCreateMutex();

  //Tạo 2 Task chạy song song trên Core 1
  xTaskCreatePinnedToCore(task1, "Task 1", 2048, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(task2, "Task 2", 2048, NULL, 1, NULL, 1);

}

void loop() {
  // put your main code here, to run repeatedly:
}

