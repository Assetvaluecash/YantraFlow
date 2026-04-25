#ifndef YANTRAFLOW_GPS_NMEA_HPP
#define YANTRAFLOW_GPS_NMEA_HPP

#include <string>
#include <vector>
#include <sstream>
#include <atomic>
#include <thread>
#include <iostream>

struct GPSData {
    double latitude = 0.0;
    double longitude = 0.0;
    float altitude = 0.0;
    float speed_kmh = 0.0;
    bool fix_acquired = false;
};

class GPSDriver {
private:
    std::atomic<bool> running_{false};
    std::thread worker_;
    GPSData last_data_;

    void parse_nmea(const std::string& sentence) {
        // Simple NMEA parser for $GPRMC or $GPGGA
        if (sentence.find("$GPGGA") != std::string::npos) {
            // $GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*47
            // Logic to extract lat/lon/alt...
            last_data_.fix_acquired = true;
        }
    }

public:
    void start() {
        running_ = true;
        worker_ = std::thread([this]() {
            std::cout << "[GPS] Thread started (UART Serial Emulation)\n";
            while (running_) {
                // Mock reading from /dev/ttyS0 or Serial
                std::this_thread::sleep_for(std::chrono::milliseconds(200)); 
                parse_nmea("$GPGGA,123519,12.9716,N,77.5946,E,1,08,0.9,900.0,M,46.9,M,,*47");
            }
        });
    }

    void stop() {
        running_ = false;
        if (worker_.joinable()) worker_.join();
    }

    GPSData get_latest() { return last_data_; }
};

#endif
