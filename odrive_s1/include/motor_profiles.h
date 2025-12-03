/* motor_profiles.h - Motor configuration profiles for ODrive */

#ifndef MOTOR_PROFILES_H
#define MOTOR_PROFILES_H

#include <stdbool.h>

// Generic motor profile description
typedef struct {
    const char *code;
    const char *name;

    // Motor parameters
    int   pole_pairs;
    float torque_constant;
    float current_soft_max;
    float current_hard_max;
    float calibration_current;
    float resistance_calib_max_voltage;
    float calibration_lockin_current;

    // Controller / trajectory params
    float vel_limit;
    float vel_limit_tolerance;
    float accel_limit;
    float vel_ramp_rate;

    // Encoder / hall
    float encoder_bandwidth;
    bool  hall_enabled;

    // Misc
    bool  watchdog_enabled;

    // DC bus / brake resistor / UART (board-level but tied to this setup)
    float dc_bus_overvoltage_trip_level;
    float dc_bus_undervoltage_trip_level;
    float dc_max_positive_current;
    bool  brake_resistor_enable;
    float brake_resistor_resistance;
    bool  uart_a_enable;
} odrv_motor_profile_t;

//Get the built-in EC90 profile.
const odrv_motor_profile_t *odrv_get_profile_ec90(void);

// Lookup a profile by its short string code (e.g. "90")
const odrv_motor_profile_t *odrv_find_profile_by_code(const char *code);

// Apply the given motor profile to axis0 on the currently selected ODrive
int odrv_apply_profile_axis0(const odrv_motor_profile_t *profile);

#endif /* MOTOR_PROFILES_H */
