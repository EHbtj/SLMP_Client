# SLMP Client

三菱電機製PLC（MELSEC）とSLMPプロトコル（3Eフレーム/TCP）で通信するためのArduinoライブラリです。

## 特徴

- SLMP（3Eフレーム、TCP）によるビットデバイス／ワードデバイスの読み書きに対応
- 接続には Arduino の `Client` クラスを継承したインスタンス（`WiFiClient` / `EthernetClient` / ETH.h利用時の `NetworkClient` など）を使用するため、**Wi-FiでもLAN（有線）でも同じコードで利用可能**です
- MELSEC Q / L / iQ-R / iQ-F シリーズに対応

## 対応環境

本ライブラリ自体はArduinoコアの `Client` 基底クラスのみに依存しており、特定の通信方式（Wi-Fi/有線LAN）を問いません。通信方式は呼び出し側スケッチでインスタンス化するクライアントクラスによって決まります。

| 通信方式 | 使用するクライアントクラスの例 | 必要なinclude |
|---|---|---|
| Wi-Fi | `WiFiClient`（ESP8266は同上） | `<WiFi.h>` または `<ESP8266WiFi.h>` |
| 有線LAN（ESP32 + ETH.h） | `NetworkClient`（core 3.x系）/ `WiFiClient`（core 2.x系） | `<ETH.h>` |
| 有線LAN（Ethernetシールド等） | `EthernetClient` | `<Ethernet.h>` |

以下のボードでコンパイル確認済みです（arduino-cli / esp32:esp32 core 3.3.10）。

- 汎用ESP32（Wi-Fi）
- ESP32-P4 + PoE Ethernetボード（有線LAN）
- 汎用ESP32-P4（Wi-Fi非搭載、有線LAN）

## インストール

このフォルダを Arduino のスケッチブック内 `libraries` フォルダに配置してください（例: `Documents/Arduino/libraries/SLMP_Client`）。

## 使い方

### Wi-Fi接続の例

```cpp
#include <WiFi.h>
#include <SLMP_Client.h>

WiFiClient client;
IPAddress plc_addr(192, 168, 1, 29);
uint16_t slmp_port = 10000;

// 自局・自局ネットワーク・自局CPU・マルチドロップ接続なし・監視タイマ0.5秒(デフォルト)
SLMP_Client plc(&client, MELSEC_IQF, TIMER_WAIT_DEFAULT, plc_addr, slmp_port);

void setup() {
  WiFi.begin("SSID", "PASSWORD");
  while (WiFi.status() != WL_CONNECTED) {
    delay(100);
  }
}

void loop() {
  short value = plc.read_single_word_device("D", 100);
  plc.write_single_word_device("D", 100, value + 1);
  delay(500);
}
```

### 有線LAN接続の例（ESP32 + ETH.h）

```cpp
#include <ETH.h>
#include <SLMP_Client.h>

NetworkClient client; // ESP32コア3.x系。2.x系では WiFiClient を使用
IPAddress plc_addr(192, 168, 1, 29);
uint16_t slmp_port = 10000;

SLMP_Client plc(&client, MELSEC_IQF, TIMER_WAIT_DEFAULT, plc_addr, slmp_port);

void setup() {
  ETH.begin();
  // IP取得完了を待つ処理を実装してください
}

void loop() {
  plc.read_single_word_device("D", 100);
  delay(500);
}
```

詳細なサンプルは [examples/simple_read_write](examples/simple_read_write) および [examples/simple_read_write_wired_lan](examples/simple_read_write_wired_lan) を参照してください。

## API

### コンストラクタ

```cpp
SLMP_Client(Client* client, short cpu_type, short monitoring_timer, IPAddress ip_addr, uint16_t port);
```
自局（`OWN_NETOWRK`/`OWN_STATION`/`OWN_CPU`）・マルチドロップ接続なしを前提とした簡易コンストラクタです。

```cpp
SLMP_Client(Client* client, short cpu_type, byte req_network, byte req_station, short req_unit_io,
            byte req_multi_drop_station, short monitoring_timer, IPAddress ip_addr, uint16_t port);
```
要求先ネットワーク・局番・ユニットI/O番号・マルチドロップ局番を個別に指定できるコンストラクタです。

| 引数 | 説明 |
|---|---|
| `client` | `Client` を継承した通信クライアントのインスタンスへのポインタ |
| `cpu_type` | 接続先CPUの種別（`MELSEC_Q` / `MELSEC_L` / `MELSEC_IQR` / `MELSEC_IQF`） |
| `req_network` | 要求先ネットワーク番号（自局は `OWN_NETOWRK`） |
| `req_station` | 要求先局番（自局は `OWN_STATION`） |
| `req_unit_io` | 要求先ユニットI/O番号（自局は `OWN_CPU`、他はマルチCPU定数 `MULTI_CPU_NO1`~`4` など） |
| `req_multi_drop_station` | マルチドロップ局番（非マルチドロップ接続は `NOT_MULTI_DROP_STATION`） |
| `monitoring_timer` | PLC側の監視タイマ値（`TIMER_WAIT_DEFAULT`=0.5秒、`TIMER_WAIT_FOREVER`=無制限） |
| `ip_addr` / `port` | 接続先PLCのIPアドレスとポート番号 |

### メソッド

| メソッド | 説明 |
|---|---|
| `void set_connection_dest(IPAddress ip_addr, int port)` | 接続先IPアドレス・ポートを変更する |
| `bool read_single_bit_device(String device_name, short device_no)` | ビットデバイスを1点読み出す |
| `int read_bit_device(String device_name, short head_device_no, short device_num, bool* recv_buf)` | ビットデバイスを複数点読み出す（成功時0、失敗時 `SLMP_PACKET_ERROR`） |
| `short read_single_word_device(String device_name, short device_no)` | ワードデバイスを1点読み出す（失敗時 `SLMP_PACKET_ERROR`） |
| `int read_word_device(String device_name, short head_device_no, short device_num, short* recv_buf)` | ワードデバイスを複数点読み出す（成功時0、失敗時 `SLMP_PACKET_ERROR`） |
| `int write_single_bit_device(String device_name, short device_no, bool state)` | ビットデバイスを1点書き込む |
| `int write_bit_device(String device_name, short head_device_no, short device_num, bool* state_arr)` | ビットデバイスを複数点書き込む |
| `int write_single_word_device(String device_name, short device_no, short word_data)` | ワードデバイスを1点書き込む |
| `int write_word_device(String device_name, short head_device_no, short device_num, short* word_data_arr)` | ワードデバイスを複数点書き込む |

### 対応デバイス名（`device_name`）

`SM`, `SD`, `X`, `Y`, `M`, `L`, `F`, `V`, `B`, `D`, `W`, `TS`, `TC`, `TN`, `LTS`, `LTC`, `LTN`, `STS`, `STC`, `STN`, `LSTS`, `LSTC`, `LSTN`, `CS`, `CC`, `CN`, `LCS`, `LCC`, `LCN`, `SB`, `SW`, `DX`, `DY`, `Z`, `LZ`, `R`, `ZR`, `RD`

### エラーコード

| 定数 | 意味 |
|---|---|
| `SLMP_PACKET_ERROR` (`-1`) | 通信・パケット生成・応答チェックのいずれかで失敗 |
| `COMMAND_ERROR` (`0xffff`) | コマンド不正 |

## 注意事項

- 対応フレームは3Eフレーム（TCP）のみです。
- `monitoring_timer` に `TIMER_WAIT_FOREVER` を指定した場合、応答が無いと処理がブロックされ続けます。用途に応じて適切な値を設定してください。
- PLC側のSLMP受信設定（対象ポート、対象機器の許可設定）を事前に確認してください。

## サンプル

- [examples/simple_read_write](examples/simple_read_write) : Wi-Fi接続でのビット/ワードデバイス読み書きサンプル
- [examples/simple_read_write_wired_lan](examples/simple_read_write_wired_lan) : ETH.hを使った有線LAN接続サンプル
