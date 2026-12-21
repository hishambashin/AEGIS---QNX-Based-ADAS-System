# Autonomous Vehicle Safety Supervisor (AEGIS)

An independent real-time safety supervisor built on QNX SDP 8.0 and Raspberry Pi 5 that validates every autonomous driving command against physics and ADAS constraints, forcing a deterministic safe state within a sub-10 ms override deadline.

## Event & Team Details
- Event: QNX India Hackathon (State Level Hackathon, Sept 18-19, 2026)
- Theme: Automotive
- Team: Robo Rangers #10 (Chennai)
- Platform: QNX SDP 8.0 Microkernel (procnto) + Raspberry Pi 5

## Core Value Proposition
- Independent safety supervisor on QNX SDP 8.0 and Raspberry Pi 5.
- Physics-based validation of every driving command (rollover, obstacle, yaw mismatch, heartbeat).
- Sub-10 ms override deadline measured in nanoseconds from fault detection to GPIO activation.

## Hardware & Software Stack
| Component | Specification | Purpose |
| :--- | :--- | :--- |
| Compute Platform | Raspberry Pi 5 (4 cores) | Hosts QNX SDP 8.0 microkernel and I/O interfaces |
| RTOS | QNX SDP 8.0 (procnto) | Priority scheduling (SCHED_FIFO), IPC, resource manager |
| IMU Sensor | MPU-6050 (I2C /dev/i2c1, 0x68) | Gyro Z-axis yaw rate monitoring |
| Ultrasonic Sensor | HC-SR04 (GPIO 17 Trig, GPIO 27 Echo) | Obstacle distance via ClockCycles() with 1k/2k divider |
| Indicators | LEDs & Buzzer (GPIO) | Visual/audible safe-state feedback |
| Dashboard | HDMI 1920x1080 + CLI Logger | Shared memory telemetry (/dev/shmem/aegis_dash) |

## Repository Structure
- Readme.md - Project summary, hardware stack, benchmarks, and scalability notes.
- git_ignore.md - Git ignore rules for QNX SDP 8.0, C/C++ builds, and IDE artifacts.
- mit_license.md - MIT license for the project.
- qnx_requirements.txt - QNX toolchain, drivers, and hardware interface requirements.
- safety_supervisor_architecture.md - Five-process IPC design, core pinning, physics checks, and fault-injection results.
- supervisor_physics_check.c - Reference C logic for lateral-G rollover validation, yaw mismatch check, and speed envelope clamping.

## Benchmark Highlights
- Override latency (fault to GPIO): under 10 ms measured (typically 1-3 ms).
- Command-to-rejection latency: 200-500 us.
- Sensor heartbeat age (healthy): 5-30 ms (timeout threshold: 200 ms).
- CPU load (all five processes): 5-15% across 4 cores.
