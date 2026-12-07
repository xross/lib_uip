cmake_minimum_required(VERSION 3.21)
include($ENV{XMOS_CMAKE_PATH}/xcommon.cmake)
project(lib_uip_tests)

add_subdirectory(default_test)
add_subdirectory(configured_test)
