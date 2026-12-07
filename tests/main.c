// Copyright 2026 XMOS LIMITED.
// This Software is subject to the terms of the XMOS Public Licence: Version 1.

/* The test of lib_uip on xcore. It prints what uIP was built with, which
 * shows whether the uip_conf.h of the application was used, and whether uIP
 * answers a request for a TCP connection. */

#include <string.h>
#include <print.h>
#include "uip.h"
#include "glue.h"

/* A TCP SYN from 10.0.0.2, port 50000, to port 80 of 10.0.0.1 */
static const unsigned char syn[] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x00, 0x45, 0x00, 0x00, 0x28, 0x00, 0x00, 0x00, 0x00, 0x40, 0x06,
    0x66, 0xce, 0x0a, 0x00, 0x00, 0x02, 0x0a, 0x00, 0x00, 0x01, 0xc3, 0x50,
    0x00, 0x50, 0x00, 0x00, 0x03, 0xe8, 0x00, 0x00, 0x00, 0x00, 0x50, 0x02,
    0x20, 0x00, 0xb4, 0x57, 0x00, 0x00
};

/* The flags of the TCP header of a frame, and those of a SYN-ACK */
#define TCP_FLAGS 47
#define SYN_ACK   0x12

int main(void)
{
    start();
    printstr("connections ");
    printuintln(connections);
    printstr("state_size ");
    printuintln(state_size);

    memcpy(uip_buf, syn, sizeof(syn));
    uip_len = sizeof(syn);
    input();
    printstr("syn_ack ");
    printuintln(uip_len > 0 && uip_buf[TCP_FLAGS] == SYN_ACK);
    return 0;
}
