#include <Arduino.h>

const int buzzerPin = 4;  // 蜂鸣器黄线接 GPIO4

#define REST 0

// 低音区：简谱数字下面有点，表示低一个八度。
#define L1 175  // 低音 1 = F3
#define L2 196  // 低音 2 = G3
#define L3 220  // 低音 3 = A3
#define L4 233  // 低音 4 = Bb3
#define L5 262  // 低音 5 = C4
#define L6 294  // 低音 6 = D4
#define L7 330  // 低音 7 = E4

// 普通音区：1 = F。
#define M1 349   // 1 = F4
#define M2 392   // 2 = G4
#define M3 440   // 3 = A4
#define M4 466   // 4 = Bb4
#define M4S 494  // #4 = B4
#define M5 523   // 5 = C5
#define M6 587   // 6 = D5
#define M7 659   // 7 = E5

// 高音区，暂时备用。
#define H1 698  // 高音 1 = F5
#define H2 784  // 高音 2 = G5
#define H3 880  // 高音 3 = A5

// 按每分钟 102 个四分音符计算，并略微取整方便设置节奏。
const int E = 290;   // 八分音符
const int Q = 580;   // 四分音符（当前旋律未直接使用）
const int DQ = 870;  // 附点四分音符
const int H = 1160;  // 二分音符

// 使用 GPIO 高低电平和微秒延时，手动产生指定频率的方波。
void playTone(int frequency, int durationMs) {
  if (frequency == REST) {
    delay(durationMs);
    return;
  }

  const long period = 1000000L / frequency;
  const long halfPeriod = period / 2;
  const long cycles = static_cast<long>(frequency) * durationMs / 1000;

  for (long i = 0; i < cycles; ++i) {
    digitalWrite(buzzerPin, HIGH);
    delayMicroseconds(halfPeriod);
    digitalWrite(buzzerPin, LOW);
    delayMicroseconds(halfPeriod);
  }

  digitalWrite(buzzerPin, LOW);
}

// 每个音符发声约 85% 的时值，剩余时间作为音符间隔。
void playNote(int frequency, int durationMs) {
  const int soundTime = durationMs * 85 / 100;
  const int gapTime = durationMs - soundTime;

  playTone(frequency, soundTime);
  delay(gapTime + 30);
}

// 《兰花草》修正版主旋律。
// 重点：带下点的 6、7、5 分别使用 L6、L7、L5。
const int melody[] = {
    // 我从山中来，带来兰花草
    L6, M3, M3, M3, M3, M2,
    M1, M2, M1, L7, L6,

    // 种在小园中，希望花开早
    M6, M6, M6, M6, M6, M5,
    M3, M5, M5, M4S, M3,

    // 一日看三回
    M3, M6, M6, M5, M3, M2,

    // 看得花时过
    M1, M2, M1, L7, L6, M3,

    // 兰花却依然
    M3, M1, M1, L7, L6, M3,

    // 苞也无一个
    M2, M1, L7, L5, L6,

    // 第二段：转眼秋天到，移兰入暖房
    L6, M3, M3, M3, M3, M2,
    M1, M2, M1, L7, L6,

    // 朝朝频顾惜，夜夜不相忘
    M6, M6, M6, M6, M6, M5,
    M3, M5, M5, M4S, M3,

    // 但愿花开早
    M3, M6, M6, M5, M3, M2,

    // 能将宿愿偿
    M1, M2, M1, L7, L6, M3,

    // 满庭花簇簇
    M3, M1, M1, L7, L6, M3,

    // 开得许多香
    M2, M1, L7, L5, L6,
};

const int durations[] = {
    // 我从山中来，带来兰花草
    E, E, E, E, DQ, E,
    E, E, E, E, H,

    // 种在小园中，希望花开早
    E, E, E, E, DQ, E,
    E, E, E, E, H,

    // 一日看三回
    E, E, E, E, DQ, E,

    // 看得花时过
    E, E, E, E, DQ, E,

    // 兰花却依然
    E, E, E, E, DQ, E,

    // 苞也无一个
    E, E, E, E, H,

    // 第二段：转眼秋天到，移兰入暖房
    E, E, E, E, DQ, E,
    E, E, E, E, H,

    // 朝朝频顾惜，夜夜不相忘
    E, E, E, E, DQ, E,
    E, E, E, E, H,

    // 但愿花开早
    E, E, E, E, DQ, E,

    // 能将宿愿偿
    E, E, E, E, DQ, E,

    // 满庭花簇簇
    E, E, E, E, DQ, E,

    // 开得许多香
    E, E, E, E, H,
};

constexpr size_t melodyLength = sizeof(melody) / sizeof(melody[0]);
constexpr size_t durationsLength = sizeof(durations) / sizeof(durations[0]);
static_assert(melodyLength == durationsLength,
              "melody 和 durations 的元素数量必须相同");

void setup() {
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);
}

void loop() {
  for (size_t i = 0; i < melodyLength; ++i) {
    playNote(melody[i], durations[i]);
  }

  delay(3000);
}
