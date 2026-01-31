#include <Arduino.h>

// Biến dùng chung (Cần bảo vệ)
static volatile uint32_t shared_counter = 0;
portMUX_TYPE spinlock = portMUX_INITIALIZER_UNLOCKED;

// Số lần lặp cực lớn để tốn thời gian
const int iterations = 1000000; 

// Task chạy trên Core 0
void taskCore0(void *parameter) {
    Serial.print("Task 0 is running on Core: ");
    Serial.println(xPortGetCoreID()); // In ra ID của Core đang chạy

    for (int i = 0; i < iterations; i++) {
        // --- VÙNG TỚI HẠN (Spinlock) ---
        portENTER_CRITICAL(&spinlock);
        shared_counter++;
        portEXIT_CRITICAL(&spinlock);
    }
    
    // Tự xóa mình sau khi xong việc
    vTaskDelete(NULL); 
}

// Task chạy trên Core 1
void taskCore1(void *parameter) {
    Serial.print("Task 1 is running on Core: ");
    Serial.println(xPortGetCoreID());

    for (int i = 0; i < iterations; i++) {
        portENTER_CRITICAL(&spinlock);
        shared_counter++;
        portEXIT_CRITICAL(&spinlock);
    }
    
    vTaskDelete(NULL);
}

void setup() {
    Serial.begin(115200);
    vTaskDelay(1000 / portTICK_PERIOD_MS);

    Serial.println("--- Dual Core Race ---");

    // Tạo Task và ghim cứng vào Core 0
    xTaskCreatePinnedToCore(
        taskCore0, "Task Core 0", 2048, NULL, 1, NULL, 0 // <--- Core 0
    );

    // Tạo Task và ghim cứng vào Core 1
    xTaskCreatePinnedToCore(
        taskCore1, "Task Core 1", 2048, NULL, 1, NULL, 1 // <--- Core 1
    );
}

void loop() {
    static bool finished = false;
    
    // In kết quả mỗi giây
    if (!finished) {
        Serial.printf("Counter: %u\n", shared_counter);
        
        // Nếu đếm đủ 2 triệu (1tr + 1tr), nghĩa là đua xong
        if (shared_counter >= 2 * iterations) {
            Serial.println("DA HOAN THANH! He thong da an toan.");
            finished = true;
        }
    }
    vTaskDelay(1000 / portTICK_PERIOD_MS);
}