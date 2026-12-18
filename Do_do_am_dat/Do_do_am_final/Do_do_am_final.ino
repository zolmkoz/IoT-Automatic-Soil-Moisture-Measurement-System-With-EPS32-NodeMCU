#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// Nên tách các dòng dưới sang file secrets.h và thêm vào .gitignore
char auth[] = "YOUR_BLYNK_AUTH_TOKEN";
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

const int SOIL_PIN = 34;     // Chân Input-only đọc cảm biến độ ẩm
const int PUMP_PIN = 26;     // Chân Output điều khiển relay/bơm (đổi theo mạch thực tế)

// Hiệu chỉnh theo giá trị thực tế đo trên Serial Monitor
const int DRY_VALUE = 3500;  // Giá trị khi cảm biến khô
const int WET_VALUE = 1200;  // Giá trị khi cảm biến ướt

BlynkTimer timer;
bool autoMode = true;
int dryThreshold = 30;       // Ngưỡng % độ ẩm tự động bật bơm

// Nút bấm thủ công trên Virtual Pin V1
BLYNK_WRITE(V1) {
  int pumpState = param.asInt();
  if (!autoMode) {
    digitalWrite(PUMP_PIN, pumpState);
  }
}

// Nút chuyển Auto (1) / Manual (0) trên Virtual Pin V2
BLYNK_WRITE(V2) {
  autoMode = param.asInt();
}

void sendSensor() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(SOIL_PIN);
    delay(5);
  }
  int rawValue = sum / 10;

  // Map từ khô (0%) đến ướt (100%) và giới hạn trong khoảng 0-100
  int percent = map(rawValue, DRY_VALUE, WET_VALUE, 0, 100);
  percent = constrain(percent, 0, 100);

  Serial.printf("Raw: %d | Soil Moisture: %d%%\n", rawValue, percent);
  Blynk.virtualWrite(V0, percent);

  // Logic tự động tưới
  if (autoMode) {
    if (percent < dryThreshold) {
      digitalWrite(PUMP_PIN, HIGH);
    } else if (percent > dryThreshold + 20) { // Trễ (hysteresis) để bơm không đóng/ngắt liên tục
      digitalWrite(PUMP_PIN, LOW);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, LOW);

  Blynk.begin(auth, ssid, password, IPAddress(192, 168, 1, 5), 8080);
  timer.setInterval(1000L, sendSensor);
}

void loop() {
  Blynk.run();
  timer.run();
}
