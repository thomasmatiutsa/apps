#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/sys/printk.h>

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "bus.h"
#include "odrive_commands.h"
#include "odrive_app.h"
#include "motor_profiles.h"

#define ODRV_TIMEOUT_MS   500U

// UART device bindings
static const struct device *uart_dbg;   // USART2: PC UART
static const struct device *uart_odrv;  // USART1: ODrive UART

// Function Prototypes
static inline void uart_puts(const struct device *uart, const char *s);
static void odrv_send(const char *cmd);
static int odrv_readline(char *out, size_t maxlen, uint32_t overall_timeout_ms);
static void odrv_set_velocity(int motor, float vel);
static void odrv_stop(int motor);

void main(void)
{
    int rc;

    uart_dbg  = DEVICE_DT_GET(DT_NODELABEL(usart2));
    uart_odrv = DEVICE_DT_GET(DT_NODELABEL(usart1));

    if (!device_is_ready(uart_odrv)) {
        printk("UART device(s) not ready!\n");
        while (1) {
            k_msleep(1000);
        }
    }

    // Initialize bus and app
    rc = odrv_bus_init(uart_odrv);
    if (rc != 0) {
        printk("Failed to init ODrive bus (rc=%d)\n", rc);
        while (1) {
            k_msleep(1000);
        }
    }

    odrv_app_init(0); // Use axis0
    k_msleep(100);

    // Clear errors
    odrv_cmd_clear_errors();
    k_msleep(200);

    // Enable Closed Loop Control
    odrv_send("w axis0.controller.config.input_mode 1");
    odrv_send("w axis0.controller.config.control_mode 2");
    odrv_send("w axis0.requested_state 8");
    k_msleep(50);

    // Test motion sequence
    odrv_set_velocity(0, 2.0f);
    uart_puts(uart_dbg, "Spinning 2.0\r\n");
    k_msleep(5000);

    odrv_set_velocity(0, 5.0f);
    uart_puts(uart_dbg, "Spinning 5.0\r\n");
    k_msleep(5000);

    odrv_set_velocity(0, -2.0f);
    uart_puts(uart_dbg, "Spinning -2.0\r\n");
    k_msleep(5000);

    odrv_set_velocity(0, -5.0f);
    uart_puts(uart_dbg, "Spinning -5.0\r\n");
    k_msleep(5000);

    odrv_stop(0);
    odrv_send("sr");
    uart_puts(uart_dbg, "Stopped\r\n");

    for (;;) {
        k_msleep(1000);
    }
}

// Debug UART
static inline void uart_puts(const struct device *uart, const char *s)
{
    while (*s) {
        uart_poll_out(uart, (unsigned char)(*s++));
    }
}

// ODrive Transmit
static void odrv_send(const char *cmd)
{
    uart_puts(uart_odrv, cmd);
    uart_poll_out(uart_odrv, '\r');
    uart_poll_out(uart_odrv, '\n');
}

// ODrive Read (Not currently working)
static int odrv_readline(char *out, size_t maxlen, uint32_t overall_timeout_ms)
{
    size_t i = 0;
    unsigned char ch;
    int rc;
    int64_t start = k_uptime_get();

    while ((k_uptime_get() - start) < overall_timeout_ms) {
        rc = uart_poll_in(uart_odrv, &ch);
        if (rc == 0) {
            if (ch == '\r') {
                continue;
            }
            if (i < maxlen - 1) {
                out[i++] = (char)ch;
            }
            if (ch == '\n') {
                break;
            }
        } else {
            k_msleep(1);
        }
    }
    out[i] = '\0';
    return (int)i;
}

static void odrv_set_velocity(int motor, float vel)
{
    char cmd[48];
    snprintf(cmd, sizeof(cmd), "v %d %.3f 0", motor, vel);
    odrv_send(cmd);
}

static void odrv_stop(int motor)
{
    char cmd[24];
    snprintf(cmd, sizeof(cmd), "v %d 0 0", motor);
    odrv_send(cmd);
}