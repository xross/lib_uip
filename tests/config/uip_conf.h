// Copyright 2026 XMOS LIMITED.
// This Software is subject to the terms of the XMOS Public Licence: Version 1.

/* An application's settings for uIP, for the tests. */

#ifndef UIP_CONF_H_
#define UIP_CONF_H_

#define UIP_CONF_MAX_CONNECTIONS 2
/* UDP for a device which only accepts TCP connections */
#define UIP_CONF_ACTIVE_OPEN 0
#define UIP_CONF_UDP 1
#define UIP_CONF_UDP_CONNS 1
#define UIP_CONF_IPV4_MULTICAST 1

typedef struct {
    char bytes[24];
} test_state_t;
#define UIP_CONF_TCP_APPSTATE test_state_t

void test_appcall(void);
#define UIP_APPCALL test_appcall
void test_udp_appcall(void);
#define UIP_UDP_APPCALL test_udp_appcall

#endif
