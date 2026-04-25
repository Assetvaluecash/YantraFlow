/**
 * @file main.cpp
 * @author Dr. Aurthur Vimalachandran, PhD (Rocket and Aeronautical Engineering)
 * @brief Main entry point for YantraFlow Open-Source Autopilot System.
 * @copyright Copyright (c) 2026
 */

#include "../include/realtime_scheduler.hpp"
#include "../include/control_loop.hpp"
#include <iostream>

int main() {
    std::cout << "====================================================\n";
    std::cout << " YantraFlow - AUTOPILOT CONTROL PLATFORM             \n";
    std::cout << " Lead Engineer: Dr. Aurthur Vimalachandran, PhD     \n";
    std::cout << "====================================================\n";
    
    extern GPSDriver gps_module;
    gps_module.start();

    RealtimeScheduler scheduler;
    auto control_task = std::make_unique<ControlLoopTask>(101); // Drone ID 101

    control_task->load_mission({
        {12.9716, 77.5946, 100.0f},
        {12.9784, 77.5906, 100.0f}
    });

    scheduler.add_periodic_task(std::move(control_task), 1, 0);
    scheduler.join_all();

    gps_module.stop();
    return 0;
}
