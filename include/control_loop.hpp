#ifndef YANTRAFLOW_CONTROL_LOOP_HPP
#define YANTRAFLOW_CONTROL_LOOP_HPP

#include "realtime_scheduler.hpp"
#include "security_manager.hpp"
#include "drivers/gps_nmea.hpp"
#include "drivers/pwm_driver.hpp"
#include "drivers/sbus_receiver.hpp"
#include "math/ahrs.hpp"
#include "math/pid.hpp"
#include "math/mixer.hpp"
#include "math/navigation.hpp"
#include "math/swarm_logic.hpp"
#include "telemetry/udp_link.hpp"
#include "telemetry/blackbox.hpp"
#include "telemetry/swarm_link.hpp"

enum class FlightMode {
    NORMAL_LINK_ACTIVE,
    JAMMED_DARK_MODE,
    AUTONOMOUS_MISSION,
    SWARM_MODE
};

struct Waypoint {
    double lat;
    double lon;
    float alt;
};

class ControlLoopTask : public RealtimeTask {
private:
    long long iteration_ = 0;
    FlightMode current_mode_ = FlightMode::NORMAL_LINK_ACTIVE;
    
    // Hardware & Infrastructure
    MotorPWM motors_;
    SBUSReceiver receiver_;
    BlackboxLogger blackbox_;
    SwarmLink swarm_link_;
    SwarmEngine swarm_engine_;
    
    // Waypoint mission
    std::vector<Waypoint> mission_;
    int current_wp_ = 0;

public:
    ControlLoopTask(uint32_t drone_id) : motors_(true), swarm_link_(drone_id) {}
    void execute() override;
    const char* name() const override { return "YantraFlow_Control_1kHz"; }
    int priority() const override { return 99; }
};

#endif
