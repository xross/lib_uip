cmake_minimum_required(VERSION 3.21)
include($ENV{XMOS_CMAKE_PATH}/xcommon.cmake)
project(default_test)

# lib_uip for an application which has no uip_conf.h

set(APP_HW_TARGET XK-EVK-XU316)
set(APP_DEPENDENT_MODULES "lib_uip")
set(APP_C_SRCS ../main.c ../glue.c)
set(APP_INCLUDES ..)
set(APP_COMPILER_FLAGS -Os -g -Wall)

set(XMOS_SANDBOX_DIR ${CMAKE_CURRENT_LIST_DIR}/../../..)

XMOS_REGISTER_APP()
