#include <Arduino.h>

void memoryTask(void *parameter){
  int a[500];
  a[0] = 5;
  for (int i = 0; i < 500; i++){
    a[i] = i;
  }
    while (1)
    {
      // 1. Kiểm tra lượng Heap còn lại của toàn hệ thống
      size_t freeHeap = xPortGetFreeHeapSize();

      // 2.Kiểm tra (High water mark) của Stack Task này
      // Trả về số byte nhỏ nhất từng còn trống trong Stack kể từ khi Task chạy
      UBaseType_t stackHighWaterMark = uxTaskGetStackHighWaterMark(NULL);
      Serial.print("Free Heap: ");
      Serial.print(freeHeap);
      Serial.print("bytes | Task Stack High Water Mark: ");
      Serial.println(stackHighWaterMark);

      vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

void setup() {
  Serial.begin(115200);
  vTaskDelay(1000 / portTICK_PERIOD_MS);

  //Tạo task với 2048 bytes stack
  xTaskCreatePinnedToCore(memoryTask, "Memory Task", 2048, NULL, 1, NULL, 1);
}

void loop() {
  // put your main code here, to run repeatedly:
}

