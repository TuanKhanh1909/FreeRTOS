#include <Arduino.h>

//1. Khai báo Handle cho Timer
TimerHandle_t xAutoReLoadTimer;
TimerHandle_t xOneShotTimer;

//2. Hàm Callback: Sẽ được gọi mỗi khi Timer hết hạn
//Lưu ý: Không dùng vTaskDelay ở đây!
void myTimerCallback(TimerHandle_t xTimer){
  static bool ledState = LOW;
  ledState = !ledState;
  digitalWrite(2, ledState);

  Serial.println(ledState ? "ON" : "OFF");
}

//3. Callback cho Timer 2: Cú nổ sau 3 giây (One-shot)
void boomTimerCallback(TimerHandle_t xTimer){
  Serial.println("\n*************");
  Serial.println("BOOM! 3 second passed");
  Serial.println("******************");
}

void setup() {
  Serial.begin(115200);
  pinMode(2, OUTPUT);
  vTaskDelay(1000 / portTICK_PERIOD_MS);

  Serial.println("---Hệ thống chạy 2 Timer song song---");
  Serial.println("Go chu 's' de kich hoat Timer Boom (One-shot)");

  //4. Khởi tạo Auto-reload Timer
  xAutoReLoadTimer = xTimerCreate(
      "My Timer",         // Tên Timer
      pdMS_TO_TICKS(500), // Chu ký (500)
      pdTRUE,             // pdTRUE = Auto-reload, pdFALSE = One-shot
      (void *)0,          // ID của Timer (dùng nếu chung 1 callback)
      myTimerCallback     // Tên hàm Callback
      );

      //5. Khởi tạo One_shot Timer (chu kỳ 3000ms)
      xOneShotTimer = xTimerCreate(
        "Boom Timer", 
        pdMS_TO_TICKS(3000),
        pdFALSE, //Chạy 1 lần r dừng
        (void *) 1,
        boomTimerCallback
      );
      if (xAutoReLoadTimer != NULL){
        //4. Bắt đầu chạy Timer
        //Tham số 0 có nghĩa là không đợi nếu lệnh gửi tới Timer Task bị đầy
        xTimerStart(xAutoReLoadTimer, 0);
      }
}

void loop() {
  // 7. Kiểm tra Serial để kích hoạt One-shot Timer
  if (Serial.available() > 0){
    char incomingChar = Serial.read();
    if(incomingChar == 's'){
      Serial.println("\n[He thong] Da nhan 's'! Dang dem nguoc 3 giay...");
      //Bắt đầu (hoặc reset) Timer Boom
      xTimerStart(xOneShotTimer, 0);
    }
  }
  vTaskDelay(10 / portTICK_PERIOD_MS);
}
