#include <avr/sleep.h> 
#include <avr/wdt.h> 
#include <avr/interrupt.h>

#define BUTTON_PIN 3   // ボタンピン（D2に変更）
#define INPUT_PIN A7   // 土壌センサ入力ピン
#define OUTPUT_PIN 2   // モーター出力ピン
#define LED_PIN 4   
volatile bool wakeUpFlag = false; // スリープ解除フラグ
int sensorValue = 0;   // 土壌センサの値
const int threshold = 350; // 土壌のしきい値

void setup() {
  Serial.begin(9600);

  pinMode(INPUT_PIN, INPUT);
  pinMode(OUTPUT_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP); // 内部プルアップを有効化
   pinMode(LED_PIN, OUTPUT);
  // 割り込み設定 (D2をボタン用に変更)
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), wakeUp, FALLING);
  digitalWrite(OUTPUT_PIN, LOW); // 初期状態はOFF
  digitalWrite(LED_PIN, LOW);    // LEDも消灯
  // ウォッチドッグタイマー設定（8秒）
  wdt_enable(WDTO_8S);

  // スリープモード設定
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
}

void loop() {
  sensorValue = analogRead(INPUT_PIN); // センサ値取得
  Serial.print("センサー値=");
  Serial.println(sensorValue);

  // 土壌センサーの値が閾値以下ならモーターON
  if (sensorValue < threshold) {
    digitalWrite(OUTPUT_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH); // LED点灯
    delay(10000); // モーターを3秒間動作
    digitalWrite(OUTPUT_PIN, LOW);
    digitalWrite(LED_PIN, LOW); // LED消灯
  }

  // ボタンが押された場合、モーターを一定時間動作
  if (wakeUpFlag) {
    wakeUpFlag = false; // フラグをリセット
    digitalWrite(OUTPUT_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH); // LED点灯
   
  }
  else{
    
    digitalWrite(OUTPUT_PIN, LOW);
     digitalWrite(LED_PIN, LOW); // LED消灯
  }

  // スリープモードに入る
  sleep_enable();
  wdt_reset();  // ウォッチドッグタイマーをリセット
  sleep_mode(); // スリープ
}

// 割り込みルーチン：ボタンが押されたときに呼び出される
void wakeUp() {
  wakeUpFlag = true; // フラグをセット
  sleep_disable();   // スリープ解除
}
