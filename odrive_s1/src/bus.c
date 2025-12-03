/* bus.c - Low-level UART bus for ODrive (Zephyr) */

#include "bus.h"

#include <errno.h>

static const struct device *s_odrv_uart = NULL;

int odrv_bus_init(const struct device *uart_dev)
{
    if (uart_dev == NULL) {
        return -EINVAL;
    }

    if (!device_is_ready(uart_dev)) {
        return -ENODEV;
    }

    s_odrv_uart = uart_dev;
    return 0;
}

bool odrv_bus_is_ready(void)
{
    return (s_odrv_uart != NULL);
}

int odrv_bus_send_bytes(const uint8_t *buf, size_t len)
{
    if (!odrv_bus_is_ready()) {
        return -ENODEV;
    }

    if ((buf == NULL) && (len > 0)) {
        return -EINVAL;
    }

    for (size_t i = 0; i < len; ++i) {
        uart_poll_out(s_odrv_uart, buf[i]);
    }

    return 0;
}

int odrv_bus_send_string(const char *s)
{
    if (!odrv_bus_is_ready()) {
        return -ENODEV;
    }

    if (s == NULL) {
        return -EINVAL;
    }

    while (*s) {
        uart_poll_out(s_odrv_uart, (uint8_t)(*s));
        ++s;
    }

    return 0;
}

int odrv_bus_get_char(uint8_t *ch)
{
    if (!odrv_bus_is_ready()) {
        return -ENODEV;
    }

    if (ch == NULL) {
        return -EINVAL;
    }

    int rc = uart_poll_in(s_odrv_uart, ch);
    if (rc == 0) {
        return 0;
    }

    return -EAGAIN;
}
