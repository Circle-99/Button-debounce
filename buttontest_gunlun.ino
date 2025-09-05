#include <ESP32Encoder.h>

#define ESP_BOOT 0
#define KEY_DET_PIN 1
#define PWR_EN_PIN 2
#define PIN_A 9 
#define PIN_B 8
#define PIN_SW 6

ESP32Encoder encoder;  // 创建编码器对象
int lastGridCount = 0; // 记录上一次的格子计数（归一化后）
int lastRawCount = 0;  // 记录上一次的原始计数
unsigned long lastChangeTime = 0; // 记录上一次计数变化时间
const unsigned long debounceDelay = 100; // 延长消抖时间窗口到100ms
const int countThreshold = 4; // 要求原始计数变化达到4（1格）才触发

void setup() {
    pinMode(PWR_EN_PIN, OUTPUT);
    pinMode(KEY_DET_PIN, INPUT_PULLUP); // 使用内部上拉电阻
    digitalWrite(PWR_EN_PIN, HIGH);    // 开机时设置PWR_EN为高电平，维持自锁
    delay(1000);

    Serial.begin(115200);  // 启动串口，调试用
    // 手动启用内部上拉电阻
    pinMode(PIN_A, INPUT_PULLUP);
    pinMode(PIN_B, INPUT_PULLUP);
    encoder.attachFullQuad(PIN_A, PIN_B);  // A相连接GPIO9，B相连接GPIO8
    encoder.setFilter(1023);  // 最大滤波值以抑制抖动
    encoder.clearCount();  // 清零计数器
    pinMode(PIN_SW, INPUT_PULLUP);
}

void loop() {
    int currentCount = encoder.getCount();  // 获取当前计数
    int currentGridCount = currentCount / 4; // 每4个计数单位视为1格
    unsigned long currentTime = millis(); // 获取当前时间

    // 检测计数变化，要求原始计数变化达到4且在消抖时间窗口外
    if (abs(currentCount - lastRawCount) >= countThreshold && (currentTime - lastChangeTime) >= debounceDelay) {
        if (currentGridCount > lastGridCount) {
            Serial.println("down");  // 正向旋转一格
        } 
        else if (currentGridCount < lastGridCount) {
            Serial.println("up");  // 逆向旋转一格
        }
        // 调试用：打印原始计数和格子计数
        Serial.print("Count: ");
        Serial.print(currentCount);
        Serial.print(", Grid Count: ");
        Serial.println(currentGridCount);
        lastGridCount = currentGridCount;  // 更新上一次格子计数
        lastRawCount = currentCount;  // 更新上一次原始计数
        lastChangeTime = currentTime; // 更新变化时间
    }

    // 按钮检测逻辑（保持原样）
    static int lastSW = HIGH;
    int sw = digitalRead(PIN_SW);
    if (sw == LOW && lastSW == HIGH) {
        Serial.println("Switch Pressed");
        delay(50); // 原有消抖
    }
    lastSW = sw;

    delay(5);  // 保持5ms延时以维持高采样频率
}