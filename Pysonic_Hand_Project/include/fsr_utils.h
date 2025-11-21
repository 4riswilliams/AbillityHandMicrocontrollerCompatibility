#pragma once

#include <cstdint>
#include <cmath>
#include <limits>
#include <cstdio>
#include <cstddef>
#include <cstdint>

// Constants from PSYONIC docs
constexpr float ADC_REF_VOLT      = 3.3f;
constexpr float ADC_COUNTS        = 4096.0f;
constexpr float FSR_R_FIXED       = 33000.0f;   // 33k series resistor
constexpr float FSR_R_OFFSET      = 10000.0f;   // +10k term
constexpr float FSR_C1            = 121591.0f;  // conductance→force constant
constexpr float FSR_C2            = 0.878894f;  // offset

inline float adcToVoltage(uint16_t D)
{
    return static_cast<float>(D) * (ADC_REF_VOLT / ADC_COUNTS);
}

inline float voltageToResistance(float V)
{
    if (V <= 1e-6f) {
        // essentially open circuit -> infinite R
        return std::numeric_limits<float>::infinity();
    }
    return (FSR_R_FIXED / V) + FSR_R_OFFSET;   // Ohms
}

inline float resistanceToForce(float R)
{
    if (!std::isfinite(R)) {
        // no touch -> no force
        return 0.0f;
    }

    float F = FSR_C1 * (1.0f / R) + FSR_C2;  // Newtons (approx)
    //if (F < 0.0f) F = 0.0f;                  // clamp negatives
    return F;
}
// debug the packets being received
inline void debugFsrPacket(const uint8_t* data, std::size_t len)
{
    std::printf("[FSR PACKET] len=%zu bytes: ", len);
    for (std::size_t i = 0; i < len; ++i) {
        std::printf("%02X ", data[i]);
    }
    std::printf("\n");
}

// Convenience: go straight from ADC (0–4095) to force [N]
// Convenience: go straight from ADC (0–4095) to force [N]
// DEBUG VERSION: prints intermediate values
inline float adcToForce(uint16_t D)
{
    float V = adcToVoltage(D);
    float R = voltageToResistance(V);
    float F = resistanceToForce(R);

    std::printf("[FSR_DEBUG] D=%u  V=%.6f V  R=%.2f ohms  F=%.6f N\n",
                D, V, R, F);

    return F;
}



