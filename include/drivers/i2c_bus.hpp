#ifndef YantraFlow_I2C_BUS_HPP
#define YantraFlow_I2C_BUS_HPP

#include <cstdint>
#include <stdexcept>
#include <iostream>

#ifdef __linux__
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#endif

class I2CBus {
private:
    int file_descriptor_;
    bool is_mock_;

public:
    I2CBus(int bus_number, bool mock = false) : is_mock_(mock) {
        if (is_mock_) {
            std::cout << "[I2C] Initialized in Mock Mode.\n";
            return;
        }

#ifdef __linux__
        char filename[20];
        snprintf(filename, 19, "/dev/i2c-%d", bus_number);
        file_descriptor_ = open(filename, O_RDWR);
        if (file_descriptor_ < 0) {
            throw std::runtime_error("Failed to open I2C bus.");
        }
#else
        std::cout << "[I2C] Non-Linux system detected. Forcing Mock Mode.\n";
        is_mock_ = true;
#endif
    }

    ~I2CBus() {
#ifdef __linux__
        if (!is_mock_ && file_descriptor_ >= 0) close(file_descriptor_);
#endif
    }

    void set_slave_address(uint8_t addr) {
        if (is_mock_) return;
#ifdef __linux__
        if (ioctl(file_descriptor_, I2C_SLAVE, addr) < 0) {
            throw std::runtime_error("Failed to acquire bus access/talk to slave.");
        }
#endif
    }

    void write_byte(uint8_t reg, uint8_t data) {
        if (is_mock_) return;
#ifdef __linux__
        uint8_t buffer[2] = {reg, data};
        if (write(file_descriptor_, buffer, 2) != 2) {
            throw std::runtime_error("Failed to write to I2C bus.");
        }
#endif
    }

    uint8_t read_byte(uint8_t reg) {
        if (is_mock_) return 0x00; // Return dummy data
#ifdef __linux__
        if (write(file_descriptor_, &reg, 1) != 1) {
            throw std::runtime_error("Failed to write register address.");
        }
        uint8_t data;
        if (read(file_descriptor_, &data, 1) != 1) {
            throw std::runtime_error("Failed to read from I2C bus.");
        }
        return data;
#else
        return 0;
#endif
    }

    // Read multiple bytes (e.g., for pulling Accel/Gyro X/Y/Z all at once)
    void read_bytes(uint8_t reg, uint8_t* buffer, int length) {
        if (is_mock_) {
            for(int i=0; i<length; ++i) buffer[i] = 0;
            return;
        }
#ifdef __linux__
        if (write(file_descriptor_, &reg, 1) != 1) {
            throw std::runtime_error("Failed to write register address.");
        }
        if (read(file_descriptor_, buffer, length) != length) {
            throw std::runtime_error("Failed to read block from I2C bus.");
        }
#endif
    }
};

#endif
