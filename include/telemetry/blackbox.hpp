#ifndef YANTRAFLOW_BLACKBOX_HPP
#define YANTRAFLOW_BLACKBOX_HPP

#include <fstream>
#include <string>
#include <vector>
#include <chrono>

struct LogEntry {
    uint32_t timestamp;
    float roll, pitch, yaw;
    float m1, m2, m3, m4;
    uint8_t mode;
};

class BlackboxLogger {
private:
    std::ofstream log_file_;
    bool active_ = false;

public:
    void start(const std::string& filename) {
        log_file_.open(filename, std::ios::binary);
        active_ = log_file_.is_open();
        if (active_) std::cout << "[BLACKBOX] Recording started: " << filename << "\n";
    }

    void log(const LogEntry& entry) {
        if (!active_) return;
        log_file_.write((const char*)&entry, sizeof(entry));
    }

    void stop() {
        if (log_file_.is_open()) log_file_.close();
        active_ = false;
    }

    ~BlackboxLogger() { stop(); }
};

#endif
