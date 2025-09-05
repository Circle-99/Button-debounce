// 定义三个开关位置的引脚 (请根据你的实际接线修改)
#define SWITCH_POS1 46
#define SWITCH_POS2 40
#define SWITCH_POS3 45


#define PWR_EN_PIN 2    // PWR_EN 引脚
#define KEY_DET_PIN 1   // KEY_DET 引脚
// 全局变量
volatile unsigned long lastInterruptTime = 0; // 最后一次中断时间
unsigned long debounceCheckTime = 0;          // 计划进行状态检查的时间
bool scheduledCheck = false;                  // 是否已计划进行检查
const unsigned long debounceDelay = 50;       // 消抖和状态稳定时间(毫秒)


// 统一的中断服务函数
void IRAM_ATTR switchPosISR() {
  unsigned long currentMicros = micros(); // 使用micros()获取更精确的时间

  // 简单的时间消抖：忽略短时间内连续发生的中断
  if (currentMicros - lastInterruptTime > debounceDelay * 1000) {
    // 标记需要检查，并设定一个未来的时间点来进行最终状态判定
    scheduledCheck = true;
    debounceCheckTime = millis() + debounceDelay; // 计划在‘debounceDelay’毫秒后检查
  }
  lastInterruptTime = currentMicros;
}


void setup() {
  //开机
  pinMode(PWR_EN_PIN, OUTPUT);
  pinMode(KEY_DET_PIN, INPUT_PULLUP); // 使用内部上拉电阻
  // 开机时设置PWR_EN为高电平，维持自锁
  digitalWrite(PWR_EN_PIN, HIGH);

  Serial.begin(115200);

  // 配置引脚为上拉输入模式（假设公共端接地）
  pinMode(SWITCH_POS1, INPUT_PULLUP);
  pinMode(SWITCH_POS2, INPUT_PULLUP);
  pinMode(SWITCH_POS3, INPUT_PULLUP);

  // 为所有三个引脚附加中断，监听下降沿
  attachInterrupt(digitalPinToInterrupt(SWITCH_POS1), switchPosISR, FALLING);
  attachInterrupt(digitalPinToInterrupt(SWITCH_POS2), switchPosISR, FALLING);
  attachInterrupt(digitalPinToInterrupt(SWITCH_POS3), switchPosISR, FALLING);

}


void loop() {
  unsigned long currentTime = millis();

  // 如果计划了检查，并且当前时间已经超过了计划的检查时间
  if (scheduledCheck && (currentTime >= debounceCheckTime)) {
    checkSwitchState(); // 执行最终的状态判定
    scheduledCheck = false; // 清除标志
  }

  // 主循环的其他任务
  // delay(10);
}

// 在主循环中安全地读取并判定最终的开关状态
void checkSwitchState() {
  // 读取所有三个引脚的电平
  int state1 = digitalRead(SWITCH_POS1);
  int state2 = digitalRead(SWITCH_POS2);
  int state3 = digitalRead(SWITCH_POS3);

  // 判定逻辑：只有一个引脚为低电平时才有效
  // 因为开关是单刀，理论上只会有一个位置接通（低电平）
  if (state1 == LOW && state2 == HIGH && state3 == HIGH) {
    Serial.println("开关已稳定切换到: 位置1");
    // 执行位置1的功能
  } 
  else if (state1 == HIGH && state2 == LOW && state3 == HIGH) {
    Serial.println("开关已稳定切换到: 位置2");
    // 执行位置2的功能
  } 
  else if (state1 == HIGH && state2 == HIGH && state3 == LOW) {
    Serial.println("开关已稳定切换到: 位置3");
    // 执行位置3的功能
  } 
  else {
    // 如果读到多个低电平（切换瞬间）或全部高电平（异常），则认为是无效状态或仍在切换中
    // Serial.println("切换中或无效状态...");
    // 可以选择什么都不做，等待下一次稳定状态
  }
}