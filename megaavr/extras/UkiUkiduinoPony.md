# UkiUkiduino Pony

**Pro Micro 互換機 — AVR64DU32 / USB-C**

UkiUkiduino Pony は、UkiUkiduino シリーズの第二機種で、SparkFun Pro Micro と同じフォームファクタを  
USB ネイティブな AVR `AVR64DU32` で再設計したボードです。  
MCU・クロック・USB・書き込み方式・オンボード LED / ボタンの API は UkiUkiduino と共通で、  
ピン配置とフォームファクタを Pro Micro(ATmega32U4 版)に合わせてあります。  
電源は USB-C のほか、Pro Micro の RAW にあたる **VIN ピン**からも供給できます(5 V レギュレータ搭載)。  
旧称は「UkiUkiduino ProMicro」/「UkiUkimicro」です。  

このページは UkiUkiduino Pony 専用のドキュメントです。コア全体の概要・インストール・共通 API は [README](../../README.md) を参照してください。  
**状態: 製造準備中(基板 Rev.0.2)** 基板の到着後に実機確認を行います。回路図・基板データは [hardware/UkiUkiduinoPony](../../hardware/UkiUkiduinoPony) にあります。  

---

## 概要

| 項目 | 値 |
|------|----|
| フォームファクタ | Pro Micro 互換(35.0 × 17.8 mm、12 ピン × 2 列、USB-C 側に 2 mm 延長) |
| MCU / クロック / USB | UkiUkiduino と同一(AVR64DU32、内蔵 24 MHz、USB 2.0 FS) |
| 電源 | USB-C(5 V)または **VIN ピン**(ダイオード + 5 V LDO)。I/O は 5 V |
| オンボード LED | フルカラー LED(WS2812B、`LED_BUILTIN` = **D13**)、RX / TX LED(D17 / D30、負論理)、電源 LED(白) |
| オンボードボタン | `BTN_BUILTIN` = **D32**(押下 = HIGH) |
| 書き込み | USB ブートローダー / UPDI(4 ピン UPDI ヘッダ: RESET / +5V / GND / UPDI) |

> Pro Micro と同じ RX / TX LED(D17 / D30)を搭載し、USB シリアルの送受信で点灯します。  
> `LED_BUILTIN` は Uno 形の UkiUkiduino と同じ **D13**(HIGH で点灯)です。  
> ヘッダの並びは Pro Micro と同じで、RAW の位置が **VIN**、VCC の位置が **+5V** です。


---

## ピンマッピング

Pro Micro(SparkFun / ATmega32U4)と同じ番号付けです。D11 / D12 は存在しません。  
A0〜A3 は D18〜D21 を兼ね、その他のデジタルピンはアナログ A6〜A19 を兼ねます(A4 / A5 はありません)。  

| ピン名 | MCU | 別名 | ADC ch | 主な機能 |
|--------|-----|-----|--------|----------|
| D0 | PA5 | A11 | AIN25 | **RX**(Serial1) / **MOSI**(SPI1) |
| D1 | PA4 | A12 | AIN24 | **TX**(Serial1) / **MISO**(SPI1) |
| D2 | PA2 | A13 | AIN22 | **SDA**(I2C) |
| D3 | PA3 | A14 | AIN23 | **SCL**(I2C) / PWM(TCB1、既定の出口) |
| D4 | PC3 | A6 | AIN31 | PWM(TCB1 → CCL LUT1 経由) / AC0 AINP4 |
| D5 | PD0 | A15 | AIN0 | PWM / CCL(LUT2-IN0) |
| D6 | PD1 | A7 | AIN1 | PWM / CCL(LUT2-IN1) |
| D7 | PA6 | A16 | AIN26 | PWM(TCB1 → CCL LUT0 経由) / XCK(Serial1) / SCK(SPI1) |
| D8 | PA7 | A8 | AIN27 | XDIR(Serial1) / AC0 OUT / EVOUTA / CLKOUT |
| D9 | PD2 | A9 | AIN2 | PWM / CCL(LUT2-IN2) / AC AINP0 / EVOUTD |
| D10 | PD3 | A10 | AIN3 | PWM / CCL(LUT2-OUT) / AC AINN0 |
| D14 | PD5 | A17 | AIN5 | PWM / **MISO**(SPI) |
| D15 | PD6 | A18 | AIN6 | **SCK**(SPI) / TX(Serial2) |
| D16 | PD4 | A19 | AIN4 | PWM / **MOSI**(SPI) |
| A0 | PD7 | D18 | AIN7 | **A0** / SPI ハードウェア SS / RX(Serial2) / VREFA |
| A1 | PF1 | D19 | AIN17 | **A1** / CCL(LUT3-IN1) |
| A2 | PF2 | D20 | AIN18 | **A2** / CCL(LUT3-IN2) / EVOUTF |
| A3 | PF3 | D21 | AIN19 | **A3** / CCL(LUT3-OUT) |
| D13 | PF5 | — | — | **LED_BUILTIN**(フルカラー LED の状態ピン。物理ピンなし・基板上は未接続) |
| D17 | PA0 | — | — | **LED_BUILTIN_RX**(RX LED、負論理、物理ピンなし) |
| D30 | PA1 | — | — | **LED_BUILTIN_TX**(TX LED、負論理、物理ピンなし) |
| D32 | PF0 | — | — | **BTN_BUILTIN**(物理ピンなし) / CCL(LUT3-IN0) |
| — | PF4 | — | — | フルカラー LED のデータ線(Dn 番号なし。D13 への書き込みに連動) |

> D17(RX LED)/ D30(TX LED)は Pro Micro と同じ番号・同じ負論理(LOW で点灯)です。D31 はありません。  
> `TXLED0` / `TXLED1` / `RXLED0` / `RXLED1` / `TX_RX_LED_INIT` も Pro Micro と同じ意味で使えます。  

> **D3 / D4 / D7 の PWM は択一**です(UkiUkiduino の D3 / D4 / D7 と同じ仕組み)。  
> 最後に `analogWrite()` したピンが出口になり、`tone()` 実行中は 3 本とも停止します。  
> Pro Micro 本来の PWM ピン(D3 / D5 / D6 / D9 / D10)はすべて使え、さらに D4 / D7 / D14 / D16 が加わります。  
>  
> **Pro Micro に AREF 専用ピンはありません。** 外部基準電圧を使う場合は A0(PD7 = VREFA)に入力し、  
> その間 A0 / SPI SS / Serial2 RX は使えません。  
>  
> オンボード LED は D13 への digitalWrite に連動します。D13(PF5)自体はどこにも配線されていない  
> 「状態ピン」で、コアがその出力値を読み取ってフルカラー LED(データ線 PF4)へ送信します。  
>  
> CustomLogic の第 2 ユニット(CustomLogic1 = LUT3)は IN0 がオンボードボタン(D32)、IN1 / IN2 が  
> A1 / A2、出力が A3 です。  

---

### シリアルポート

| オブジェクト | 実体 | ピン | 備考 |
|--------------|------|------|------|
| `Serial` | USB CDC | USB-C | シリアルモニタ(仮想 COM)。送受信で TX / RX LED が点灯 |
| `Serial1` | USART0 | D0(RX) / D1(TX) | Pro Micro 互換ハードウェア UART |
| `Serial2` | USART1 | A0(RX) / D15(TX) | 追加 UART。SPI の SCK / SS と共用(排他) |

> Serial1 は XCK(D7) / XDIR(D8) と併用して **RS-485 の方向制御や SPI ホストモード(SPI1)にも対応**。  
>  
> 通信速度は 2400bps から 1000000bps までが安定領域です。  
> 動作クロックを落とす場合上限は下がります。  

---

### SPI

| 信号 | SPI | SPI1(USART0) |
|------|------|------|
| MOSI | D16 | D0 |
| MISO | D14 | D1 |
| SCK | D15 | D7 |
| SS | A0(D18) | なし |

> **クライアント(受信側)動作:** ハードウェア SS が A0 に出ているため、  
> 付属の **SPISlave ライブラリ**(ESP8266 互換 API)で SPI スレーブとしても動作できます。  
> その間 A0 ピンは SS 入力となり、GPIO / Serial2 / AREF とは排他です。  
>  
> 詳細は [libraries/SPISlave](../libraries/SPISlave/README.md) を参照。  

---

### I2C(Wire)

| 信号 | ピン |
|------|------|
| SDA | D2 |
| SCL | D3 |

> Pro Micro と同じ D2 / D3 に配置されています。**Uno 形 UkiUkiduino(A4 / A5)とは異なります。**  
> Wire と Serial1 / Serial2 / SPI はピンを共有しないので、すべて同時に使えます。  
>  
> 基板上に I2C のプルアップ抵抗はありません。`Wire.begin()` で SDA/SCL の内蔵プルアップ(約 20 kΩ)が有効になり、`Wire.end()` で解除されます(Pro Micro と同じ動作)。  
> 内蔵プルアップは弱いため、配線が長い場合・デバイスが多い場合・400 kHz で使う場合は、SDA/SCL と +5V の間に外付けのプルアップ抵抗(4.7 kΩ 程度)を追加してください。  
> 内蔵プルアップを使わない場合は、Pro Micro と同じく `Wire.begin()` の後で `digitalWrite(SDA, LOW); digitalWrite(SCL, LOW);` を実行します。  
> 3.3 V にプルアップされた I2C バスへ接続する場合は、バスの電圧が 3.3 V を超えないよう無効にしてください。  

---

### PWM(`analogWrite()`)

- **D5 / D6 / D9 / D10 / D14 / D16** - TCA0(D14 / D16 は SPI と排他)
- **D3 / D4 / D7** - TCB1 の 8bit PWM 波形を直接または LUT 経由で出力(排他使用)
- Pro Micro の PWM ピン(D3 / D5 / D6 / D9 / D10)はすべて再現されています。

> `tone()` は TCB1 を使うため、実行中は D3 / D4 / D7 の PWM が停止します(TCA0 側は継続)。  

---

### アナログ入力

- 10-bit ADC
- Pro Micro ヘッダの **A0–A3**(= D18–D21)
- 各デジタルピンも ADC チャネルを持ち、A6–A19 として参照可能(A4 / A5 はありません)
- `vddRead()` で電源電圧(10 mV 単位、5.00 V → 500)、`tempCRead()` / `tempFRead()` でチップ内蔵温度センサ(0.1 度単位)を読めます。いずれも目安の値です(詳細は [Ref_Analog.md](Ref_Analog.md))。

---

### クロック出力(CLKOUT)

- メインクロック(CLK_PER)を **D8** へ出力できます(ClockOut ライブラリ)。D8 は AC0 出力・EVOUTA と共用です。

---

## 電源

+5V 系統には 2 つの入力があります。

- **USB-C(5 V)**: VBUS は理想ダイオード IC(CH213K、電流制限約 1.3 A、逆流阻止)を通して +5V になります。
- **VIN ピン**(Pro Micro の RAW の位置): ショットキーダイオード(B5819W、逆接続保護)と 5 V LDO  
  (SPX3819M5-L-5-0、最大 500 mA・入力最大 16 V)を通して +5V になります。
  - 入力は **6〜9 V を推奨**(上限の目安 12 V)。ダイオードと LDO の電圧降下があるため、5 V を得るには約 6 V 以上が必要です。
  - LDO は小型パッケージ(SOT-23-5)のため、VIN が高いほど取り出せる電流が発熱で制限されます。  
    損失はおよそ (VIN − 5.4 V) × 負荷電流 です。データシートの熱抵抗(191 °C/W)から計算した目安は、  
    周囲 40 °C で 7 V: 約 250 mA / 9 V: 約 120 mA / 12 V: 約 60 mA までです(計算値。実機での測定値ではありません)。
- USB と VIN を同時に接続しても、CH213K が USB 側への逆流を防ぐため問題ありません。
- **+5V ピン**(Pro Micro の VCC の位置)は +5V 系統そのもので、MCU の VDD に直結しています。  
  ここへ外部 5 V を直接供給することもできますが、**5.5 V を超える電圧を加えないでください**(MCU の絶対最大定格)。
- 3.3 V 出力はありません(USB 用の 3.3 V は MCU 内蔵レギュレータが VUSB ピンに生成します)。

---

## LED とスイッチ

| 部品 | 接続 | 用途 |
|------|------|------|
| **LED_BUILTIN** | **D13**(Active-HIGH) | ユーザー用フルカラー LED(WS2812B) |
| **LED_BUILTIN_RX** | D17(Active-LOW) | USB シリアル受信表示(RX LED、赤) |
| **LED_BUILTIN_TX** | D30(Active-LOW) | USB シリアル送信表示(TX LED、赤) |
| 電源 LED | +5V | 通電表示(白) |
| **BTN_BUILTIN** | **D32**(Push-HIGH) | ユーザー用ボタン |
| リセット | RESET | ボタン(ダブルタップでブートローダ) |

> `setBLEDColor()` による色・明るさ指定、`digitalWrite(LED_BUILTIN, HIGH/LOW)` による点灯・消灯、  
> ブートローダ DFU 時の黄色ブレス点灯は UkiUkiduino と同一です。  
> UkiUkiduino ライブラリのサンプル(BLEDColorCycle 等)はそのまま動作します。  
>  
> `LED_BUILTIN`(D13)と `BTN_BUILTIN`(D32)の番号は Uno 形の UkiUkiduino と共通です。  
>  
> **RX / TX LED** の動作は Wazamono Tachi(および ATmega32U4 の Pro Micro / Leonardo)と同じです。  
> USB シリアル(`Serial`)でデータを受信すると RX LED、送信すると TX LED が点灯し、最後の送受信から  
> 約 100 ms 後に消灯します(通信が続いている間は点灯したまま)。ケーブルを抜く・PC がスリープする  
> などで USB バスが止まったときは、その時点で消灯します。Serial1 / Serial2 の通信では点灯しません。  
> スケッチから `digitalWrite(LED_BUILTIN_RX, LOW)` や `TXLED1` で直接点灯させることもできますが、  
> USB 通信中は自動点灯・消灯と重なります。  


---

## 書き込み

- USB ブートローダ(USB-CDC / STK500v1)。RESET ダブルタップでブートローダに入り、フルカラー LED が黄色にブレス点灯します。
- ブートローダ書き換えは基板端の 4 ピン UPDI ヘッダ(RESET / +5V / GND / UPDI)から UPDI プログラマで行います。
- ヘッダの RST ピンとリセットボタンは 330 Ω を介して MCU の RESET に接続されています(UPDI ヘッダの RESET は MCU に直結)。

---

## ソフトウェア互換性(Pro Micro)

- ピン番号・`LED_BUILTIN` / `BTN_BUILTIN`・`Serial` / `Serial1` の意味は Pro Micro と揃えてあるので、  
  多くのスケッチは無改変で動きます。  
- `A6`〜`A10` は Pro Micro と同じ物理ピン(D4 / D6 / D8 / D9 / D10)を指します。  
- ボード判定は `#if defined(ARDUINO_AVR_UKIUKIDUINO_PONY)` を使ってください。  
- RX / TX LED は Pro Micro と同じ D17 / D30(負論理)で、`LED_BUILTIN_RX` / `LED_BUILTIN_TX`、  
  `RXLED0` / `RXLED1` / `TXLED0` / `TXLED1` / `TX_RX_LED_INIT` もそのまま使えます。  
- Pro Micro には無いユーザー LED があり、`LED_BUILTIN` は D13 です(Pro Micro のボード定義では  
  `LED_BUILTIN` = 17 = RX LED)。Blink などのスケッチはフルカラー LED が点滅します。  
- RAW ピンは VIN(5 V LDO の入力)です。Pro Micro と同様に 5 V より高い電圧を入力できます(「電源」を参照)。  
- 32U4 特有のレジスタ操作・`USBCON` の直接操作は動作しません。  


---

## 主要部品

| 部品 | 型番 | 備考 |
|------|------|------|
| MCU | AVR64DU32(T)-I/RXB | VQFN-32(5 × 5 mm) |
| USB コネクタ | Hirose CX90M-16P | ミッドマウント USB-C 16P |
| USB 保護 | USBLC6-2SC6 | ESD 保護 |
| USB 電源スイッチ | WCH CH213K | 理想ダイオード / 電流制限 |
| VIN 入力ダイオード | B5819W | ショットキー(逆接続保護) |
| 5 V レギュレータ | SPX3819M5-L-5-0 | LDO、SOT-23-5、最大 500 mA |
| フルカラー LED | XINGLIGHT XL-5050RGBC-WS2812B | 5050 SMD、GRB 順、データ線 PF4(330 Ω 直列) |
| RX / TX LED | 0603 LED(赤) ×2 | 5 V から 2.2 kΩ、PA0 / PA1(負論理) |
| 電源 LED | KT-0603W(白) | 5 V から 10 kΩ |
| ボタン | TS-1088-AR02016 ×2 | RESET / BTN_BUILTIN(5.1 kΩ プルダウン) |
| 基板 | 35.0 × 17.78 mm、1.2 mm 厚 | 市販 USB-C 版 Pro Micro と同寸 |

---

## 公式ドキュメント

- AVR64DU32 製品ページ: <https://www.microchip.com/en-us/product/AVR64DU32>
- データシート: DS40002548(AVR64DU28/32)
- LED データシート: XINGLIGHT XL-5050RGBC-WS2812B(LCSC C2843785)
- USB コネクタ: Hirose CX90M-16P Design Guide(推奨板厚 0.8 mm、本機は 1.2 mm で実装実績あり)
