#include <Arduino.h>

void toggleLed(void *parameter){
  pinMode(2, OUTPUT);
  while(1){
    digitalWrite(2, HIGH);
    printf("On\n");
    vTaskDelay(500 / portTICK_PERIOD_MS);
    digitalWrite(2, LOW);
    printf("Off\n");
    vTaskDelay(500 / portTICK_PERIOD_MS);
  }
}

void setup() {
  Serial.begin(115200);

  //Tao tak trong FreeRTOS
  xTaskCreatePinnedToCore(
      toggleLed,    // Tên hàm thực hiện task
      "Toggle LED", // Tên dặt cho task (để debug)
      1024,         // Kích thước Stack (tính bằng byte trên ESP32)
      NULL,         // Tham số truyền vào task
      1,            // Độ ưu tiên của task (1 là thấp)
      NULL,         // Task handle
      1       // Chạy trên Core nào của ESP32 (Thường là core 1 - app_cpu)

  );

}

void loop() {
 
}