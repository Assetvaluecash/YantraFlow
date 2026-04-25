#include "../include/control_loop.hpp"
#include <iostream>

extern GPSDriver gps_module;
extern TelemetryLink telemetry;
extern UniversalMixer drone_mixer;
extern PIDController roll_pid;
extern PIDController pitch_pid;

void ControlLoopTask::execute() {
    iteration_++;
    float dt = 0.001f;

    // 1. SENSE
    GPSData gps = gps_module.get_latest();
    
    // 2. SWARM CONSCIOUSNESS
    // Every 100ms, broadcast our position to the flock
    if (iteration_ % 100 == 0) {
        swarm_link_.broadcast_state(gps.latitude, gps.longitude, 0.0f, 0.0f);
    }
    
    auto neighbors = swarm_link_.receive_neighbors();
    
    // 3. SWARM LOGIC
    float target_vx = 0, target_vy = 0;
    if (current_mode_ == FlightMode::SWARM_MODE && !neighbors.empty()) {
        SwarmPeerState me = { 0, gps.latitude, gps.longitude, 0, 0, 0, 0 };
        SwarmCommand sc = swarm_engine_.compute_boids(me, neighbors);
        target_vx = sc.target_vx;
        target_vy = sc.target_vy;
    }

    // 4. CONTROL (Simplified for swarm demo)
    float roll_out = roll_pid.compute(target_vx, 0.0f, dt);
    float pitch_out = pitch_pid.compute(target_vy, 0.0f, dt);

    // 5. ACTUATE
    MotorOutputs m_outs = drone_mixer.mix(0.6f, roll_out, pitch_out, 0.0f);
    motors_.update_all(m_outs.channels);

    if (iteration_ % 1000 == 0 && !neighbors.empty()) {
        std::cout << "[SWARM] Coordinated flight with " << neighbors.size() << " peers.\n";
    }
}
