/* odrive_app.c - High-level ODrive application layer */

#include "odrive_app.h"

#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <zephyr/kernel.h>

#include "odrive_commands.h"
#include "motor_profiles.h"

// Current axis
static int s_current_axis = 0;

int odrv_app_init(int default_axis)
{
    s_current_axis = default_axis;
    return 0;
}