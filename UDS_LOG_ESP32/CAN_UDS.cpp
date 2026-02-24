#include <mcp_can.h>
#include <mcp_can_dfs.h>
#include <SPI.h>
#include <iso-tp.h>
#include <uds.h>
#include "SDcard.h"
#include "myRTC.h"
#include "config.h"

#if defined(ARDUINO_UNOR4_WIFI) || defined(ARDUINO_UNOR4_MINIMA)
#define MCP_INT 2
#define MCP_CS_PIN 10
#elif defined(ARDUINO_ESP32_DEV)
#define MCP_INT 4
#define MCP_CS_PIN 2
#endif

//#define UDS_TIMEOUT 400  // 타임아웃 값을 500ms로 설정
//#define UDS_RETRY 5       // 재시도 횟수를 5로 설정

MCP_CAN CAN0(MCP_CS_PIN);                                                       
IsoTp isotp(&CAN0, MCP_INT);
UDS uds(&isotp);

struct Session_t session;
bool isEstablished = false;
//uint8_t currentSet = 0;  // 현재 데이터 세트 추적 변수

const uint8_t dataSets[3][2] = {
  {0xED, 0x26},
  {0xE0, 0xF1},
  {0xED, 0x94}
};

const uint8_t numofcount = sizeof(dataSets) / sizeof(dataSets[0]);

void myMCP_init() {
  pinMode(MCP_INT, INPUT);
  if (CAN0.begin(MCP_ANY, CAN_500KBPS, MCP_16MHZ) != CAN_OK) { // hat은 16mhz이여야하고 MCP2515 native는 8MHZ임
    DEBUG_PRINTLN(F("CAN BUS init failed"));
  }
  DEBUG_PRINTLN(F("CAN BUS init ok!"));
  CAN0.setMode(MCP_NORMAL);
  delay(5000);
}

void readUDSdata() {
  String data;
  uint8_t ds[2];
  struct Session_t diag;
  uint16_t retval=0;

  if (!isEstablished) {
    // 첫 번째 진단 세션 설정
    diag.tx_id = 0x7E0;
    diag.rx_id = 0x7E8;
    diag.sid = UDS_SID_DIAGNOSTIC_CONTROL;
    ds[0] = 0x03;
    diag.Data = ds;
    diag.len = 1;
    
    if (retval = uds.Session(&diag)) {
      DEBUG_PRINT(F("UDS Session Error "));
      DEBUG_PRINT(retval); DEBUG_PRINT(F(" NRC "));
      DEBUG_PRINTLN2(retval, HEX);
    } else {
      isEstablished = true;
    }
  } else {
    // 데이터 읽기 세션 설정

    diag.tx_id = 0x7E0;
    diag.rx_id = 0x7E8;
    diag.sid = UDS_SID_READ_DATA_BY_ID;
  for (uint8_t j = 0; j < numofcount; j++) {
    ds[0] = dataSets[j][0];
    ds[1] = dataSets[j][1];
    diag.Data = ds;
    diag.len = 2;
    
    if (retval = uds.Session(&diag)) {
      DEBUG_PRINT(F("UDS Session Error "));
      DEBUG_PRINT(retval); DEBUG_PRINT(F(" NRC "));
      DEBUG_PRINTLN2(retval, HEX);
    } else {
      // uds.print_buffer(diag.Data,diag.len);
      data += readDateTime();
      data += " ";
//      data+= "Data Set ";
//      data+= j;
      for (int i = 0; i < diag.len; i++) {  // 수신 데이터 기록
        data+= String(diag.Data[i], HEX);
        data.toUpperCase();                // Convert the String to uppercase
        if (i < diag.len - 1) data += " ";
      }
      if (j < numofcount - 1) data += "\n";
    }
  }
  mySDWrite(data);
  DEBUG_PRINTLN(data);
  }
}

void readOBD2data() {
/*  String data;
  uint8_t pid=0x00;
  struct Session_t diag;
  uint16_t retval=0;

  diag.tx_id=0x7E0;
  diag.rx_id=0x7E8;
  diag.sid=OBD_MODE_SHOW_CURRENT_DATA;
  diag.Data=&pid;
  diag.len=1;
  if(retval=uds.Session(&diag))
  {
    DEBUG_PRINT(F("OBD2 Error "));
    DEBUG_PRINT(retval); DEBUG_PRINT(F(" NRC "));
    DEBUG_PRINTLN2(retval,HEX);
  }
  else
  {
    uint32_t pids=(uint32_t)diag.Data[0]<<24 | (uint32_t)diag.Data[1]<<16 | (uint32_t)diag.Data[2]<<8 | (uint32_t)diag.Data[3];

    for(uint8_t i=0; i<32;i++) //4 Bytes PIDs as bitfield
    { 
      DEBUG_PRINT(F("PID ")); DEBUG_PRINT(32-i);
      if(pids & ((uint32_t)1<<i)) DEBUG_PRINTLN(F(" yes")); else DEBUG_PRINTLN(F(" no"));
    }
  }
  delay(1000); */
}
