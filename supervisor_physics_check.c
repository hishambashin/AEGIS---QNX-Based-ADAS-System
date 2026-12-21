/*
 * Reference physics validation helper for AEGIS Safety Supervisor.
 * Units: speed_mps (m/s), steer_rad (rad), wheelbase_m (m), distance_cm (cm).
 */

#include <math.h>
#include <stdbool.h>
#include <stdint.h>

#define MAX_STEER_RAD      (30.0 * M_PI / 180.0)
#define MAX_LATERAL_G      0.40
#define GRAVITY_MPS2       9.80665
#define MIN_CLEARANCE_CM   30.0
#define HEARTBEAT_MAX_MS   200U

typedef struct {
    double speed_mps;
    double steer_rad;
    double wheelbase_m;
    double measured_yaw_rate_rps;
    double distance_cm;
    uint32_t heartbeat_age_ms;
} safety_input_t;

bool validate_command(const safety_input_t *in, double *max_allowed_speed_mps) {
    if (!in || !max_allowed_speed_mps || in->wheelbase_m <= 0.0) {
        return false;
    }

    if (in->heartbeat_age_ms > HEARTBEAT_MAX_MS) {
        *max_allowed_speed_mps = 0.0;
        return false;
    }

    if (fabs(in->steer_rad) > MAX_STEER_RAD) {
        *max_allowed_speed_mps = 0.0;
        return false;
    }

    double lateral_accel = (in->speed_mps * in->speed_mps * tan(in->steer_rad)) / in->wheelbase_m;
    double lateral_g = fabs(lateral_accel) / GRAVITY_MPS2;
    if (lateral_g > MAX_LATERAL_G) {
        *max_allowed_speed_mps = 0.0;
        return false;
    }

    double predicted_yaw_rate = (in->speed_mps * tan(in->steer_rad)) / in->wheelbase_m;
    if (fabs(predicted_yaw_rate - in->measured_yaw_rate_rps) > 0.5) {
        *max_allowed_speed_mps = 0.0;
        return false;
    }

    if (in->distance_cm < MIN_CLEARANCE_CM) {
        *max_allowed_speed_mps = 0.0;
        return false;
    }

    /* Cap ADAS envelope at 80 km/h (~22.22 m/s) */
    *max_allowed_speed_mps = 22.22;
    return true;
}
