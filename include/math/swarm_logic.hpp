#ifndef YANTRAFLOW_SWARM_LOGIC_HPP
#define YANTRAFLOW_SWARM_LOGIC_HPP

#include "telemetry/swarm_link.hpp"
#include <cmath>
#include <vector>

struct SwarmCommand {
    float target_vx, target_vy;
};

class SwarmEngine {
private:
    float separation_dist_ = 5.0f; // 5 meters
    float cohesion_weight_ = 0.1f;
    float alignment_weight_ = 0.05f;

public:
    SwarmCommand compute_boids(const SwarmPeerState& me, const std::vector<SwarmPeerState>& neighbors) {
        float sep_x = 0, sep_y = 0;
        float coh_x = 0, coh_y = 0;
        float ali_x = 0, ali_y = 0;

        if (neighbors.empty()) return {0, 0};

        for (const auto& n : neighbors) {
            // Simple Cartesian distance (YantraFlow HQ Local)
            float dx = (n.lon - me.lon) * 111000.0f;
            float dy = (n.lat - me.lat) * 111000.0f;
            float dist = sqrt(dx*dx + dy*dy);

            // 1. Separation (Avoid crashing)
            if (dist < separation_dist_) {
                sep_x -= dx / dist;
                sep_y -= dy / dist;
            }

            // 2. Cohesion (Stay with flock)
            coh_x += dx;
            coh_y += dy;

            // 3. Alignment (Follow flock direction)
            ali_x += n.vx;
            ali_y += n.vy;
        }

        int count = neighbors.size();
        SwarmCommand cmd;
        cmd.target_vx = (sep_x * 1.0f) + (coh_x/count * cohesion_weight_) + (ali_x/count * alignment_weight_);
        cmd.target_vy = (sep_y * 1.0f) + (coh_y/count * cohesion_weight_) + (ali_y/count * alignment_weight_);

        return cmd;
    }
};

#endif
