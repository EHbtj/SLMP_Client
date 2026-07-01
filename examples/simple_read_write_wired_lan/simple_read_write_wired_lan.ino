#include <SLMP_Client.h>

// 有線LAN(ETH.h)を使う例。
// SLMP_Client は Arduino の Client クラスを継承したインスタンス（ポインタ）を
// 受け取るだけなので、WiFiClientの代わりにETH用のクライアントを渡せば
// そのまま有線LANでも通信できます。
//
// ESP32コア3.x系では、WiFiClientはWiFiコンポーネントに依存する型のため、
// WiFiを搭載しないESP32-P4などでは使用できません。
// 代わりに、WiFi/ETH共通の基底となる NetworkClient を使用してください。
#include <ETH.h>

NetworkClient client;

IPAddress plc_addr(192, 168, 1, 29);
uint16_t slmp_port = 10000;

static bool eth_connected = false;

void onEvent(arduino_event_id_t event) {
  switch (event) {
    case ARDUINO_EVENT_ETH_START:
      Serial.println("ETH Started");
      ETH.setHostname("esp32-slmp");
      break;
    case ARDUINO_EVENT_ETH_CONNECTED:
      Serial.println("ETH Connected");
      break;
    case ARDUINO_EVENT_ETH_GOT_IP:
      Serial.print("ETH IP address: ");
      Serial.println(ETH.localIP());
      eth_connected = true;
      break;
    case ARDUINO_EVENT_ETH_DISCONNECTED:
      Serial.println("ETH Disconnected");
      eth_connected = false;
      break;
    case ARDUINO_EVENT_ETH_STOP:
      Serial.println("ETH Stopped");
      eth_connected = false;
      break;
    default:
      break;
  }
}

// 自局 自局ネットワーク 自局CPU マルチドロップ接続なし 監視時間0.5秒
//SLMP_Client fx5uj(&client, MELSEC_IQF, OWN_NETOWRK, OWN_STATION, OWN_CPU, NOT_MULTI_DROP_STATION, TIMER_WAIT_DEFAULT, plc_addr, slmp_port);
SLMP_Client fx5uj(&client, MELSEC_IQF, TIMER_WAIT_DEFAULT, plc_addr, slmp_port);

void setup() {
  Serial.begin(115200);

  Network.onEvent(onEvent);

  // お使いのEthernetモジュールの構成に合わせて引数を調整してください
  ETH.begin();

  while (!eth_connected) {
    delay(100);
  }
}

void loop() {
  fx5uj.read_single_bit_device("M", 100);
  delay(500);
  bool read_bit_buf[10] = {false};
  fx5uj.read_bit_device("M", 100, 3, read_bit_buf);
  delay(500);
  fx5uj.read_single_word_device("D", 100);
  delay(500);
  short read_word_buf[10] = {0x0000};
  fx5uj.read_word_device("D", 1000, 3, read_word_buf);
  delay(500);
  fx5uj.write_single_bit_device("M", 100, true);
  delay(500);
  bool write_bit_buf[3] = {true, false, true};
  fx5uj.write_bit_device("M", 100, 3, write_bit_buf);
  delay(500);
  fx5uj.write_single_word_device("D", 100, 0x1234);
  delay(500);
  unsigned short write_word_buf[3] = {0x1234, 0x5678, 0xABCD};
  fx5uj.write_word_device("D", 1000, 3, (short*)write_word_buf);
  delay(500);
}
