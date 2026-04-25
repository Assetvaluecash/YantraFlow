#ifndef YANTRAFLOW_SWARM_LINK_HPP
#define YANTRAFLOW_SWARM_LINK_HPP

#include <string>
#include <vector>
#include <cstdint>
#include <iostream>

#ifdef _WIN32
#include <winsock2.h>
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#endif

#pragma pack(push, 1)
struct SwarmPeerState {
    uint32_t drone_id;
    double lat, lon;
    float vx, vy, vz;
    uint32_t timestamp;
};
#pragma pack(pop)

class SwarmLink {
private:
    int sock_ = -1;
    struct sockaddr_in group_addr_;
    uint32_t my_id_;

public:
    SwarmLink(uint32_t drone_id, int port = 9005) : my_id_(drone_id) {
#ifdef _WIN32
        WSADATA wsa; WSAStartup(MAKEWORD(2,2), &wsa);
#endif
        sock_ = socket(AF_INET, SOCK_DGRAM, 0);
        
        group_addr_.sin_family = AF_INET;
        group_addr_.sin_port = htons(port);
        group_addr_.sin_addr.s_addr = inet_addr("239.0.0.1"); // Multicast Group
        
        // Setup for receiving and broadcasting to the group
        int loop = 1;
        setsockopt(sock_, IPPROTO_IP, IP_MULTICAST_LOOP, (const char*)&loop, sizeof(loop));
    }

    void broadcast_state(double lat, double lon, float vx, float vy) {
        SwarmPeerState state = { my_id_, lat, lon, vx, vy, 0, (uint32_t)time(NULL) };
        sendto(sock_, (const char*)&state, sizeof(state), 0, (struct sockaddr*)&group_addr_, sizeof(group_addr_));
    }

    std::vector<SwarmPeerState> receive_neighbors() {
        std::vector<SwarmPeerState> neighbors;
        char buffer[1024];
        struct sockaddr_in src_addr;
        socklen_t addr_len = sizeof(src_addr);
        
        // Non-blocking read (simplified for demo)
        while (true) {
            int len = recvfrom(sock_, buffer, sizeof(buffer), 0, (struct sockaddr*)&src_addr, &addr_len);
            if (len <= 0) break;
            SwarmPeerState* s = (SwarmPeerState*)buffer;
            if (s->drone_id != my_id_) neighbors.push_back(*s);
        }
        return neighbors;
    }
};

#endif
