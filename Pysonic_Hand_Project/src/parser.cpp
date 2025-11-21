#include "parser.h"

#include <stdio.h>

/* Takes in a pointer to data array and the size of that array.  Depending on
mode will parse the packet and update the hand's properties */
int parse_packet(uint8_t *data, const uint16_t &packet_size, Hand &hand,
                 const uint8_t &r_mode) {
  uint8_t header;      // Not currently used
  int16_t val;         // Data placeholder for single byte
  uint16_t offset = 0; // Current offset / idx in data
  uint8_t hot_cold;    // Not currently used
  uint8_t fsr_idx = 0;
printf("[PARSE] r_mode=%u packet_size=%u offset_before_fsr=%u\n",
            r_mode, packet_size, offset);
printf("[PARSE] Next 24 bytes before FSR unpack:\n");
for (int i = 0; i < 24 && offset + i < packet_size; ++i) {
    printf("%02X ", data[offset + i]);
}
printf("\n");

  switch (r_mode) {
  case 0:
    if (packet_size != 71) {
      printf("Bad Packet Size");
      return -1;
    }
    std::memcpy(&header, data + offset, 1);
    ++offset;

    for (uint8_t i = 0; i < 6; ++i) {
      std::memcpy(&val, data + offset, 2);
      offset += 2;
      hand.pos[i] = val * DEGREES_CONSTANT_INV;
      std::memcpy(&val, data + offset, 2);
      offset += 2;
      hand.cur[i] = val / C;
    }
// FSRs: unpack from packed 12-bit values
while (offset + 3 <= 70 && fsr_idx + 1 < hand.fsr.size()) {
    // First 2 bytes
    std::memcpy(&val, data + offset, 2);
    offset += 2;
    uint16_t raw0 = static_cast<uint16_t>(val);
    hand.fsr[fsr_idx] = raw0 & 0x0FFF;
    printf("[PARSE_FSR] fsr[%u] raw0=0x%04X -> %u\n",
                fsr_idx, raw0, hand.fsr[fsr_idx]);
    ++fsr_idx;

    // Next 2 bytes
    std::memcpy(&val, data + offset, 2);
    offset += 2;
    uint16_t raw1 = static_cast<uint16_t>(val);
    hand.fsr[fsr_idx] = (raw1 & 0xFFF0) >> 4;
    printf("[PARSE_FSR] fsr[%u] raw1=0x%04X >>4 -> %u\n",
                fsr_idx, raw1, hand.fsr[fsr_idx]);
    ++fsr_idx;
}

    //while (offset < 70) {
      //std::memcpy(&val, data + offset++, 2);
      //hand.fsr[fsr_idx++] = val & 0x0FFF;
      //std::memcpy(&val, data + offset++, 2);
      //hand.fsr[fsr_idx++] = (val & 0xFFF0) >> 4;
      //++offset;
    //}

    std::memcpy(&hot_cold, data + offset, 1);
    return 0;

  case 1:
    if (packet_size != 71) {
      printf("Bad Packet Size");
      return -1;
    }
    std::memcpy(&header, data + offset, 1);
    ++offset;

    for (uint8_t i = 0; i < 6; ++i) {
      std::memcpy(&val, data + offset, 2);
      offset += 2;
      hand.pos[i] = val * DEGREES_CONSTANT_INV;
      std::memcpy(&val, data + offset, 2);
      offset += 2;
      hand.vel[i] = val * (VELOCITY_CONSTANT_INV / 4);
    }
    // FSRs: unpack from packed 12-bit values

    while (offset + 3 <= 70 && fsr_idx + 1 < hand.fsr.size()) {
    // First 2 bytes
    std::memcpy(&val, data + offset, 2);
    offset += 2;
    uint16_t raw0 = static_cast<uint16_t>(val);
    hand.fsr[fsr_idx] = raw0 & 0x0FFF;
    printf("[PARSE_FSR] fsr[%u] raw0=0x%04X -> %u\n",
                fsr_idx, raw0, hand.fsr[fsr_idx]);
    ++fsr_idx;

    // Next 2 bytes
    std::memcpy(&val, data + offset, 2);
    offset += 2;
    uint16_t raw1 = static_cast<uint16_t>(val);
    hand.fsr[fsr_idx] = (raw1 & 0xFFF0) >> 4;
    printf("[PARSE_FSR] fsr[%u] raw1=0x%04X >>4 -> %u\n",
                fsr_idx, raw1, hand.fsr[fsr_idx]);
    ++fsr_idx;
}


    //while (offset < 70) {
      //std::memcpy(&val, data + offset++, 2);
      //hand.fsr[fsr_idx++] = val & 0x0FFF;
      //std::memcpy(&val, data + offset++, 2);
      //hand.fsr[fsr_idx++] = (val & 0xFFF0) >> 4;
      //++offset;
   // }

    std::memcpy(&hot_cold, data + offset, 1);
    return 0;

  case 2:
    if (packet_size != 38) {
      printf("Bad Packet Size");
      return -1;
    }
    std::memcpy(&header, data + offset, 1);
    ++offset;

    for (uint8_t i = 0; i < 6; ++i) {
      std::memcpy(&val, data + offset, 2);
      offset += 2;
      hand.pos[i] = val * DEGREES_CONSTANT_INV;
      std::memcpy(&val, data + offset, 2);
      offset += 2;
      hand.cur[i] = val / C;
    }

    for (uint8_t i = 0; i < 6; ++i) {
      std::memcpy(&val, data + offset, 2);
      offset += 2;
      hand.vel[i] = val * (VELOCITY_CONSTANT_INV / 4);
    }

    std::memcpy(&hot_cold, data + offset, 1);
    return 0;
  }

  return -1;
}
