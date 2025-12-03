/* odrive_app.h - High-level ODrive application layer */

#ifndef ODRIVE_APP_H
#define ODRIVE_APP_H

#include <stdint.h>
#include <stdbool.h>
#include "motor_profiles.h"

// Initialize the ODrive app layer.
int odrv_app_init(int default_axis);

// Select and apply a motor profile by its short code.
int set_odrv(const char *code);

// Get the currently selected motor profile
const odrv_motor_profile_t *odrv_app_get_current_profile(void);

// Run a full calibrartion for selected motor profile
int odrv_app_calibrate_current(uint32_t calib_timeout_ms);

// Configure controller for velocity control and enter CLOSED_LOOP_CONTROL.
int odrv_app_enable_closed_loop(void);

// Set velocity on the currently selected axis
int odrv_app_set_velocity(float vel);
int odrv_app_stop(void);

#endif /* ODRIVE_APP_H */
