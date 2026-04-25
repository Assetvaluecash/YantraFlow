#ifndef YantraFlow_MPU6050_HPP
#define YantraFlow_MPU6050_HPP

#include "i2c_bus.hpp"
#include <memory>

class MPU6050 {
private:
    std::shared_ptr<I2CBus> bus_;
    static const uint8_t ADDRESS = 0x68;
    
    // Registers
    static const uint8_t PWR_MGMT_1 = 0x6B;
    static const uint8_t ACCEL_XOUT_H = 0x3B;

    // Conversion factors (based on default +/- 2g and +/- 250deg/s config)
    const float ACCEL_SCALE = 16384.0f;
    const float GYRO_SCALE = 131.0f;

public:
    struct SensorData {
        float accel_x, accel_y, accel_z; // In G's
        float gyro_x, gyro_y, gyro_z;    // In degrees/sec
    };

    MPU6050(std::shared_ptr<I2CBus> bus) : bus_(bus) {
        bus_->set_slave_address(ADDRESS);
        
        // Wake up MPU6050 as it starts in sleep mode
        bus_->write_byte(PWR_MGMT_1, 0x00);
    }

    SensorData read() {
        bus_->set_slave_address(ADDRESS);
        
        uint8_t buffer[14];
        // Read 14 bytes starting from ACCEL_XOUT_H
        // Order: Accel X/Y/Z, Temp, Gyro X/Y/Z (each 2 bytes, MSB first)
        bus_->read_bytes(ACCEL_XOUT_H, buffer, 14);

        SensorData data;
        
        // Combine MSB and LSB
        int16_t ax = (buffer[0] << 8) | buffer[1];
        int16_t ay = (buffer[2] << 8) | buffer[3];
        int16_t az = (buffer[4] << 8) | buffer[5];
        
        int16_t gx = (buffer[8] << 8) | buffer[9];
        int16_t gy = (buffer[10] << 8) | buffer[11];
        int16_t gz = (buffer[12] << 8) | buffer[13];

        // Convert to physical units
        data.accel_x = ax / ACCEL_SCALE;
        data.accel_y = ay / ACCEL_SCALE;
        data.accel_z = az / ACCEL_SCALE;
        
        data.gyro_x = gx / GYRO_SCALE;
        data.gyro_y = gy / GYRO_SCALE;
        data.gyro_z = gz / GYRO_SCALE;

        return data;
    }
};

#endif
