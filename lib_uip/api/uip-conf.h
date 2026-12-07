// Copyright 2026 XMOS LIMITED.
// This Software is subject to the terms of the XMOS Public Licence: Version 1.

/* The configuration file which uIP includes. It gives uIP the types it needs
 * and includes the application's uip_conf.h, if it has one, for the settings
 * of uIP: the UIP_CONF_ definitions described in uipopt.h and in the change
 * log of uIP. Settings which uip_conf.h does not make take the defaults of
 * uIP, and those below. */

#ifndef LIB_UIP_UIP_CONF_H_
#define LIB_UIP_UIP_CONF_H_

#include <stdint.h>

typedef uint8_t u8_t;
typedef uint16_t u16_t;
typedef uint16_t uip_stats_t;

#ifdef __uip_conf_h_exists__
#include "uip_conf.h"
#endif

/* The state which the application keeps with each connection is of the type
 * named by UIP_CONF_TCP_APPSTATE, and UIP_CONF_UDP_APPSTATE for UDP. */
#ifdef UIP_CONF_TCP_APPSTATE
typedef UIP_CONF_TCP_APPSTATE uip_tcp_appstate_t;
#else
typedef void *uip_tcp_appstate_t;
#endif

#ifdef UIP_CONF_UDP_APPSTATE
typedef UIP_CONF_UDP_APPSTATE uip_udp_appstate_t;
#else
typedef void *uip_udp_appstate_t;
#endif

/* The functions which uIP calls for an event on a connection. The
 * application defines uip_appcall(), and uip_udp_appcall() if it uses UDP,
 * unless uip_conf.h names other functions. */
#ifndef UIP_APPCALL
void uip_appcall(void);
#define UIP_APPCALL uip_appcall
#endif

#ifndef UIP_UDP_APPCALL
void uip_udp_appcall(void);
#define UIP_UDP_APPCALL uip_udp_appcall
#endif

#endif
