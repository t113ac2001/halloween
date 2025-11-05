// ----------------------------------------------------
// 👻 Spirit Jar Lamp - 修正版（亮時關燈、暗時亮燈）
// ----------------------------------------------------
const int RledPin = 9;
const int GledPin = 10;
const int BledPin = 11;
const int buttonPin = 7;
const int ldrPin = A0; // 光敏電阻輸入

bool spookyMode = false;
bool buttonPressed = false;
unsigned long pressStart = 0;
unsigned long lastBlink = 0;
int breathValue = 0;
int breathDirection = 1;

// 光線門檻值 (依實際測試微調)
int darkThreshold = 400;

void setup() {
  pinMode(RledPin, OUTPUT);
  pinMode(GledPin, OUTPUT);
  pinMode(BledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  unsigned long now = millis();
  int ldrValue = analogRead(ldrPin); // 感測亮度
  int buttonState = digitalRead(buttonPin);

  // 印出數值觀察用（開監視器可看到 0~1023）
  // Serial.println(ldrValue);

  // 🔄 這裡是重點！反轉亮度邏輯：
  // -> 若讀到的值「大於閾值」代表環境暗
  if (ldrValue > darkThreshold) {
    // 環境暗才啟動燈光
    handleButton(now, buttonState);
    if (spookyMode) spookyFlicker(now);
    else pumpkinBreathing(now);
  } else {
    // 有光時就關燈
    turnOffLEDs();
  }
}

// ----------------------------------------------------
void handleButton(unsigned long now, int buttonState) {
  if (buttonState == LOW && !buttonPressed) {
    buttonPressed = true;
    pressStart = now;
  }

  if (buttonState == HIGH && buttonPressed) {
    unsigned long pressTime = now - pressStart;
    buttonPressed = false;

    if (pressTime >= 500) spookyMode = false;  // 長按回到呼吸燈
    else spookyMode = !spookyMode;             // 短按切換模式
  }
}

// 🎃 橘色呼吸燈
void pumpkinBreathing(unsigned long now) {
  if (now - lastBlink > 20) {
    breathValue += breathDirection * 2;
    if (breathValue >= 255 || breathValue <= 0)
      breathDirection = -breathDirection;
    lastBlink = now;
  }

  int R = breathValue;
  int G = breathValue * 0.4;
  int B = 0;

  analogWrite(RledPin, 255 - R);
  analogWrite(GledPin, 255 - G);
  analogWrite(BledPin, 255 - B);
}

// 👻 詭異閃爍模式
void spookyFlicker(unsigned long now) {
  if (now - lastBlink > random(100, 400)) {
    lastBlink = now;
    int R = random(100, 255);
    int G = 0;
    int B = random(50, 255);
    analogWrite(RledPin, 255 - R);
    analogWrite(GledPin, 255 - G);
    analogWrite(BledPin, 255 - B);
  }
}

// 關燈
void turnOffLEDs() {
  analogWrite(RledPin, 255);
  analogWrite(GledPin, 255);
  analogWrite(BledPin, 255);
}
