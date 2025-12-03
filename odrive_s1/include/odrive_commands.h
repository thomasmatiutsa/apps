/* odrive_commands.h - High-level ASCII command helpers for ODrive */

#ifndef ODRIVE_COMMANDS_H
#define ODRIVE_COMMANDS_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

// Send a single ASCII command line to ODrive, appending CRLF
int odrv_cmd_send_line(const char *line);

// Read one line of ASCII text from ODrive, terminated by '\n',
int odrv_cmd_readline(char *out, size_t maxlen, uint32_t timeout_ms);


/* Generid read/write helpers */

// Write an integer property using the ASCII protocol:
// w [property] [value]
int odrv_cmd_write_int(const char *property, int value);

//  Write a float property using the ASCII protocol.
// Example: odrv_cmd_write_float("axis0.controller.config.vel_limit", 10.0f);
int odrv_cmd_write_float(const char *property, float value);

// Write a boolean property using the ASCII protocol (0 or 1).
// Example: odrv_cmd_write_bool("hall_encoder0.config.enabled", true);
int odrv_cmd_write_bool(const char *property, bool value);

// Read a property using the ASCII protocol:
// r [property]
int odrv_cmd_read(const char *property, char *out, size_t maxlen, uint32_t timeout_ms);


/* Common ODrive system commands */

// sc - Clear errors
int odrv_cmd_clear_errors(void);

// ss - Save config
int odrv_cmd_save_config(void);

// se - Erase config
int odrv_cmd_erase_config(void);

// sr - Reboot
int odrv_cmd_reboot(void);


/* Motion helpers */

// Set velocity using the ASCII 'v' command:
// v [axis] [vel] [torque_ff]
int odrv_cmd_set_velocity(int axis, float vel, float torque_ff);

// Stop given axis
int odrv_cmd_stop(int axis);

// Write requested_state for an axis:
// w axisX.requested_state [state]

int odrv_cmd_request_state(int axis, int state);

#endif /* ODRIVE_COMMANDS_H */
