#ifndef YANTRAFLOW_SITL_PHYSICS_HPP
#define YANTRAFLOW_SITL_PHYSICS_HPP

#include <cmath>
#include <vector>

struct DroneState {
    float roll, pitch, yaw;
    float roll_rate, pitch_rate, yaw_rate;
    float x, y, z;
    float vx, vy, vz;
};

class SITLSimulator {
private:
    DroneState state_;
    float mass_ = 1.0f; // 1kg drone
    float arm_length_ = 0.25f; // 250mm
    float k_thrust_ = 15.0f; // 15N max thrust per motor
    float k_torque_ = 0.5f;

public:
    SITLSimulator() {
        state_ = {0,0,0, 0,0,0, 0,0,0, 0,0,0};
    }

    void step(const std::vector<float>& motor_thrusts, float dt) {
        // Simple Quad-X Physics Math
        // Motor order: Front-Right, Rear-Left, Front-Left, Rear-Right
        
        // 1. Calculate Torques (Roll, Pitch, Yaw)
        float roll_torque = (motor_thrusts[1] + motor_thrusts[2] - motor_thrusts[0] - motor_thrusts[3]) * arm_length_;
        float pitch_torque = (motor_thrusts[1] + motor_thrusts[3] - motor_thrusts[0] - motor_thrusts[2]) * arm_length_;
        float yaw_torque = (motor_thrusts[0] + motor_thrusts[1] - motor_thrusts[2] - motor_thrusts[3]) * k_torque_;

        // 2. Angular Acceleration (F = ma -> T = Ia)
        state_.roll_rate += (roll_torque / 0.01f) * dt;
        state_.pitch_rate += (pitch_torque / 0.01f) * dt;
        state_.yaw_rate += (yaw_torque / 0.02f) * dt;

        // 3. Integrate to Angles
        state_.roll += state_.roll_rate * dt;
        state_.pitch += state_.pitch_rate * dt;
        state_.yaw += state_.yaw_rate * dt;

        // 4. Vertical Acceleration (Gravity vs Thrust)
        float total_thrust = (motor_thrusts[0] + motor_thrusts[1] + motor_thrusts[2] + motor_thrusts[3]) * k_thrust_;
        float acc_z = (total_thrust * cos(state_.roll) * cos(state_.pitch) - 9.81f * mass_) / mass_;
        
        state_.vz += acc_z * dt;
        state_.z += state_.vz * dt;
        if (state_.z < 0) { state_.z = 0; state_.vz = 0; } // Ground collision
    }

    DroneState get_state() { return state_; }
};

#endif
