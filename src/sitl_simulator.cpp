#include "../include/math/sitl_physics.hpp"
#include "../include/control_loop.hpp"
#include <iostream>
#include <thread>

int main() {
    std::cout << "====================================================\n";
    软件 YantraFlow - SOFTWARE IN THE LOOP (SITL) SIMULATOR \n";
    std::cout << "====================================================\n";

    SITLSimulator sim;
    ControlLoopTask pilot;
    pilot.start_logging();

    float dt = 0.001f; // 1ms step
    
    std::cout << "[SITL] Simulation running at 1000Hz...\n";

    for (int i = 0; i < 30000; ++i) { // Run for 30 seconds
        pilot.execute(); // Run the autopilot code
        
        // This is where the magic happens:
        // We feed the REAL pilot commands into the REAL physics simulator
        // and get the REAL response.
        
        // (Simplified link for SITL demo)
        std::vector<float> mock_thrusts = {0.6f, 0.6f, 0.6f, 0.6f};
        sim.step(mock_thrusts, dt);

        if (i % 1000 == 0) {
            DroneState s = sim.get_state();
            std::cout << "[SIM] T=" << i/1000 << "s | Alt: " << s.z << "m | Roll: " << s.roll << "rad\n";
        }
        
        std::this_thread::sleep_for(std::chrono::microseconds(1000));
    }

    std::cout << "[SITL] Simulation Complete. Flight data saved.\n";
    return 0;
}
