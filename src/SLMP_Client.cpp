#include "SLMP_Client.h"

SLMP_Client::SLMP_Client(Client* client, short cpu_type, byte req_network, byte req_station, short req_unit_io, byte req_multi_drop_station, short monitoring_timer, IPAddress ip_addr, uint16_t port) {
  _client = client;
  _cpu_type = cpu_type;
  _unit_io_no = req_unit_io;
  _req_network = req_network;
  _req_station = req_station;
  _req_multi_drop_station = req_multi_drop_station;
  _monitoring_timer = monitoring_timer;
  _host = (uint32_t)ip_addr;
  _port = port;
}


SLMP_Client::SLMP_Client(Client* client, short cpu_type, short monitoring_timer, IPAddress ip_addr, uint16_t port) {
  _client = client;
  _cpu_type = cpu_type;
  _unit_io_no = OWN_CPU;
  _req_network = OWN_NETOWRK;
  _req_station = OWN_STATION;
  _req_multi_drop_station = NOT_MULTI_DROP_STATION;
  _monitoring_timer = monitoring_timer;
  _host = (uint32_t)ip_addr;
  _port = port;
}



void SLMP_Client::set_connection_dest(IPAddress ip_addr, int port) {
  _host = (uint32_t)ip_addr;
  _port = port;
}

int SLMP_Client::array_concat(byte* dist, int dis_length, const byte* src1, int src1_length, const byte* src2, int src2_length) {
  if (dis_length >= src1_length + src2_length) {
    memcpy(dist, src1, src1_length);
    memcpy(&dist[src1_length], src2, src2_length);
    return src1_length + src2_length;
  }
  return SLMP_PACKET_ERROR;
}



short SLMP_Client::device_name_to_code(String device_name) {
  if (device_name == "SM") {
    return 0x0091;
  } else if (device_name == "SD") {
    return 0x00A9;
  } else if (device_name == "X") {
    return 0x009C;
  } else if (device_name == "Y") {
    return 0x009D;
  } else if (device_name == "M") {
    return 0x0090;
  } else if (device_name == "L") {
    return 0x0092;
  } else if (device_name == "F") {
    return 0x0093;
  } else if (device_name == "V") {
    return 0x0094;
  } else if (device_name == "B") {
    return 0x00A0;
  } else if (device_name == "D") {
    return 0x00A8;
  } else if (device_name == "W") {
    return 0x00B4;
  } else if (device_name == "TS") {
    return 0x00C1;
  } else if (device_name == "TC") {
    return 0x00C0;
  } else if (device_name == "TN") {
    return 0x00C2;
  } else if (device_name == "LTS") {
    return 0x0051;
  } else if (device_name == "LTC") {
    return 0x0050;
  } else if (device_name == "LTN") {
    return 0x0052;
  } else if (device_name == "STS") {
    return 0x00C7;
  } else if (device_name == "STC") {
    return 0x00C6;
  } else if (device_name == "STN") {
    return 0x00C8;
  } else if (device_name == "LSTS") {
    return 0x0059;
  } else if (device_name == "LSTC") {
    return 0x0058;
  } else if (device_name == "LSTN") {
    return 0x005A;
  } else if (device_name == "CS") {
    return 0x00C4;
  } else if (device_name == "CC") {
    return 0x00C3;
  } else if (device_name == "CN") {
    return 0x00C5;
  } else if (device_name == "LCS") {
    return 0x0055;
  } else if (device_name == "LCC") {
    return 0x0054;
  } else if (device_name == "LCN") {
    return 0x0056;
  } else if (device_name == "SB") {
    return 0x00A1;
  } else if (device_name == "SW") {
    return 0x00B5;
  } else if (device_name == "DX") {
    return 0x00A2;
  } else if (device_name == "DY") {
    return 0x00A3;
  } else if (device_name == "Z") {
    return 0x00CC;
  } else if (device_name == "LZ") {
    return 0x0062;
  } else if (device_name == "R") {
    return 0x00AF;
  } else if (device_name == "ZR") {
    return 0x00B0;
  } else if (device_name == "RD") {
    return 0x002C;
  }
  return SLMP_PACKET_ERROR;
}


short SLMP_Client::make_command_code(short command) {
  if (command == READ_BIT_COMMAND || command == READ_WORD_COMMAND) {
    return 0x0401;
  } else if (command == WRITE_BIT_COMMAND || command == WRITE_WORD_COMMAND) {
    return 0x1401;
  }
  return SLMP_PACKET_ERROR;
}


short SLMP_Client::make_sub_command_code(short cpu_type, short command) {
  if (command == READ_BIT_COMMAND || command == WRITE_BIT_COMMAND) {
    if (cpu_type == MELSEC_Q || cpu_type == MELSEC_L || cpu_type == MELSEC_IQF) {
      return 0x0001;
    } else if (cpu_type == MELSEC_IQR) {
      return 0x0003;
    }
  }
  else if (command == READ_WORD_COMMAND || command == WRITE_WORD_COMMAND) {
    if (cpu_type == MELSEC_Q || cpu_type == MELSEC_L || cpu_type == MELSEC_IQF) {
      return 0x0000;
    } else if (cpu_type == MELSEC_IQR) {
      return 0x0002;
    }
  }
  return SLMP_PACKET_ERROR;
}

short SLMP_Client::device_code_data_length(short sub_command) {
  if (sub_command == 0x0001 || sub_command == 0x0000) {
    return 1;
  }
  else if (sub_command == 0x003 || sub_command == 0x002) {
    return 2;
  }
  return SLMP_PACKET_ERROR;
}


short SLMP_Client::head_io_no_data_length(short sub_command) {
  if (sub_command == 0x0001 ||  sub_command == 0x0000) {
    return 3;
  }
  else if (sub_command == 0x003 || sub_command == 0x002) {
    return 4;
  }
  return SLMP_PACKET_ERROR;
}


int SLMP_Client::make_req_packet(byte* req_packet, short command_code, short sub_command_code, short head_device_no, short device_code, short device_num) {
  req_packet[0] = shift_r0(command_code);
  req_packet[1] = shift_r8(command_code);
  req_packet[2] = shift_r0(sub_command_code);
  req_packet[3] = shift_r8(sub_command_code);
  byte i = 4; // byte counter
  if (head_io_no_data_length(sub_command_code) == 3) {
    req_packet[i++] = shift_r0(head_device_no);
    req_packet[i++] = shift_r8(head_device_no);
    req_packet[i++] = 0x00;
  } else if (head_io_no_data_length(sub_command_code) == 4) {
    req_packet[i++] = shift_r0(head_device_no);
    req_packet[i++] = shift_r8(head_device_no);
    req_packet[i++] = 0x00;
    req_packet[i++] = 0x00;
  }
  if (device_code_data_length(sub_command_code) == 1) {
    req_packet[i++] = shift_r0(device_code);
  } else if (device_code_data_length(sub_command_code) == 2) {
    req_packet[i++] = shift_r0(device_code);
    req_packet[i++] = shift_r8(device_code);
  }
  req_packet[i++] = shift_r0(device_num);
  req_packet[i++] = shift_r8(device_num);

  return i;
}


int SLMP_Client::make_req_packet(byte* req_packet, short command_code, short sub_command_code, short head_device_no, short device_code, short device_num, short* write_data) {
  req_packet[0] = shift_r0(command_code);
  req_packet[1] = shift_r8(command_code);
  req_packet[2] = shift_r0(sub_command_code);
  req_packet[3] = shift_r8(sub_command_code);
  byte i = 4; // byte counter
  if (head_io_no_data_length(sub_command_code) == 3) {
    req_packet[i++] = shift_r0(head_device_no);
    req_packet[i++] = shift_r8(head_device_no);
    req_packet[i++] = 0x00;
  } else if (head_io_no_data_length(sub_command_code) == 4) {
    req_packet[i++] = shift_r0(head_device_no);
    req_packet[i++] = shift_r8(head_device_no);
    req_packet[i++] = 0x00;
    req_packet[i++] = 0x00;
  }
  if (device_code_data_length(sub_command_code) == 1) {
    req_packet[i++] = shift_r0(device_code);
  } else if (device_code_data_length(sub_command_code) == 2) {
    req_packet[i++] = shift_r0(device_code);
    req_packet[i++] = shift_r8(device_code);
  }
  req_packet[i++] = shift_r0(device_num);
  req_packet[i++] = shift_r8(device_num);

  // 書き込みデータの挿入
  // ワード単位の場合
  if (sub_command_code == 0x0000 || sub_command_code == 0x0002) {
    for (byte j = 0;j < device_num;j++) {
      req_packet[i++] = shift_r0(write_data[j]);
      req_packet[i++] = shift_r8(write_data[j]);
    }
  }
  // バイト単位の場合（入れ替えない）
  else if (sub_command_code == 0x0001 || sub_command_code == 0x0003) {
    for (byte j = 0;j < device_num;j++) {
      req_packet[i++] = shift_r8(write_data[j]);
      req_packet[i++] = shift_r0(write_data[j]);
    }
  }

  return i;
}



int SLMP_Client::make_req_packet(byte* req_packet, short command_code, short sub_command_code, short head_device_no, short device_code, short device_num, byte* write_data, int data_len) {
  req_packet[0] = shift_r0(command_code);
  req_packet[1] = shift_r8(command_code);
  req_packet[2] = shift_r0(sub_command_code);
  req_packet[3] = shift_r8(sub_command_code);
  byte i = 4; // byte counter
  if (head_io_no_data_length(sub_command_code) == 3) {
    req_packet[i++] = shift_r0(head_device_no);
    req_packet[i++] = shift_r8(head_device_no);
    req_packet[i++] = 0x00;
  } else if (head_io_no_data_length(sub_command_code) == 4) {
    req_packet[i++] = shift_r0(head_device_no);
    req_packet[i++] = shift_r8(head_device_no);
    req_packet[i++] = 0x00;
    req_packet[i++] = 0x00;
  }
  if (device_code_data_length(sub_command_code) == 1) {
    req_packet[i++] = shift_r0(device_code);
  } else if (device_code_data_length(sub_command_code) == 2) {
    req_packet[i++] = shift_r0(device_code);
    req_packet[i++] = shift_r8(device_code);
  }
  req_packet[i++] = shift_r0(device_num);
  req_packet[i++] = shift_r8(device_num);

  // 書き込みデータの挿入
  for (byte j = 0;j < data_len;j++) {
    req_packet[i++] = write_data[j];
  }

  return i;
}




int SLMP_Client::make_header_packet(byte* header_packet, short req_packet_length, byte req_network, byte req_station, short req_unit_io, byte req_multi_drop_station, short monitoring_timer) {
  short slmp_data_length = req_packet_length + 2;
  header_packet[0] = shift_r8(SLMP_REQ_SUB_HEADER);
  header_packet[1] = shift_r0(SLMP_REQ_SUB_HEADER);
  header_packet[2] = req_network;
  header_packet[3] = req_station;
  header_packet[4] = shift_r0(req_unit_io);
  header_packet[5] = shift_r8(req_unit_io);
  header_packet[6] = req_multi_drop_station;
  header_packet[7] = shift_r0(slmp_data_length);
  header_packet[8] = shift_r8(slmp_data_length);
  header_packet[9] = shift_r0(monitoring_timer);
  header_packet[10] = shift_r8(monitoring_timer);
  return 11;
}

int SLMP_Client::receive_response(byte* recv_packet, int max_length) {
  int idx = 0;
  int expected_length = 9;
  unsigned long start_time = millis();
  unsigned long timeout_ms = (unsigned long)_monitoring_timer * 500UL + 1000UL;

  while (_monitoring_timer == TIMER_WAIT_FOREVER || (millis() - start_time) < timeout_ms) {
    while (_client->available() > 0 && idx < max_length) {
      recv_packet[idx++] = _client->read();
      if (idx >= 9) {
        int data_length = (int)recv_packet[7] | ((int)recv_packet[8] << 8);
        expected_length = 9 + data_length;
        if (expected_length > max_length) {
          return SLMP_PACKET_ERROR;
        }
      }
    }

    if (idx >= expected_length) {
      return idx;
    }
    delay(1);
  }

  return SLMP_PACKET_ERROR;
}

bool SLMP_Client::read_single_bit_device(String device_name, short device_no) {
  byte req_packet[128]   = {0x00};
  byte header_packet[24] = {0x00};
  byte send_packet[256]  = {0x00};
  byte recv_packet[1024] = {0x00};

  short command_code = make_command_code(READ_BIT_COMMAND);
  short sub_command_code = make_sub_command_code(_cpu_type, READ_BIT_COMMAND);
  short device_code = device_name_to_code(device_name);

  int req_packet_length = make_req_packet(req_packet, command_code, sub_command_code, device_no, device_code, 1);


  int header_packet_length = make_header_packet(header_packet, req_packet_length, _req_network, _req_station, _unit_io_no, _req_multi_drop_station, _monitoring_timer);

  int send_packet_length = array_concat(send_packet, 256, header_packet, header_packet_length, req_packet, req_packet_length);

  // open Stream
  if (!(_client->connect(_host, _port))) {
    return false;
  }

  // send packet
  _client->write(send_packet, send_packet_length);

  int idx = receive_response(recv_packet, 1024);

  _client->stop();

  // 電文が短すぎるならそもそもエラー
  if (idx < 12) {
    return false;
  }

  // 応答伝文チェック
  // ヘッダが正しいかどうか
  if (recv_packet[SUB_HEADER_IDX] != shift_r8(SLMP_RES_SUB_HEADER) || recv_packet[SUB_HEADER_IDX + 1] != shift_r0(SLMP_RES_SUB_HEADER)) {
    return false;
  }
  // 終了コードが正常か
  if (recv_packet[END_CODE_IDX] != shift_r0(END_CODE_COMPLETED) || recv_packet[END_CODE_IDX + 1] != shift_r8(END_CODE_COMPLETED)) {
    return false;
  }


  return (recv_packet[RESPONSE_DATA_IDX] & 0x10) != 0;

}


int SLMP_Client::read_bit_device(String device_name, short head_device_no, short device_num, bool* recv_buf) {
  byte req_packet[128]   = {0x00};
  byte header_packet[24] = {0x00};
  byte send_packet[256]  = {0x00};
  byte recv_packet[1024] = {0x00};

  short command_code = make_command_code(READ_BIT_COMMAND);
  short sub_command_code = make_sub_command_code(_cpu_type, READ_BIT_COMMAND);
  short device_code = device_name_to_code(device_name);

  int req_packet_length = make_req_packet(req_packet, command_code, sub_command_code, head_device_no, device_code, device_num);
  int header_packet_length = make_header_packet(header_packet, req_packet_length, _req_network, _req_station, _unit_io_no, _req_multi_drop_station, _monitoring_timer);

  int send_packet_length = array_concat(send_packet, 256, header_packet, header_packet_length, req_packet, req_packet_length);

  // open Stream
  if (!_client->connect(_host, _port)) {
    return SLMP_PACKET_ERROR;
  }

  // send packet
  _client->write(send_packet, send_packet_length);

  int idx = receive_response(recv_packet, 1024);

  _client->stop();

  // 電文が短すぎるならそもそもエラー
  if (idx < 12) {
    return SLMP_PACKET_ERROR;
  }

  // 応答伝文チェック
  // ヘッダが正しいかどうか
  if (recv_packet[SUB_HEADER_IDX] != shift_r8(SLMP_RES_SUB_HEADER) || recv_packet[SUB_HEADER_IDX + 1] != shift_r0(SLMP_RES_SUB_HEADER)) {
    return SLMP_PACKET_ERROR;
  }
  // 終了コードが正常か
  if (recv_packet[END_CODE_IDX] != shift_r0(END_CODE_COMPLETED) || recv_packet[END_CODE_IDX + 1] != shift_r8(END_CODE_COMPLETED)) {
    return SLMP_PACKET_ERROR;
  }

  // データを分解する ex.) 0x10 0x11 -> 1 0 1 1
  int data_bytes = (device_num + 1) / 2;
  if (idx < RESPONSE_DATA_IDX + data_bytes) {
    return SLMP_PACKET_ERROR;
  }
  for (int i = 0;i < data_bytes;i++) {
    byte bit_data = recv_packet[RESPONSE_DATA_IDX + i];
    recv_buf[i * 2] = (bit_data & 0x10) != 0;
    // 奇数なら最後のデータはダミーなのでスルーする
    if (device_num % 2 == 1 && i == data_bytes - 1) {
      break;
    }
    recv_buf[i * 2 + 1] = (bit_data & 0x01) != 0;
  }

  return 0;

}




short SLMP_Client::read_single_word_device(String device_name, short device_no) {
  byte req_packet[128]   = {0x00};
  byte header_packet[24] = {0x00};
  byte send_packet[256]  = {0x00};
  byte recv_packet[1024] = {0x00};

  short command_code = make_command_code(READ_WORD_COMMAND);
  short sub_command_code = make_sub_command_code(_cpu_type, READ_WORD_COMMAND);
  short device_code = device_name_to_code(device_name);

  int req_packet_length = make_req_packet(req_packet, command_code, sub_command_code, device_no, device_code, 1);
  int header_packet_length = make_header_packet(header_packet, req_packet_length, _req_network, _req_station, _unit_io_no, _req_multi_drop_station, _monitoring_timer);

  int send_packet_length = array_concat(send_packet, 256, header_packet, header_packet_length, req_packet, req_packet_length);

  // open Stream
  if (!_client->connect(_host, _port)) {
    return SLMP_PACKET_ERROR;
  }

  // send packet
  _client->write(send_packet, send_packet_length);

  int idx = receive_response(recv_packet, 1024);

  _client->stop();

  // 電文が短すぎるならそもそもエラー
  if (idx < RESPONSE_DATA_IDX + 2) {
    return SLMP_PACKET_ERROR;
  }

  // 応答伝文チェック
  // ヘッダが正しいかどうか
  if (recv_packet[SUB_HEADER_IDX] != shift_r8(SLMP_RES_SUB_HEADER) || recv_packet[SUB_HEADER_IDX + 1] != shift_r0(SLMP_RES_SUB_HEADER)) {
    return SLMP_PACKET_ERROR;
  }
  // 終了コードが正常か
  if (recv_packet[END_CODE_IDX] != shift_r0(END_CODE_COMPLETED) || recv_packet[END_CODE_IDX + 1] != shift_r8(END_CODE_COMPLETED)) {
    return SLMP_PACKET_ERROR;
  }

  return (short)recv_packet[RESPONSE_DATA_IDX + 1] << 8 | recv_packet[RESPONSE_DATA_IDX];


}



int SLMP_Client::read_word_device(String device_name, short head_device_no, short device_num, short* recv_buf) {
  byte req_packet[128]   = {0x00};
  byte header_packet[24] = {0x00};
  byte send_packet[256]  = {0x00};
  byte recv_packet[1024] = {0x00};

  short command_code = make_command_code(READ_WORD_COMMAND);
  short sub_command_code = make_sub_command_code(_cpu_type, READ_WORD_COMMAND);
  short device_code = device_name_to_code(device_name);

  int req_packet_length = make_req_packet(req_packet, command_code, sub_command_code, head_device_no, device_code, device_num);
  int header_packet_length = make_header_packet(header_packet, req_packet_length, _req_network, _req_station, _unit_io_no, _req_multi_drop_station, _monitoring_timer);

  int send_packet_length = array_concat(send_packet, 256, header_packet, header_packet_length, req_packet, req_packet_length);

  // open Stream
  if (!_client->connect(_host, _port)) {
    return SLMP_PACKET_ERROR;
  }

  // send packet
  _client->write(send_packet, send_packet_length);

  int idx = receive_response(recv_packet, 1024);

  _client->stop();

  // 電文が短すぎるならそもそもエラー
  if (idx < RESPONSE_DATA_IDX + device_num * 2) {
    return SLMP_PACKET_ERROR;
  }

  // 応答伝文チェック
  // ヘッダが正しいかどうか
  if (recv_packet[SUB_HEADER_IDX] != shift_r8(SLMP_RES_SUB_HEADER) || recv_packet[SUB_HEADER_IDX + 1] != shift_r0(SLMP_RES_SUB_HEADER)) {
    return SLMP_PACKET_ERROR;
  }
  // 終了コードが正常か
  if (recv_packet[END_CODE_IDX] != shift_r0(END_CODE_COMPLETED) || recv_packet[END_CODE_IDX + 1] != shift_r8(END_CODE_COMPLETED)) {
    return SLMP_PACKET_ERROR;
  }

  // データを結合する ex.) 0x10 0x11 -> 0x1110
  for (byte i = 0;i < device_num;i++) {
    recv_buf[i] = (short)recv_packet[RESPONSE_DATA_IDX + i * 2 + 1] << 8 | recv_packet[RESPONSE_DATA_IDX + i * 2];
  }

  return 0;

}




int SLMP_Client::write_single_bit_device(String device_name, short device_no, bool state) {
  byte req_packet[128]   = {0x00};
  byte header_packet[24] = {0x00};
  byte send_packet[256]  = {0x00};
  byte recv_packet[1024] = {0x00};

  short command_code = make_command_code(WRITE_BIT_COMMAND);
  short sub_command_code = make_sub_command_code(_cpu_type, WRITE_BIT_COMMAND);
  short device_code = device_name_to_code(device_name);

  // 書き込みデータ作成
  byte write_data = state ? 0x10 : 0x00;

  int req_packet_length = make_req_packet(req_packet, command_code, sub_command_code, device_no, device_code, 1, &write_data, 1);
  int header_packet_length = make_header_packet(header_packet, req_packet_length, _req_network, _req_station, _unit_io_no, _req_multi_drop_station, _monitoring_timer);

  int send_packet_length = array_concat(send_packet, 256, header_packet, header_packet_length, req_packet, req_packet_length);

  // open Stream
  if (!_client->connect(_host, _port)) {
    return SLMP_PACKET_ERROR;
  }

  // send packet
  _client->write(send_packet, send_packet_length);

  _client->stop();

  return 0;
}


int SLMP_Client::write_bit_device(String device_name, short head_device_no, short device_num, bool* state_arr) {
  byte req_packet[128]   = {0x00};
  byte header_packet[24] = {0x00};
  byte send_packet[256]  = {0x00};
  byte recv_packet[1024] = {0x00};

  short command_code = make_command_code(WRITE_BIT_COMMAND);
  short sub_command_code = make_sub_command_code(_cpu_type, WRITE_BIT_COMMAND);
  short device_code = device_name_to_code(device_name);

  // 書き込みデータ作成
  byte write_data[256] = {0};
  short idx = 0;
  for (short i = 0; i < (short)(ceil((float)device_num / 2.0));i++) {
    // 奇数で最後のループの場合
    if (device_num % 2 == 1 && i == (short)(ceil((float)device_num / 2.0)) - 1) {
      write_data[i] = (short)state_arr[i * 2] << 4;
    } else {
      write_data[i] = (short)state_arr[i * 2] << 4 | (short)state_arr[i * 2 + 1];
    }
  }

  int req_packet_length = make_req_packet(req_packet, command_code, sub_command_code, head_device_no, device_code, device_num, write_data, (short)(ceil((float)device_num / 2.0)));
  int header_packet_length = make_header_packet(header_packet, req_packet_length, _req_network, _req_station, _unit_io_no, _req_multi_drop_station, _monitoring_timer);

  int send_packet_length = array_concat(send_packet, 256, header_packet, header_packet_length, req_packet, req_packet_length);

  // open Stream
  if (!_client->connect(_host, _port)) {
    return SLMP_PACKET_ERROR;
  }

  // send packet
  _client->write(send_packet, send_packet_length);

  _client->stop();

  return 0;
}


int SLMP_Client::write_single_word_device(String device_name, short device_no, short word_data) {
  byte req_packet[128]   = {0x00};
  byte header_packet[24] = {0x00};
  byte send_packet[256]  = {0x00};
  byte recv_packet[1024] = {0x00};

  short command_code = make_command_code(WRITE_WORD_COMMAND);
  short sub_command_code = make_sub_command_code(_cpu_type, WRITE_WORD_COMMAND);
  short device_code = device_name_to_code(device_name);

  int req_packet_length = make_req_packet(req_packet, command_code, sub_command_code, device_no, device_code, 1, &word_data);
  int header_packet_length = make_header_packet(header_packet, req_packet_length, _req_network, _req_station, _unit_io_no, _req_multi_drop_station, _monitoring_timer);

  int send_packet_length = array_concat(send_packet, 256, header_packet, header_packet_length, req_packet, req_packet_length);

  // open Stream
  if (!_client->connect(_host, _port)) {
    return SLMP_PACKET_ERROR;
  }

  // send packet
  _client->write(send_packet, send_packet_length);

  _client->stop();

  return 0;
}



int SLMP_Client::write_word_device(String device_name, short head_device_no, short device_num, short* word_data_arr) {
  byte req_packet[128]   = {0x00};
  byte header_packet[24] = {0x00};
  byte send_packet[256]  = {0x00};
  byte recv_packet[1024] = {0x00};

  short command_code = make_command_code(WRITE_WORD_COMMAND);
  short sub_command_code = make_sub_command_code(_cpu_type, WRITE_WORD_COMMAND);
  short device_code = device_name_to_code(device_name);

  int req_packet_length = make_req_packet(req_packet, command_code, sub_command_code, head_device_no, device_code, device_num, word_data_arr);
  int header_packet_length = make_header_packet(header_packet, req_packet_length, _req_network, _req_station, _unit_io_no, _req_multi_drop_station, _monitoring_timer);

  int send_packet_length = array_concat(send_packet, 256, header_packet, header_packet_length, req_packet, req_packet_length);

  // open Stream
  if (!_client->connect(_host, _port)) {
    return SLMP_PACKET_ERROR;
  }

  // send packet
  _client->write(send_packet, send_packet_length);

  _client->stop();

  return 0;
}