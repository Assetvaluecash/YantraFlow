#ifndef YantraFlow_AHRS_HPP
#define YantraFlow_AHRS_HPP

#include <cmath>

struct Attitude {
    float roll;
    float pitch;
    float yaw;
};

class ComplementaryFilter {
private:
    float alpha_; // Trust factor: usually 0.98 (trust gyro), 0.02 (trust accel)
    Attitude current_attitude_{0.0f, 0.0f, 0.0f};

public:
    ComplementaryFilter(float alpha = 0.98f) : alpha_(alpha) {}

    Attitude update(float dt, float accel_x, float accel_y, float accel_z, 
                    float gyro_x, float gyro_y, float gyro_z) 
    {
        // 1. Integrate Gyroscope data to get fast, short-term angle changes
        // Gyro data is in degrees/sec
        float pitch_gyro = current_attitude_.pitch + (gyro_x * dt);
        float roll_gyro = current_attitude_.roll + (gyro_y * dt);

        // 2. Use Accelerometer to get absolute gravity vector (long-term stable)
        // Convert accel vectors to angles in degrees
        float pitch_accel = atan2(accel_y, sqrt(accel_x*accel_x + accel_z*accel_z)) * 180.0f / M_PI;
        float roll_accel = atan2(-accel_x, accel_z) * 180.0f / M_PI;

        // 3. Complementary Filter Equation: Combine them
        current_attitude_.pitch = (alpha_ * pitch_gyro) + ((1.0f - alpha_) * pitch_accel);
        current_attitude_.roll = (alpha_ * roll_gyro) + ((1.0f - alpha_) * roll_accel);
        
        // Yaw relies purely on gyro unless we have a magnetometer
        current_attitude_.yaw += (gyro_z * dt);

        return current_attitude_;
    }

    Attitude get_attitude() const {
        return current_attitude_;
    }
};

#endif
