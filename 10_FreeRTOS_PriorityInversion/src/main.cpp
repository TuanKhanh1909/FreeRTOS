#include <Arduino.h>

//1. Cấu hình
//Nếu dùng Semaphore (xSemaphoreCreateBinary), lỗi sẽ xảy ra.
//Nếu dùng Mutex (xSemaphoreCreateMutex), lỗi sẽ được sửa nhờ Priority Inhenritance.
SemaphoreHandle_t lockHandle;
//Task L (Low Priority)
void taskL(void *parameter){
  while(1){
    //Lấy khóa và giả vờ làm việc nặng
    xSemaphoreTake(lockHandle, portMAX_DELAY);
    Serial.println("Task L: Da lay khoa -> Dang lam viec (CRITICAL)...");

    //Giữ khóa thật lâu (3 giây) để chọc tức Task H
    //Trong lúc này, Task M sẽ cố chen ngang
    for (int i = 0; i < 3000; i++){
      //Tốn CPU để giả lập xử lý (Không dùng vTaskDelay để không nhường CPU)
      for (int j = 0; i < 1000; i++)
      {
        asm("nop");
      }
    }
    Serial.println("Task L: Xong viec - > Tra khoa.");
    xSemaphoreGive(lockHandle);

    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

//Task M (Medium Priority)
void taskM(void *parameter){
  while(1){
    //Task này chỉ chạy tốn CPU để phá đám
    //Nó không cần khóa, chỉ cần chạy là đủ chặn task L (nếu không có Inheritance)
    vTaskDelay(500 / portTICK_PERIOD_MS);

    Serial.println("Task M: Dang chay pha dam (Busy Wait)...");
    long start = millis();
    while (millis() - start < 1000){
      //Chiếm dụng CPU trong 1 giây
    }
    Serial.println("Task M: Nghi giai lao.");
  }
}
// Task H (High Priority)
void taskH(void *parameter) {
    while (1) {
        vTaskDelay(500 / portTICK_PERIOD_MS); // Đợi Task L chạy trước lấy khóa
        
        Serial.println("Task H: Thuc day -> Doi lay khoa...");
        // Cố lấy khóa (đang bị Task L giữ)
        long startWait = millis();
        xSemaphoreTake(lockHandle, portMAX_DELAY);
        
        // Nếu in ra dòng này nghĩa là đã lấy được
        Serial.printf("Task H: DA LAY DUOC KHOA! (Mat %ld ms)\n", millis() - startWait);
        xSemaphoreGive(lockHandle);
        
        vTaskDelay(2000 / portTICK_PERIOD_MS);
    }
}

void setup() {
    Serial.begin(115200);
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    
    // --- QUAN TRỌNG: Chọn loại khóa ---
    // lockHandle = xSemaphoreCreateBinary(); // <--- Sẽ bị lỗi Priority Inversion
    // xSemaphoreGive(lockHandle); // Binary cần give lần đầu
    
    lockHandle = xSemaphoreCreateMutex();     // <--- Có Priority Inheritance -> AN TOÀN

    // Tạo 3 Task với độ ưu tiên: L=1, M=2, H=3
    xTaskCreatePinnedToCore(taskL, "Task L", 2048, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(taskM, "Task M", 2048, NULL, 2, NULL, 1);
    xTaskCreatePinnedToCore(taskH, "Task H", 2048, NULL, 3, NULL, 1);
}

void loop() {}