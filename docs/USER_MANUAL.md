# YantraFlow - Technical User Manual
Author: Dr. Aurthur Vimalachandran, PhD

## 1. System Setup
The YantraFlow system requires a Linux-based SBC (Single Board Computer) such as an NVIDIA Jetson Nano or Raspberry Pi 4.

### 1.1 Hardware Connections
- **IMU (MPU6050):** Connect to I2C pins (SDA/SCL).
- **GPS (UBlox):** Connect to UART pins (TX/RX).
- **RC Receiver (SBUS):** Connect to a Serial port with signal inversion.
- **Motors (ESC):** Connect to PWM 1-4.

## 2. Operation
### 2.1 Boot Sequence
Power on the drone. The C++ RT_CORE will initialize the 1000Hz scheduler. The Python AI perception will boot once the camera feed is active.

### 2.2 Flight Modes
- **Normal:** Full manual/autonomous control with active link.
- **Dark Mode:** Triggered automatically upon jamming detection. AI-driven collision avoidance becomes primary.
- **Swarm:** P2P decentralized coordination.

## 3. Maintenance
Logs are saved in `.YantraFlow` binary format. Use the provided Python analysis tools to decode flight data for debugging.

---
*For technical support, consult the Architecture Documentation.*
