/* motor_profiles.c - Motor configuration profiles for ODrive */

#include "motor_profiles.h"
#include "odrive_commands.h"

#include <string.h>
#include <errno.h>

// EC90 Profile from ODrive GUI
static const odrv_motor_profile_t s_profile_ec90 = {
    .code                        = "90",
    .name                        = "EC90",

    .pole_pairs                  = 11,
    .torque_constant             = 0.0603649635f,
    .current_soft_max            = 12.0f,
    .current_hard_max            = 25.6f,
    .calibration_current         = 5.0f,
    .resistance_calib_max_voltage= 2.0f,
    .calibration_lockin_current  = 5.0f,

    .vel_limit                   = 10.0f,
    .vel_limit_tolerance         = 1.2f,
    .accel_limit                 = 10.0f,
    .vel_ramp_rate               = 10.0f,

    .encoder_bandwidth           = 100.0f,
    .hall_enabled                = true,

    .watchdog_enabled            = false,

    .dc_bus_overvoltage_trip_level   = 37.0f,
    .dc_bus_undervoltage_trip_level  = 20.0f,
    .dc_max_positive_current         = 12.0f,
    .brake_resistor_enable           = true,
    .brake_resistor_resistance       = 2.0f,
    .uart_a_enable                   = true,
};

// EC60 Profile from ODrive GUI
static const odrv_motor_profile_t s_profile_ec60 = {
    .code                        = "60",
    .name                        = "EC60",

    .pole_pairs                  = 7,
    .torque_constant             = 0.103375f,
    .current_soft_max            = 9.00f,
    .current_hard_max            = 11.768f,
    .calibration_current         = 5.0f,
    .resistance_calib_max_voltage= 2.0f,
    .calibration_lockin_current  = 5.0f,

    .vel_limit                   = 20.0f,
    .vel_limit_tolerance         = 1.5f,
    .accel_limit                 = 10.0f,
    .vel_ramp_rate               = 10.0f,

    .encoder_bandwidth           = 0.0f,
    .hall_enabled                = false,

    .watchdog_enabled            = false,

    .dc_bus_overvoltage_trip_level   = 26.0f,
    .dc_bus_undervoltage_trip_level  = 12.0f,
    .dc_max_positive_current         = 11.0f,
    .brake_resistor_enable           = true,
    .brake_resistor_resistance       = 2.0f,
    .uart_a_enable                   = true,

    //.vel_gain = 0.05f,
};

const odrv_motor_profile_t *odrv_find_profile_by_code(const char *code)
{
    if (code == NULL) {
        return NULL;
    }

    if (strcmp(code, s_profile_ec90.code) == 0) {
        return &s_profile_ec90;
    }

    if (strcmp(code, s_profile_ec60.code) == 0) {
        return &s_profile_ec60;
    }

    return NULL;
}

static inline int bool_to_int(bool b)
{
    return b ? 1 : 0;
}

int odrv_apply_profile_axis0(const odrv_motor_profile_t *profile)
{
    if (profile == NULL) {
        return -EINVAL;
    }

    int rc = 0;

    // DC bus / brake resistor / UART
    rc |= odrv_cmd_write_float("config.dc_bus_overvoltage_trip_level",
                               profile->dc_bus_overvoltage_trip_level);
    rc |= odrv_cmd_write_float("config.dc_bus_undervoltage_trip_level",
                               profile->dc_bus_undervoltage_trip_level);
    rc |= odrv_cmd_write_float("config.dc_max_positive_current",
                               profile->dc_max_positive_current);

    rc |= odrv_cmd_write_bool("brake_resistor0.enable",
                              profile->brake_resistor_enable);
    rc |= odrv_cmd_write_float("brake_resistor0.resistance",
                               profile->brake_resistor_resistance);

    rc |= odrv_cmd_write_bool("config.enable_uart_a",
                              profile->uart_a_enable);

    // Motor-specific axis0 configuration
    rc |= odrv_cmd_write_int("axis0.config.motor.pole_pairs",
                             profile->pole_pairs);
    rc |= odrv_cmd_write_float("axis0.config.motor.torque_constant",
                               profile->torque_constant);
    rc |= odrv_cmd_write_float("axis0.config.motor.current_soft_max",
                               profile->current_soft_max);
    rc |= odrv_cmd_write_float("axis0.config.motor.current_hard_max",
                               profile->current_hard_max);
    rc |= odrv_cmd_write_float("axis0.config.motor.calibration_current",
                               profile->calibration_current);
    rc |= odrv_cmd_write_float("axis0.config.motor.resistance_calib_max_voltage",
                               profile->resistance_calib_max_voltage);

    rc |= odrv_cmd_write_float("axis0.config.calibration_lockin.current",
                               profile->calibration_lockin_current);

    // Controller / trajectory
    rc |= odrv_cmd_write_float("axis0.controller.config.vel_limit",
                               profile->vel_limit);
    rc |= odrv_cmd_write_float("axis0.controller.config.vel_limit_tolerance",
                               profile->vel_limit_tolerance);
    rc |= odrv_cmd_write_float("axis0.trap_traj.config.accel_limit",
                               profile->accel_limit);
    rc |= odrv_cmd_write_float("axis0.controller.config.vel_ramp_rate",
                               profile->vel_ramp_rate);

    // Encoder / hall / watchdog
    rc |= odrv_cmd_write_float("axis0.config.encoder_bandwidth",
                               profile->encoder_bandwidth);
    rc |= odrv_cmd_write_bool("hall_encoder0.config.enabled",
                              profile->hall_enabled);
    rc |= odrv_cmd_write_bool("axis0.config.enable_watchdog",
                              profile->watchdog_enabled);

    // If any write failed, rc will be non-zero
    return rc ? -EIO : 0;
}
