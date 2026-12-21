# Safety Supervisor Architecture & Validation (safety_supervisor_architecture.md)

## 1. Five-Process Microkernel Design
| Process | Priority (SCHED_FIFO) | Core Pinning | Role |
| :--- | :--- | :--- | :--- |
| Safety Supervisor | 85 | Core 0 | Resource manager at /dev/name/local/supervisor; validates physics & ADAS envelope |
| Recovery | 80 | Core 1 | State machine (NORMAL -> DEGRADED -> EMERGENCY_STOP), LEDs & buzzer |
| Sensor | 70 | Core 1 | MPU-6050 I2C & HC-SR04 GPIO acquisition; sends heartbeats |
| Navigation | 50 | Cores 2/3 | Proposes driving commands every 100 ms |
| Dashboard | 20 | Cores 2/3 | HDMI 1920x1080 UI + CLI logger via /dev/shmem/aegis_dash |

## 2. IPC & Isolation Mechanisms
- Core pinning via ThreadCtl(_NTO_TCTL_RUNMASK) keeps Supervisor on dedicated Core 0.
- Synchronous MsgSend / MsgReceive / MsgReply for command validation; non-blocking QNX pulses for faults and heartbeats.
- Separate address spaces ensure a crash in one process does not bring down the supervisor.

## 3. Four Physics & Safety Checks
1. Rollover check: lateral_g = (speed^2 * tan(steer)) / wheelbase; rejects if above 0.4 g.
2. Obstacle check: requires zero throttle if ultrasonic distance is under 30 cm.
3. Yaw mismatch check: compares IMU gyro Z-axis yaw rate against steering-predicted yaw rate.
4. Heartbeat check: flags dead sensor and forces stop if last pulse age exceeds 200 ms.

## 4. Fault Injection ("The Hack") & Lessons Learned
- Test: Navigation injects steer = 45 deg every 40 commands (limit: 30 deg).
- Result: Supervisor rejects with EACCES in under 1 ms, pulses Recovery to EMERGENCY_STOP, lights Red LED, increments FAULTS counter, and keeps fault-to-GPIO under 10 ms.
- Key debugging fix: Resolved an early 64-bit segfault caused by truncating a pointer inside a 32-bit QNX pulse.
- Scalability: Portable to NXP S32 or Renesas R-Car SoCs, with QNX High Availability Framework (HAM) and ISO 26262 ASIL-B alignment.
