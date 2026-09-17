// ============================================================
//  초음파 거리계 기본 예제 (Arduino UNO R3 + HC-SR04)
//  ------------------------------------------------------------
//  배선:  HC-SR04  VCC → 5V,  GND → GND,  TRIG → D9,  ECHO → D10
//  시리얼 형식(Arduino → p5.js):  "23.5\n"   ← 거리(cm) 한 줄에 하나
//                                 "-1\n"     ← 측정 실패(범위 밖)
//  전송 주기: 약 100ms (초당 10회)
//
//  사용 순서:
//   1. 업로드 후 아두이노 IDE의 시리얼 모니터를 반드시 닫기
//   2. Chrome/Edge에서 ultrasonic_basic.html 열기
//   3. 화면 클릭 → 포트 선택
// ============================================================

#define TRIG_PIN 9     // 초음파 트리거 핀 (소리 쏘기)
#define ECHO_PIN 10    // 초음파 에코 핀   (메아리 받기)

const int  SAMPLES    = 5;       // 중앙값 필터에 쓸 샘플 개수 (튀는 값 제거)
const long TIMEOUT_US = 25000;   // 25ms = 약 4m 까지만 기다림

// 초음파 1회 측정 → cm 반환 (실패 시 -1)
float measureOnce() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);   // 10µs 동안 초음파 발사
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long t = pulseIn(ECHO_PIN, HIGH, TIMEOUT_US);   // 메아리가 돌아올 때까지 걸린 시간(µs)
  if (t == 0) return -1;                          // 타임아웃 = 범위 밖

  // 소리 속도 0.0343 cm/µs, 왕복이므로 2로 나눔
  return t * 0.0343 / 2.0;
}

// 5번 재서 가운데 값만 쓰기 → 초음파 특유의 튀는 값을 걸러냄
float measureMedian() {
  float v[SAMPLES];
  int n = 0;
  for (int i = 0; i < SAMPLES; i++) {
    float d = measureOnce();
    if (d > 0) v[n++] = d;
    delay(10);                     // 연속 발사 시 서로 간섭하지 않게 잠깐 쉼
  }
  if (n == 0) return -1;

  // 간단한 버블 정렬 (샘플이 5개뿐이라 충분)
  for (int i = 0; i < n - 1; i++)
    for (int j = 0; j < n - 1 - i; j++)
      if (v[j] > v[j + 1]) { float tmp = v[j]; v[j] = v[j + 1]; v[j + 1] = tmp; }

  return v[n / 2];                 // 가운데 값
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  float cm = measureMedian();
  Serial.println(cm, 1);           // 소수점 1자리, 예: "23.5"
  delay(50);                       // 위 측정 시간(~50ms)과 합쳐 약 100ms 주기
}
