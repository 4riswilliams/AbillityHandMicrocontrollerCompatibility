/*
#include <Arduino.h>
#include <wrapper.h>
#include <array>
#include <stdio.h>

#include "wrapper.h"
// Defining reply bits and using them for force communication
// Reply-mode bitmask (lower 4 bits of command byte)
constexpr uint8_t REPLY_NONE  = 0x00;
constexpr uint8_t REPLY_POS   = 0x01;
constexpr uint8_t REPLY_VEL   = 0x02;
constexpr uint8_t REPLY_CUR   = 0x04;
constexpr uint8_t REPLY_TOUCH = 0x08;  // FSR / touch data
// Ask for position + FSR/touch feedback every command
constexpr uint8_t HAND_REPLY_MODE = 0x0;



// Using Serial1 for hardware UART communication
#define HAND_SERIAL Serial1
const int HAND_BAUD = 460800;
AHWrapper wrapper = AHWrapper(0x50, HAND_BAUD);

// Build a union to hold the by structure and the float structure
union FloatArrayUnion {
  std::array<float, 6> floats;
  char buffer[24];
};


// Setup for python communication
FloatArrayUnion data_packet;
std::array<float, 6> cmd;

void setup() {
  Serial.begin(460800);
  HAND_SERIAL.begin(HAND_BAUD);

  for (int i = 0; i < 6; ++i) {
    cmd[i] = 0.0f;
  }
  
  // Wait for hand connection
  bool connecting = true;
  while (connecting && (millis() < 5000)) {
    int connect = wrapper.connect();
    if (connect != 0) {
      Serial.println("Looking for hand...");
      delay(100);
    } else {
      connecting = false;
      Serial.println("Successfully connected to hand!\n");
    }
  }

  if (connecting) {
    Serial.println("Failed to connect to hand. Exiting...");
    while(1);
  }
  digitalWrite(LED_BUILTIN, HIGH);
}

void loop() {
  // 1) Send a neutral (hold-still) position command every cycle.
  //    'cmd' was set to 0.0f for all 6 joints in setup()
  //    and we DO NOT change it here.
  wrapper.read_write_once(cmd, POSITION, HAND_REPLY_MODE);

  // 2) Get FSR forces in Newtons
  float forces[30];
  wrapper.get_fsr_forces(forces);

  // 3) Output forces as CSV so you can watch them live
  Serial.print("FSR,");
  for (int i = 0; i < 30; ++i) {
    if (i > 0) Serial.print(',');
    Serial.print(forces[i], 4);  // 4 decimal places
  }
  Serial.println();

  // 4) Small delay for ~50 Hz update rate
  delay(10000);
}



#include <Arduino.h>

#define HAND_SERIAL Serial1
const uint32_t HAND_BAUD = 460800;

// Simple helper: compute checksum as in your code:
// checksum = (-sum(body_bytes)) & 0xFF, where body_bytes = [addr, cmd, payload...]
uint8_t make_checksum(const uint8_t* body, size_t len) {
  int sum = 0;
  for (size_t i = 0; i < len; ++i) {
    sum += body[i];
  }
  return (uint8_t)((-sum) & 0xFF);
}

void send_position_cmd(uint8_t reply_mode_nibble) {
  uint8_t addr = 0x50;

  // cmd = 0x10 | reply_mode_nibble
  uint8_t cmd = 0x10 | (reply_mode_nibble & 0x0F);

  uint8_t body[1 + 1 + 12 + 1]; // addr + cmd + 6*2 pos + checksum
  size_t idx = 0;
  body[idx++] = addr;
  body[idx++] = cmd;

  // 6 joints = 12 bytes, all zeros for now
  for (int i = 0; i < 12; ++i) {
    body[idx++] = 0x00;
  }

  // checksum over body[0..idx-1], then append
  uint8_t chk = make_checksum(body, idx);
  body[idx++] = chk;

  // Now wrap with 0x7E delimiters and send
  Serial.print("[SNIF] TX cmd=0x");
  Serial.print(cmd, HEX);
  Serial.print(" body+chk: ");
  for (size_t i = 0; i < idx; ++i) {
    Serial.printf("%02X ", body[i]);
  }
  Serial.println();

  HAND_SERIAL.write(0x7E);
  HAND_SERIAL.write(body, idx);
  HAND_SERIAL.write(0x7E);
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 4000) {}

  Serial.println("\n[SNIF] Starting raw sniffer...");
  HAND_SERIAL.begin(HAND_BAUD);
  delay(100);
}

void loop() {
  // 1) Send a position command that *requests* touch/FSR in reply.
  // Try reply_mode_nibble = 0x09 (POS + TOUCH) first:
  send_position_cmd(0x09);

  // 2) Wait a bit for the hand to respond
  delay(20);

  // 3) Dump whatever we see on Serial1
  int avail = HAND_SERIAL.available();
  Serial.print("[SNIF] available=");
  Serial.println(avail);

  while (HAND_SERIAL.available() > 0) {
    uint8_t b = (uint8_t)HAND_SERIAL.read();
    Serial.printf("%02X ", b);
  }
  Serial.println();

  // 4) Slow down so you can read output
  delay(500);
}

*/
