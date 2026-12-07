set(LIB_NAME lib_uip)
set(LIB_VERSION 1.0.0)

# uIP is a git submodule of this repository. Paths are relative to this
# directory.
set(LIB_UIP_CORE ../third_party/uip/uip)
if(NOT EXISTS ${CMAKE_CURRENT_LIST_DIR}/${LIB_UIP_CORE}/uip.c)
    message(FATAL_ERROR "lib_uip: uIP is missing from third_party/uip. Run "
                        "\"git submodule update --init\" in the lib_uip repository.")
endif()

# The application includes the headers of uIP through those in api. The
# directory of uIP is not an include directory: it has a timer.h, which an
# application must not find in place of the XMOS one.
set(LIB_INCLUDES api)
set(LIB_C_SRCS ${LIB_UIP_CORE}/uip.c
               ${LIB_UIP_CORE}/uiplib.c)
set(LIB_COMPILER_FLAGS -Os -g)
set(LIB_DEPENDENT_MODULES "")
# The application's uip_conf.h is an optional header by the name of the
# library: XCommon CMake defines __uip_conf_h_exists__ where it is present.

XMOS_REGISTER_MODULE()
