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
constexpr uint8_t HAND_REPLY_MODE = REPLY_POS | REPLY_TOUCH;



// Using Serial1 for hardware UART communication
#define HAND_SERIAL Serial1
// const int HAND_BAUD = 460800;
const int HAND_BAUD = 230400;
// const int HAND_BAUD = 115200;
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
