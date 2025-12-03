/* bus.h - Low-level UART bus for ODrive (Zephyr) */

#ifndef ODRIVE_BUS_H
#define ODRIVE_BUS_H

#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

int odrv_bus_init(const struct device *uart_dev);
bool odrv_bus_is_ready(void);
int odrv_bus_send_bytes(const uint8_t *buf, size_t len);
int odrv_bus_send_string(const char *s);
int odrv_bus_get_char(uint8_t *ch);

#endif /* ODRIVE_BUS_H */
