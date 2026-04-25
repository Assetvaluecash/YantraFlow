#ifndef YANTRAFLOW_TELEMETRY_LINK_HPP
#define YANTRAFLOW_TELEMETRY_LINK_HPP

#include <string>
#include <vector>
#include <iostream>
#include <cstdint>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

// Custom Binary Packet Structure for YantraFlow Autopilot
#pragma pack(push, 1)
struct TelemetryPacket {
    uint8_t magic = 0xAC;      // YantraFlow Magic Byte
    uint32_t timestamp;        // ms since boot
    float roll, pitch, yaw;    // Attitude
    double lat, lon;           // GPS position
    float alt;                 // Altitude
    uint8_t flight_mode;       // 0=Normal, 1=Jammed
    uint8_t hmac[32];          // SHA256 signature for security
};
#pragma pack(pop)

class TelemetryLink {
private:
    int sock_ = -1;
    struct sockaddr_in dest_addr_;
    bool initialized_ = false;

public:
    TelemetryLink(const std::string& ip, int port) {
#ifdef _WIN32
        WSADATA wsa;
        if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) return;
#endif
        sock_ = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (sock_ < 0) return;

        dest_addr_.sin_family = AF_INET;
        dest_addr_.sin_port = htons(port);
        inet_pton(AF_INET, ip.c_str(), &dest_addr_.sin_addr);
        initialized_ = true;
        std::cout << "[Telemetry] Custom Binary Link initialized to " << ip << ":" << port << "\n";
    }

    void send_packet(const TelemetryPacket& pkt) {
        if (!initialized_) return;
        sendto(sock_, (const char*)&pkt, sizeof(pkt), 0, (struct sockaddr*)&dest_addr_, sizeof(dest_addr_));
    }

    ~TelemetryLink() {
#ifdef _WIN32
        if (sock_ != -1) closesocket(sock_);
        WSACleanup();
#else
        if (sock_ != -1) close(sock_);
#endif
    }
};

#endif
