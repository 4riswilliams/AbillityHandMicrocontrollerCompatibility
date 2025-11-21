#pragma once

#include <chrono>
#include <array>

#include "hand.h"
#include "ppp.h"
#include "teensy_serial.h"
#include "fsr_utils.h"

const uint16_t BUFFER_SIZE = 512;
const uint16_t STUFFED_BUFFER_SIZE = BUFFER_SIZE * 2;

enum Command { POSITION, VELOCITY, CURRENT, DUTY };

class AHWrapper {
public:
  AHWrapper(const uint8_t &hand_addr, const uint32_t &b_rate);
  ~AHWrapper();
  int connect();
  int read_write_once(const std::array<float, 6> &cmd_values,
                      const Command &cmd, const uint8_t &reply_mode);
void get_fsr_forces(float* forces_out) const;
float get_fsr_force_for_site(int finger, int site) const;

  // int close();
  Hand hand;
  size_t n_reads = 0;
  size_t n_writes = 0;

private:
  std::array<uint8_t, BUFFER_SIZE> m_buffer;
  std::array<uint8_t, STUFFED_BUFFER_SIZE> m_stuffed_buffer;
  uint16_t m_buffer_idx;
  uint16_t m_stuffed_idx;
  const uint32_t baud_rate;
  std::chrono::time_point<std::chrono::steady_clock> start_time;
};