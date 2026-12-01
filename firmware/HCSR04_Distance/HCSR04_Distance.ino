// HC-SR04 測距測試 - AMB82-mini
// 請依實際接線修改腳位編號（板子上印的數字）
const int TRIG_PIN = 2;
const int ECHO_PIN = 1;

const unsigned long TIMEOUT_US = 30000;  // 約 5 公尺的來回時間，超過就當作沒量到

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);
  delay(500);
  Serial.println("HC-SR04 test start");
}

float readDistanceCm() {
  // 送出 10us 的觸發脈波
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // 量 Echo 維持 HIGH 的時間
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, TIMEOUT_US);
  if (duration == 0) return -1;  // 逾時，沒收到回波

  // 音速約 343 m/s = 0.0343 cm/us，除以 2 是因為來回
  return duration * 0.0343 / 2.0;
}

void loop() {
  float d = readDistanceCm();
  if (d < 0) {
    Serial.println("Out of range / no echo");
  } else {
    Serial.print("Distance: ");
    Serial.print(d, 1);
    Serial.println(" cm");
  }
  delay(100);  // 兩次量測至少間隔 60ms，避免收到上一次的回波
}
