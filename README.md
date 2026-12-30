PS/2 keyboard adapter for IBM 5550
=================

IBM 5550でPS/2キーボードを使えるようにするアダプターのソースコードです。Arduino Unoで開発しており、入出力は4ピンしか使わないので、ATtiny等でも動くはずです。

The code is derived from [ps2-to-xt-adapter](https://github.com/asig/ps2-to-xt-adapter) by asig. Use the Arduino IDE to build the code and upload it to an Arduino Uno. 

## 動作確認済みキーボード

* 日本IBM 5576-B01
* サンワサプライ SKB-KG3WN2（制限あり）

## IBM 5550キーボードコネクタのピン配置

IBM PC-XTのキーボードと同様に、5ピンのDINプラグが使用されています。両者の唯一の違いは、5550にはビープ音を鳴らすためのスピーカー回線が備わっている点です。

1. Clock
2. Data
3. Speaker
4. Ground
5. +5V

## 5550とArduinoの間の配線接続

~~~
Wire connection:

IBM 5550    Arduino   PS/2 KBD
   1 --------- 2 (CLK)
   2 --------- 3 (DATA)
               4 -------- 1 (CLK)
               5 -------- 2 (DATA)
   4 --------- GND
   5 --------- +5V --- 220Ω---┑
   3 --- Driver ---- Buzzer ---┙

Female 5-pin DIN:
    ------
  /        \
 /          \
| 3o      1o |
 \ 5o    4o /
  \   2o   /  
    ------
~~~

Pin 3はスピーカー出力です。IBM 5550は本体ではなくキーボードのスピーカーからビープ音やキークリック音が鳴るので、この音を取りたい場合はPin 3をピエゾスピーカーと結線します。GND間と直接結線しても一応音は出ますが、かなり小さいです。私は手持ちにトランジスタがなく、代わりに75452があったので、これをドライバーとして使って5Vに繋ぎました。220Ωは一般的なマザーボードのビープ音よりやや小さい程度の音量になります。それでも卓上で鳴らすには若干うるさいかもしれません。

### 注意事項

* NumLock、Scroll Lock、PrinsScreenは送信されません。
* Scroll Lockをオンにすると5576キーボードにあるような5576-001エミュレーションモードになります。詳細は[PS/55キーボード スキャンコードセット 8Ah について - radioc.dat](https://radioc.web.fc2.com/column/ps55/ps55kbd_scancode.htm)を参照。
* サンワサプライ SKB-KG3WN2 はPS/2-USB変換アダプターを使用して接続可能なUSBキーボードですが、電源オン時にCLKがHighかどうかでPS/2とUSBを切り替えているらしく、一方、Arduinoは電源が入ってから出力ピンがプルアップされるまでにラグがあり、判別タイミングに間に合いません。これを使用したい場合はPS/2側のCLKラインと+5V間で10kΩ程度の抵抗を付けてプルアップしてください。
