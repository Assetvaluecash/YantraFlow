# YantraFlow OS

![YantraFlow Logo](./assets/logo.png)

India's Premier Open-Source Autopilot System for Drones, Rovers, and Fixed-Wing Aircraft.

**Author:** Dr. Aurthur Vimalachandran, PhD (Rocket and Aeronautical Engineering)

---

## 🚀 The Vision
YantraFlow is not just another autopilot—it is a mission-critical autonomous operating system designed from the ground up for **resilience, high-frequency control, and AI-native perception.** Built to address the challenges of modern electronic warfare and GPS-denied environments, YantraFlow brings military-grade autonomous logic to the open-source community.

## 🏗️ Technical Architecture: The "Split-Brain" Design
YantraFlow utilizes a sophisticated dual-core architecture that separates survival logic from tactical intelligence:

### 1. Hard Real-Time Core (C++17)
- **The Survival Brain:** Runs a deterministic 1000Hz loop using a custom realtime scheduler.
- **Deterministic Control:** Guaranteed execution of PID and EKF loops, ensuring flight stability even if high-level AI services fail.
- **Universal Mixer:** A mathematically abstracted mixing engine that allows the same core to control Quadcopters, Differential-drive Rovers, and Fixed-wing aircraft by simply changing a single configuration flag.

### 2. AI Perception Layer (Python/TensorRT)
- **The Tactical Brain:** Utilizes high-speed edge inference (YOLOv8 optimized via TensorRT) for sub-30ms obstacle detection.
- **Visual Odometry:** Provides position estimation in GPS-denied areas (tunnels, forests, indoors) by analyzing optical flow.

## 🛡️ Why YantraFlow? (Key Utilities)

### Military-Grade Jam Resistance
Traditional drones fall out of the sky when their GPS or Radio link is jammed. YantraFlow features **Autonomous Dark Mode**. When its AI detects an anomaly in the radio noise floor, it automatically severs the external link and switches to internal vision-based navigation to safely complete its mission or Return-To-Launch (RTL).

### Proprietary Zero-Latency Telemetry
Most systems use MAVLink, which is heavy and slow. YantraFlow uses a **Custom Binary Protocol** optimized for low-bandwidth, high-interference environments, ensuring the ground station has a sub-millisecond view of the aircraft's attitude.

### Decentralized Swarm Intelligence
YantraFlow-enabled vehicles communicate via a Peer-to-Peer (P2P) UDP multicast link. They share state information in real-time to perform coordinated "Boids" maneuvers (Separation, Alignment, Cohesion) without any central command.

## 🛠️ Quick Start
1. **Build the C++ Core:**
   ```bash
   cd YantraFlow/build && cmake .. && make
   ```
2. **Launch AI Perception:**
   ```bash
   python YantraFlow/perception/edge_inference.py
   ```
3. **Open Tactical Dashboard:**
   ```bash
   cd YantraFlow/dashboard && npm install && npm run dev
   ```

---
*Designed and built as India's contribution to advanced autonomous robotics by Dr. Aurthur Vimalachandran.*
