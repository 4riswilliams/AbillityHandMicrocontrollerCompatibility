#include "teensy_serial.h"
#include <Arduino.h>

#define HAND_SERIAL Serial1

// Call this once at startup
int autoconnect_serial(const uint32_t &baud_rate) {
    // Start USB serial so we can see debug prints on your Mac
    Serial.begin(115200);
    unsigned long t0 = millis();
    while (!Serial && (millis() - t0) < 4000) {
        // wait up to ~4s for USB serial to enumerate
    }

    Serial.println("[AUTO] autoconnect_serial() starting");

    // Start the UART to the hand
    HAND_SERIAL.begin(baud_rate);
    Serial.printf("[AUTO] HAND_SERIAL.begin(%lu)\n", baud_rate);

    // For hardware Serial1 this usually returns immediately,
    // but we’ll keep a timeout anyway.
    unsigned long start_time = millis();
    while (!HAND_SERIAL && (millis() - start_time) < 5000) {
        // optional small delay
        delay(10);
    }

    if (!HAND_SERIAL) {
        Serial.println("[AUTO] HAND_SERIAL not ready after 5s");
        return -1;
    }

    Serial.println("[AUTO] HAND_SERIAL ready");
    return 0;
}
void debug_raw_after_write() {
    delay(20);  // give the hand a moment to respond

    int avail = HAND_SERIAL.available();
    Serial.print("[RAW_AFTER_WRITE] available=");
    Serial.println(avail);

    for (int i = 0; i < avail; ++i) {
        uint8_t b = (uint8_t)HAND_SERIAL.read();
        Serial.printf("%02X ", b);
    }
    Serial.println();
}

int serial_write(uint8_t *data, uint16_t &size) {
    if (!HAND_SERIAL) {
        Serial.println("[WRITE_SERIAL] HAND_SERIAL not ready");
        return -1;
    }

    // DEBUG: dump the TX buffer
    Serial.print("[WRITE_SERIAL] TX ");
    Serial.print(size);
    Serial.print(" bytes: ");
    for (uint16_t i = 0; i < size; ++i) {
        Serial.printf("%02X ", data[i]);
    }
    Serial.println();

    size_t bytes_written = HAND_SERIAL.write((const uint8_t *)data, (size_t)size);
    Serial.print("[WRITE_SERIAL] wrote ");
    Serial.print(bytes_written);
    Serial.print(" of ");
    Serial.print(size);
    Serial.println(" bytes");
    // debug_raw_after_write();

    return (int)bytes_written;
}


int read_serial(uint8_t *readbuf, uint16_t &bufsize) {
  if (!HAND_SERIAL) {
    Serial.println("[READ_SERIAL] HAND_SERIAL not ready");
    return -1;
  }

  int bytes_available = HAND_SERIAL.available();
  if (bytes_available <= 0) {
    return 0;
  }

  uint16_t bytes_to_read = bytes_available;
  if (bytes_to_read > bufsize) {
    bytes_to_read = bufsize;
  }

  int bytes_read = HAND_SERIAL.readBytes(readbuf, bytes_to_read);

  Serial.print("[READ_SERIAL] available=");
  Serial.print(bytes_available);
  Serial.print(" read=");
  Serial.print(bytes_read);
  Serial.print(" bytes: ");
  for (int i = 0; i < bytes_read; ++i) {
    Serial.printf("%02X ", readbuf[i]);
  }
  Serial.println();

  return bytes_read;
}


void close_serial(void) {
    Serial.println("[AUTO] close_serial()");
    HAND_SERIAL.end();
}
