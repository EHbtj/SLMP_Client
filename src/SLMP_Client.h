#pragma once

#include <Arduino.h>
#include <Client.h>


// 関数用エラーコード
#define COMMAND_ERROR 0xffff
#define SLMP_PACKET_ERROR -1

// 応答伝文 終了コード
#define END_CODE_COMPLETED 0x0000
#define END_CODE_FAILED    0x0400

// 応答伝文 構造
#define SUB_HEADER_IDX    0
#define END_CODE_IDX      9
#define RESPONSE_DATA_IDX 11



// SLMP要求伝文サブヘッダ（3Eフレームは固定）
#define SLMP_REQ_SUB_HEADER  0x5000
// SLMP応答伝文サブヘッダ（3Eフレームは固定）
#define SLMP_RES_SUB_HEADER  0xD000
// 要求先ネットワーク定数
// 接続局（自局）
#define OWN_NETOWRK 0x00
// 要求先局番定数
// 接続局（自局）
#define OWN_STATION 0xFF
// 要求先マルチドロップ局番定数
// マルチドロップ接続ではない局
#define NOT_MULTI_DROP_STATION   0x00
// マルチドロップ接続中継局
#define MULTI_DROP_RELAY_STATION 0x00

// CPUタイプ
#define MELSEC_Q   0x0001
#define MELSEC_L   0x0002
#define MELSEC_IQR 0x0003
#define MELSEC_IQF 0x0004

// 要求先ユニットI/O番号
// 自局
#define OWN_CPU 0x03FF
// 管理CPU
#define MANAGE_CPU 0x03FF
// マルチCPU
#define MULTI_CPU_NO1 0x03E0
#define MULTI_CPU_NO2 0x03E1
#define MULTI_CPU_NO3 0x03E2
#define MULTI_CPU_NO4 0x03E3

// コマンドタイプ
#define READ_BIT_COMMAND   0x0001
#define READ_WORD_COMMAND  0x0002
#define WRITE_BIT_COMMAND  0x0003
#define WRITE_WORD_COMMAND 0x0004


// 監視タイマ
#define TIMER_WAIT_FOREVER 0x0000
#define TIMER_WAIT_DEFAULT 0x0002

class SLMP_Client {


  public:

    // constructors
    // client には WiFiClient, EthernetClient(ETH.h) など Arduino の Client を継承したクラスのインスタンスを渡してください
    SLMP_Client(Client* client, short cpu_type, byte req_network, byte req_station, short req_unit_io, byte req_multi_drop_station, short monitoring_timer, IPAddress ip_addr, uint16_t port);
    SLMP_Client(Client* client, short cpu_type, short monitoring_timer, IPAddress ip_addr, uint16_t port);

    void set_connection_dest(IPAddress ip_addr, int port);

    // ビットデバイスを１つ取得
    bool read_single_bit_device(String device_name, short device_no);
    // ビットデバイスを複数取得
    int read_bit_device(String device_name, short head_device_no, short device_num, bool* recv_buf);
    // ワードデバイスを１つ取得
    short read_single_word_device(String device_name, short device_no);
    // ワードデバイスを複数取得
    int read_word_device(String device_name, short head_device_no, short device_num, short* recv_buf);

    // ビットデバイスを１つ書き込み
    int write_single_bit_device(String device_name, short device_no, bool state);
    // ビットデバイスを複数書き込み
    int write_bit_device(String device_name, short head_device_no, short device_num, bool* state_arr);
    // ワードデバイスを１つ書き込み
    int write_single_word_device(String device_name, short device_no, short word_data);
    // ワードデバイスを複数書き込み
    int write_word_device(String device_name, short head_device_no, short device_num, short* word_data_arr);


  private:

    // 配列の結合 (dist = src1 + src2)
    int array_concat(byte* dist, int dis_length, const byte* src1, int src1_length, const byte* src2, int sr2_length);

    // 16bitのバイトスワップ
    inline short swap_bytes_16bit(short data) {
      return (data >> 8) | (data << 8);
    }

    // 上位8ビット取得
    inline byte shift_r8(short src) {
      return (byte)((src >> 8) & 0x00ff);
    }

    // 下位8ビット取得
    inline byte shift_r0(short src) {
      return (byte)(src & 0x00ff);
    }

    //デバイス名からデバイスコードを生成
    short device_name_to_code(String device_name);

    // コマンド（読み書きなど）からコマンドコードを生成
    short make_command_code(short command);

    // CPUタイプとコマンドからサブコマンドコードを生成
    short make_sub_command_code(short cpu_type, short command);

    // サブコマンドからデバイスコードのデータ長を取得
    short device_code_data_length(short sub_command);

    // サブコマンドから先頭IO番号のデータ長を取得
    short head_io_no_data_length(short sub_command);

    // 要求パケット生成（読み出し）戻り値はデータ長
    int make_req_packet(byte* req_packet, short command_code, short sub_command_code, short head_device_no, short device_code, short device_num);

    // 要求パケット生成（書き込み・ワード単位）戻り値はデータ長
    int make_req_packet(byte* req_packet, short command_code, short sub_command_code, short head_device_no, short device_code, short device_num, short* write_data);

    // 要求パケット生成（書き込み・バイト単位[ビットデバイス用]）戻り値はデータ長
    int make_req_packet(byte* req_packet, short command_code, short sub_command_code, short head_device_no, short device_code, short device_num, byte* write_data, int data_len);

    // ヘッダパケット生成（監視タイマは500msがデフォルト）
    // ヘッダは要求パケットのデータ長が必要
    int make_header_packet(byte* header_packet, short req_packet_length, byte req_network, byte req_station, short req_unit_io, byte req_multi_drop_station, short monitoring_timer);

    // 応答パケット受信
    int receive_response(byte* recv_packet, int max_length);

    short   _cpu_type;
    short   _unit_io_no;
    short   _shortype;
    Client* _client;
    byte    _req_network;
    byte    _req_station;
    byte    _req_multi_drop_station;
    short   _monitoring_timer;

    uint32_t  _host;
    uint16_t  _port = 10000;
};