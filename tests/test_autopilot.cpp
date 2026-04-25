/**
 * @file test_autopilot.cpp
 * @author Dr. Aurthur Vimalachandran, PhD
 * @brief Comprehensive Logic Testing for YantraFlow Flight Systems.
 */

#include "../include/math/pid.hpp"
#include "../include/math/navigation.hpp"
#include "../include/math/mixer.hpp"
#include "../include/math/swarm_logic.hpp"
#include "../include/math/ahrs.hpp"
#include <iostream>
#include <cassert>
#include <vector>

void test_pid() {
    PIDController pid(2.0f, 0.5f, 0.1f);
    float out = pid.compute(10.0f, 0.0f, 0.01f);
    assert(out > 0); // Should respond to error
    std::cout << "[TEST] PID Controller Logic: PASSED\n";
}

void test_navigation() {
    double dist = NavigationMath::haversine_distance(12.9716, 77.5946, 12.9784, 77.5906);
    assert(dist > 800 && dist < 900);
    double bearing = NavigationMath::calculate_bearing(12.9716, 77.5946, 12.9784, 77.5906);
    assert(bearing > 300 && bearing < 350); // North-West direction
    std::cout << "[TEST] Navigation/Spherical Math: PASSED\n";
}

void test_mixer() {
    UniversalMixer quad(FrameType::QUADCOPTER_X);
    // Thrust only, no rotation
    MotorOutputs out = quad.mix(0.5f, 0.0f, 0.0f, 0.0f);
    for(float m : out.channels) assert(m == 0.5f);
    
    UniversalMixer rover(FrameType::ROVER);
    // Move forward, no turn
    MotorOutputs r_out = rover.mix(0.5f, 0.0f, 0.0f, 0.0f);
    assert(r_out.channels.size() == 2);
    assert(r_out.channels[0] == 0.5f && r_out.channels[1] == 0.5f);
    std::cout << "[TEST] Universal Mixer Logic: PASSED\n";
}

void test_swarm() {
    SwarmEngine engine;
    SwarmPeerState me = {101, 12.9716, 77.5946, 0, 0, 0};
    // Neighbor 1 meter away to the East
    std::vector<SwarmPeerState> neighbors = {{102, 12.9716, 77.5947, 0, 0, 0}};
    
    SwarmCommand cmd = engine.compute_boids(me, neighbors);
    assert(cmd.target_vx < 0); // Should steer West (away) to separate
    std::cout << "[TEST] Swarm Boids Logic: PASSED\n";
}

int main() {
    std::cout << "====================================================\n";
    std::cout << " YantraFlow - SCIENTIFIC LOGIC VALIDATION SUITE      \n";
    std::cout << " Lead: Dr. Aurthur Vimalachandran, PhD              \n";
    std::cout << "====================================================\n";
    
    try {
        test_pid();
        test_navigation();
        test_mixer();
        test_swarm();
        std::cout << "====================================================\n";
        std::cout << " ALL SCIENTIFIC LOGIC TESTS PASSED SUCCESSFULLY    \n";
    } catch (const std::exception& e) {
        std::cerr << "[FATAL] Logic Test Failed: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
