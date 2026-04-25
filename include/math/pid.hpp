#ifndef YantraFlow_PID_HPP
#define YantraFlow_PID_HPP

class PIDController {
private:
    float kp_, ki_, kd_;
    float integral_ = 0.0f;
    float previous_error_ = 0.0f;
    float output_limit_ = 1.0f; // Limit motor saturation (-1.0 to 1.0)
    
public:
    PIDController(float kp, float ki, float kd, float limit = 1.0f) 
        : kp_(kp), ki_(ki), kd_(kd), output_limit_(limit) {}

    float compute(float setpoint, float measured_value, float dt) {
        float error = setpoint - measured_value;
        
        // Proportional
        float p_out = kp_ * error;
        
        // Integral
        integral_ += error * dt;
        // Anti-windup (prevent integral from growing too massive)
        if (integral_ > output_limit_) integral_ = output_limit_;
        else if (integral_ < -output_limit_) integral_ = -output_limit_;
        
        float i_out = ki_ * integral_;
        
        // Derivative
        float derivative = (error - previous_error_) / dt;
        float d_out = kd_ * derivative;
        
        // Total Output
        float output = p_out + i_out + d_out;
        
        // Clamp output
        if (output > output_limit_) output = output_limit_;
        else if (output < -output_limit_) output = -output_limit_;
        
        previous_error_ = error;
        
        return output;
    }
};

#endif
