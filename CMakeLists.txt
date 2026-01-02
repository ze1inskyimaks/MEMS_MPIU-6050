# The following five lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.22)
set(ESP_IDF_LIB "D:/Embedded")

set(EXTRA_COMPONENT_DIRS
        ${ESP_IDF_LIB}/esp/esp-idf-lib/components/esp_idf_lib_helpers
        ${ESP_IDF_LIB}/esp/esp-idf-lib/components/i2cdev
        ${ESP_IDF_LIB}/esp/esp-idf-lib/components/mpu6050
)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(MEMS_MPU-6050_esp-c3)
