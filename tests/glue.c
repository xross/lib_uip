// Copyright 2026 XMOS LIMITED.
// This Software is subject to the terms of the XMOS Public Licence: Version 1.

/* The application of uIP for the tests, which counts the calls made to it. */

#include "uip.h"
#include "glue.h"

unsigned tcp_calls, udp_calls;
const unsigned state_size = sizeof(uip_tcp_appstate_t);
const unsigned connections = UIP_CONNS;

#ifdef __uip_conf_h_exists__
void test_appcall(void)
{
    ++tcp_calls;
}

void test_udp_appcall(void)
{
    ++udp_calls;
}
#else
void uip_appcall(void)
{
    ++tcp_calls;
}
#endif

void start(void)
{
    uip_ipaddr_t address;

    uip_init();
    uip_ipaddr(address, 10, 0, 0, 1);
    uip_sethostaddr(address);
    uip_listen(HTONS(80));
#if UIP_UDP
    uip_ipaddr(address, 224, 0, 0, 251);
    uip_udp_bind(uip_udp_new(&address, HTONS(5353)), HTONS(5353));
#endif
}

void input(void)
{
    uip_input();
}
