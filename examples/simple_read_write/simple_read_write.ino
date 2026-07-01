#include <SLMP_Client.h>

// SLMP_Client 自体は WiFi.h に依存していないため、
// 使いたい接続方式に応じたヘッダをここで明示的にincludeしてください。
#if defined(ESP8266)
  #include <ESP8266WiFi.h>
#else
  #include <WiFi.h>
#endif

#define SSID "Buffalo-G-5910"
#define PASS "66dtnvv5dftc3"

WiFiClient client;

IPAddress plc_addr(192, 168, 1, 29);
uint16_t slmp_port = 10000;


// 自局 自局ネットワーク 自局CPU マルチドロップ接続なし 監視時間0.5秒
//SLMP_Client fx5uj(&client, MELSEC_IQF, OWN_NETOWRK, OWN_STATION, OWN_CPU, NOT_MULTI_DROP_STATION, TIMER_WAIT_DEFAULT, plc_addr, slmp_port);
SLMP_Client fx5uj(&client, MELSEC_IQF, TIMER_WAIT_DEFAULT, plc_addr, slmp_port);


void setup() {

  WiFi.mode(WIFI_STA);

  Serial.begin(115200);


  WiFi.begin(SSID, PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(100);
  }

  Serial.print("WiFi connected.\nIP address: ");
  Serial.println(WiFi.localIP());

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
