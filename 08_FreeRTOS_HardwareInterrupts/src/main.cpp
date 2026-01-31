#include <Arduino.h>

//1. Cấu hình phần cứng
const int wheelSensorPin = 12; //Nút nhấn giả lập xung từ cảm biến Hall
const float wheelCircumference = 2.0; //Giả sử chu vi bánh xe là 2.0 mét

//2. Khai báo Queue Handle
QueueHandle_t pulseQueue;

//3. Hàm ngắt (ISR): Tăng số xung bánh xe
void IRAM_ATTR wheel_pulseISR(){
  // Debounce đơn giản để lọc nhiễu
  static uint32_t last_interrupt_time = 0;
  uint32_t interrupt_time = millis();

  if (interrupt_time - last_interrupt_time > 50){
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    uint8_t dummyData = 1; //Chỉ cần một con số tương trưng

    //---GỬI VÀO QUEUE TỪ ISR ----
    //  Lưu ý: Phải dùng hàm có đuôi "...FromISR"
    xQueueSendFromISR(pulseQueue, &dummyData, &xHigherPriorityTaskWoken);

    //Nếu việc gửi queue này đánh thức một task ưu tiên cao, hãy chuyển sang task đó ngay
    if(xHigherPriorityTaskWoken){
      portYIELD_FROM_ISR();
    } 
  }
  last_interrupt_time = interrupt_time;
}

//4. Task xử lý: Tính toán vận tốc mỗi 1 giây
void processTask(void *parameter){
  uint32_t pulse_count = 0;
  uint8_t receivedData;
  uint32_t last_calculation_time = 0;

  while(1){
    //Nhận dữ liệu từ Queue.
    //TImeout là 0 để không bị chặn lâu, nhưng chúng ta sẽ kiểm tra liên tục hoặc dùng cách khác.
    //CÁCH HAY HƠN: Dùng xQueueReceive để đếm từng xung.

    //Ở đây mình dùng timeout 1000ms. Trong 1000ms này, nếu có xung nó sẽ nhận ngay.
    //Nhưng để đếm tổng xung trong 1s chính xác, ta cần vòng lặp nhỏ hơn hoặc logic hơn.
    
    //LOGIC CHUẨN: Task chỉ việc nhận và đếm. Việc tính toán sẽ dựa trên thời gian thực
    if (xQueueReceive(pulseQueue, &receivedData, 1000/ portTICK_PERIOD_MS) == pdTRUE){
      pulse_count++;
    }

    //Kiểm tra xem đã hết 1 giây chưa để in thông báo
    if (millis() - last_calculation_time >= 1000){
      float speed = pulse_count * wheelCircumference; // m/s (Số xung trong 1 giây * chu vi)

      Serial.print("---Thong so ABS (Queue Mode) ---");
      Serial.printf("\nTong so xung (trong 1s qua): %u", pulse_count);
      Serial.printf("\nVan toc: %.2f m/s (%.2f k/m)", speed, speed * 3.6);
      
      //Reset biến đếm cho giây tiếp theo
      pulse_count = 0;
      last_calculation_time = millis();
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(wheelSensorPin, INPUT_PULLUP);
  
  //Tạo Queue: Chứa tối đa 200 xung (đủ cho đệm nếu Task xử lý chậm một chút)
  //Mỗi phần tử chỉ có 1 byte (uint8_t) vì ta chỉ cần tín hiệu đếm
  pulseQueue = xQueueCreate(200, sizeof(uint8_t));

  if (pulseQueue != NULL){
    attachInterrupt(digitalPinToInterrupt(wheelSensorPin), wheel_pulseISR, FALLING);
    
    //Task xử lý lấy dữ liệu từ Queue
    xTaskCreatePinnedToCore(processTask, "ABS_Queue", 2048, NULL, 2, NULL, 1);

    Serial.println("He thong ABS (Queue) da san sang ...");
  }else{
    Serial.println("Khong the tao Queue!");
  }
}

void loop(){
  
}