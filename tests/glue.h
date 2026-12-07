// Copyright 2026 XMOS LIMITED.
// This Software is subject to the terms of the XMOS Public Licence: Version 1.

#ifndef GLUE_H_
#define GLUE_H_

/* The application of uIP for the tests, which counts the calls made to it. */

extern unsigned tcp_calls, udp_calls;
/* What uIP was built with: the size of the state of a connection, and the
 * number of connections */
extern const unsigned state_size;
extern const unsigned connections;

/* Starts uIP at 10.0.0.1, listening on TCP port 80 */
void start(void);
/* Gives uIP the frame which is in uip_buf */
void input(void);

#endif
