cmake_minimum_required(VERSION 3.20.0)
set(DTC_OVERLAY_FILE "boards/nucleo_f446re.overlay")
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(odrive)

target_include_directories(app PRIVATE include)
target_sources(app PRIVATE
    src/main.c
    src/bus.c
    src/odrive_commands.c
    src/odrive_app.c
    src/motor_profiles.c
)
