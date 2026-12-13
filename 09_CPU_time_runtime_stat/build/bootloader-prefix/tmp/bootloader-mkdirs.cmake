# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "/home/robinhood/.espressif/v6.0.1/esp-idf/components/bootloader/subproject")
  file(MAKE_DIRECTORY "/home/robinhood/.espressif/v6.0.1/esp-idf/components/bootloader/subproject")
endif()
file(MAKE_DIRECTORY
  "/home/robinhood/11_ESP32_Learning/00_Learning/09_CPU_time_runtime_stat/build/bootloader"
  "/home/robinhood/11_ESP32_Learning/00_Learning/09_CPU_time_runtime_stat/build/bootloader-prefix"
  "/home/robinhood/11_ESP32_Learning/00_Learning/09_CPU_time_runtime_stat/build/bootloader-prefix/tmp"
  "/home/robinhood/11_ESP32_Learning/00_Learning/09_CPU_time_runtime_stat/build/bootloader-prefix/src/bootloader-stamp"
  "/home/robinhood/11_ESP32_Learning/00_Learning/09_CPU_time_runtime_stat/build/bootloader-prefix/src"
  "/home/robinhood/11_ESP32_Learning/00_Learning/09_CPU_time_runtime_stat/build/bootloader-prefix/src/bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/robinhood/11_ESP32_Learning/00_Learning/09_CPU_time_runtime_stat/build/bootloader-prefix/src/bootloader-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/robinhood/11_ESP32_Learning/00_Learning/09_CPU_time_runtime_stat/build/bootloader-prefix/src/bootloader-stamp${cfgdir}") # cfgdir has leading slash
endif()
