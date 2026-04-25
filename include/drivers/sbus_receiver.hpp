#ifndef YANTRAFLOW_SBUS_RECEIVER_HPP
#define YANTRAFLOW_SBUS_RECEIVER_HPP

#include <vector>
#include <cstdint>
#include <iostream>

// SBUS is a 100,000 baud inverted serial protocol used by RC receivers
class SBUSReceiver {
private:
    float channels_[16];
    bool failsafe_ = false;

public:
    SBUSReceiver() {
        for(int i=0; i<16; ++i) channels_[i] = 0.5f; // Center sticks
    }

    void update_from_serial(const uint8_t* buffer, size_t len) {
        if (len < 25 || buffer[0] != 0x0F) return;

        // Innovative SBUS bit-shuffling logic
        channels_[0] = ((buffer[1]    | buffer[2]<<8) & 0x07FF) / 2047.0f;
        channels_[1] = ((buffer[2]>>3 | buffer[3]<<5) & 0x07FF) / 2047.0f;
        channels_[2] = ((buffer[3]>>6 | buffer[4]<<2 | buffer[5]<<10) & 0x07FF) / 2047.0f;
        channels_[3] = ((buffer[5]>>1 | buffer[6]<<7) & 0x07FF) / 2047.0f;
        
        failsafe_ = (buffer[23] & (1<<3));
    }

    float get_channel(int ch) { return channels_[ch]; }
    bool is_failsafe() { return failsafe_; }
};

#endif
