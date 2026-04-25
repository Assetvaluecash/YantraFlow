#ifndef YANTRAFLOW_PWM_DRIVER_HPP
#define YANTRAFLOW_PWM_DRIVER_HPP

#include <iostream>
#include <vector>
#include <algorithm>

#ifdef __linux__
#include <fcntl.h>
#include <unistd.h>
// Standard Linux PWM interface via sysfs: /sys/class/pwm/pwmchip0/
#endif

class MotorPWM {
private:
    std::vector<int> channels_ = {0, 1, 2, 3}; // Quad motors
    bool mock_mode_ = true;

public:
    MotorPWM(bool mock = true) : mock_mode_(mock) {
        if (!mock_mode_) {
            std::cout << "[HARDWARE] Initializing Linux sysfs PWM channels...\n";
            // Logic to export PWM pins in Linux
        }
    }

    void set_thrust(int channel, float thrust) {
        // thrust: 0.0 to 1.0
        float pulse_ms = 1.0f + thrust; // 1.0ms (0%) to 2.0ms (100%)
        
        if (mock_mode_) {
            // In mock mode, we just log internal state for the dashboard
            return;
        }

        // Linux hardware write logic
        // Write pulse_ms * 1000000 to /sys/class/pwm/pwmchip0/pwmX/duty_cycle
    }

    void update_all(const std::vector<float>& thrusts) {
        for (size_t i = 0; i < thrusts.size() && i < channels_.size(); ++i) {
            set_thrust(i, thrusts[i]);
        }
    }
};

#endif
