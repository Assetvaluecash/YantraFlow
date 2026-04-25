#ifndef YantraFlow_MIXER_HPP
#define YantraFlow_MIXER_HPP

#include <vector>
#include <algorithm>
#include <iostream>

enum class FrameType {
    QUADCOPTER_X,
    FIXED_WING,
    ROVER
};

struct MotorOutputs {
    std::vector<float> channels; // PWM values (typically 0.0 to 1.0)
};

class UniversalMixer {
private:
    FrameType type_;

public:
    UniversalMixer(FrameType type) : type_(type) {}

    MotorOutputs mix(float thrust, float roll_pid, float pitch_pid, float yaw_pid) {
        MotorOutputs out;

        if (type_ == FrameType::QUADCOPTER_X) {
            out.channels.resize(4);
            // Quad X configuration
            // Motor 1 (Front Right, CCW): Thrust - Roll - Pitch + Yaw
            out.channels[0] = thrust - roll_pid - pitch_pid + yaw_pid;
            // Motor 2 (Rear Left, CCW):   Thrust + Roll + Pitch + Yaw
            out.channels[1] = thrust + roll_pid + pitch_pid + yaw_pid;
            // Motor 3 (Front Left, CW):   Thrust + Roll - Pitch - Yaw
            out.channels[2] = thrust + roll_pid - pitch_pid - yaw_pid;
            // Motor 4 (Rear Right, CW):   Thrust - Roll + Pitch - Yaw
            out.channels[3] = thrust - roll_pid + pitch_pid - yaw_pid;
            
        } else if (type_ == FrameType::FIXED_WING) {
            out.channels.resize(4);
            // Channel 0: Main Propeller (Thrust only)
            out.channels[0] = thrust;
            // Channel 1: Ailerons (Roll)
            out.channels[1] = 0.5f + roll_pid; // 0.5 is center servo
            // Channel 2: Elevator (Pitch)
            out.channels[2] = 0.5f + pitch_pid;
            // Channel 3: Rudder (Yaw)
            out.channels[3] = 0.5f + yaw_pid;

        } else if (type_ == FrameType::ROVER) {
            out.channels.resize(2);
            // Skid-steer / Tank tracks configuration
            // Channel 0: Left Motor
            out.channels[0] = thrust + yaw_pid;
            // Channel 1: Right Motor
            out.channels[1] = thrust - yaw_pid;
            // Roll and Pitch are ignored for a ground rover
        }

        // Clamp all outputs to valid PWM ranges (0.0 to 1.0)
        for (float& val : out.channels) {
            val = std::max(0.0f, std::min(1.0f, val));
        }

        return out;
    }
};

#endif
