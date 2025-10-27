# Arduino 土壌湿度センサー + モーター制御 + スリープ機能 説明書

## 使用部品

* Arduino本体
* 土壌湿度センサー
* 小型水ポンプやモーター
* LED（動作確認用）
* 押しボタン

## 配線

| ピン | 接続                   |
| -- | -------------------- |
| A7 | 土壌湿度センサーのアナログ出力      |
| D2 | ボタン（内部プルアップ使用）       |
| D3 | モーター制御（リレーやトランジスタ経由） |
| D4 | LED                  |

> ※コードではボタンはD3と定義されていますが、割り込みは `digitalPinToInterrupt(BUTTON_PIN)` に対応するピンに設定してください。

## コード概要

### 1. 定義と初期化

```cpp
#define BUTTON_PIN 3
#define INPUT_PIN A7
#define OUTPUT_PIN 2
#define LED_PIN 4

volatile bool wakeUpFlag = false;
int sensorValue = 0;
const int threshold = 350;
```

* `wakeUpFlag` : ボタン押下でスリープ解除とモーター起動用フラグ
* `threshold` : 土壌湿度のしきい値（小さいほど乾燥）

### 2. setup()

```cpp
void setup() {
  Serial.begin(9600);
  pinMode(INPUT_PIN, INPUT);
  pinMode(OUTPUT_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), wakeUp, FALLING);
  digitalWrite(OUTPUT_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  wdt_enable(WDTO_8S);           // ウォッチドッグタイマー8秒
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
}
```

* ボタン割り込みを設定
* ウォッチドッグタイマーでスリープから8秒ごとに自動復帰
* スリープモードは最も省電力な `SLEEP_MODE_PWR_DOWN`

### 3. loop()

```cpp
void loop() {
  sensorValue = analogRead(INPUT_PIN);
  Serial.print("センサー値=");
  Serial.println(sensorValue);

  if (sensorValue < threshold) {
    digitalWrite(OUTPUT_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
    delay(10000);  // モーター10秒動作
    digitalWrite(OUTPUT_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
  }

  if (wakeUpFlag) {
    wakeUpFlag = false;
    digitalWrite(OUTPUT_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(OUTPUT_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
  }

  sleep_enable();
  wdt_reset();
  sleep_mode(); // 省電力スリープ
}
```

* 土壌湿度が閾値以下ならモーターON
* ボタン押下で手動ON
* 使用後はスリープに入ることで省電力化

### 4. 割り込み関数

```cpp
void wakeUp() {
  wakeUpFlag = true;
  sleep_disable();
}
```

* ボタン押下でスリープ解除とモーター起動フラグをセット

## 注意点・改善ポイント

1. **delay() の使用**

   * 現在 `delay(10000)` でモーターを10秒動かしていますが、この間スリープできないため消費電力が増えます。
   * タイマー割り込みで非同期制御にするとより省電力。
2. **ウォッチドッグタイマー**

   * WDTが8秒周期でスリープを解除します。自動水やりの間隔や省電力化に注意。
3. **ボタン割り込み**

   * D2/D3ピンの変更に注意。Arduino Unoでは `digitalPinToInterrupt()` が使えるピンに設定する必要があります。
4. **LED表示**

   * モーター動作中だけLED点灯、動作終了で消灯して確認用に便利。
