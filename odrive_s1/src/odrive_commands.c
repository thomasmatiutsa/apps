/* odrive_commands.c - High-level ASCII command helpers for ODrive */

#include "odrive_commands.h"
#include "bus.h"

#include <zephyr/kernel.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

int odrv_cmd_send_line(const char *line)
{
    if (line == NULL) {
        return -EINVAL;
    }

    if (!odrv_bus_is_ready()) {
        return -ENODEV;
    }

    // Send the line, then CRLF
    int rc = odrv_bus_send_string(line);
    if (rc != 0) {
        return rc;
    }

    // CRLF
    static const uint8_t crlf[2] = { '\r', '\n' };
    rc = odrv_bus_send_bytes(crlf, sizeof(crlf));
    return rc;
}

int odrv_cmd_readline(char *out, size_t maxlen, uint32_t timeout_ms)
{
    if (out == NULL || maxlen == 0) {
        return -EINVAL;
    }

    if (!odrv_bus_is_ready()) {
        return -ENODEV;
    }

    size_t i = 0;
    uint8_t ch;
    int rc;
    int64_t start = k_uptime_get();

    while ((uint32_t)(k_uptime_get() - start) < timeout_ms) {
        rc = odrv_bus_get_char(&ch);
        if (rc == 0) {
            if (ch == '\r') {
                continue;
            }

            if (i < maxlen - 1) {
                out[i++] = (char)ch;
            }

            if (ch == '\n') { // End of lien
                break;
            }
        } else if (rc == -EAGAIN) { // No data yet
            k_msleep(1);
        } else { // Some other error
            out[0] = '\0';
            return rc;
        }
    }

    if (i == 0) { // No data recieved
        out[0] = '\0';
        return -ETIMEDOUT;
    }

    out[i] = '\0';
    return (int)i;
}

/* Generic read/write helpers */

int odrv_cmd_write_int(const char *property, int value)
{
    if (property == NULL) {
        return -EINVAL;
    }

    char cmd[96];
    int n = snprintf(cmd, sizeof(cmd), "w %s %d", property, value);
    if (n < 0 || (size_t)n >= sizeof(cmd)) {
        return -EINVAL;
    }

    return odrv_cmd_send_line(cmd);
}

int odrv_cmd_write_float(const char *property, float value)
{
    if (property == NULL) {
        return -EINVAL;
    }

    char cmd[96];
    int n = snprintf(cmd, sizeof(cmd), "w %s %.6f", property, (double)value);
    if (n < 0 || (size_t)n >= sizeof(cmd)) {
        return -EINVAL;
    }

    return odrv_cmd_send_line(cmd);
}

int odrv_cmd_write_bool(const char *property, bool value)
{
    return odrv_cmd_write_int(property, value ? 1 : 0);
}

int odrv_cmd_read(const char *property, char *out, size_t maxlen, uint32_t timeout_ms)
{
    if (property == NULL || out == NULL || maxlen == 0) {
        return -EINVAL;
    }

    char cmd[96];
    int n = snprintf(cmd, sizeof(cmd), "r %s", property);
    if (n < 0 || (size_t)n >= sizeof(cmd)) {
        return -EINVAL;
    }

    int rc = odrv_cmd_send_line(cmd);
    if (rc != 0) {
        return rc;
    }

    rc = odrv_cmd_readline(out, maxlen, timeout_ms);
    if (rc < 0) {
        return rc;
    }

    return 0;
}

/* Common ODrive system commands */

int odrv_cmd_clear_errors(void)
{
    return odrv_cmd_send_line("sc");
}

int odrv_cmd_save_config(void)
{
    return odrv_cmd_send_line("ss");
}

int odrv_cmd_erase_config(void)
{
    return odrv_cmd_send_line("se");
}

int odrv_cmd_reboot(void)
{
    return odrv_cmd_send_line("sr");
}

/* Motion helpers */

int odrv_cmd_set_velocity(int axis, float vel, float torque_ff)
{
    char cmd[96];
    int n = snprintf(cmd, sizeof(cmd),
                     "v %d %.6f %.6f",
                     axis,
                     (double)vel,
                     (double)torque_ff);
    if (n < 0 || (size_t)n >= sizeof(cmd)) {
        return -EINVAL;
    }

    return odrv_cmd_send_line(cmd);
}

int odrv_cmd_stop(int axis)
{
    return odrv_cmd_set_velocity(axis, 0.0f, 0.0f);
}

int odrv_cmd_request_state(int axis, int state)
{
    char property[64];
    int n = snprintf(property, sizeof(property),
                     "axis%d.requested_state", axis);
    if (n < 0 || (size_t)n >= sizeof(property)) {
        return -EINVAL;
    }

    return odrv_cmd_write_int(property, state);
}
