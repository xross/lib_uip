:orphan:

#########################
lib_uip: uIP TCP/IP stack
#########################

:vendor: xross
:version: 1.0.0
:scope: General use
:description: The uIP 1.0 TCP/IP stack as an XCommon CMake module
:category: General purpose
:keywords: Ethernet
:devices: xcore.ai, xcore-200

*******
Summary
*******

This library builds the uIP TCP/IP stack as a module for the `XCommon CMake` build system. uIP is a
very small TCP/IP stack by Adam Dunkels, for devices with little memory: it needs no operating
system and no dynamic memory, and works on one packet at a time in a single buffer.

`lib_xtcp <https://www.xmos.com/libraries/lib_xtcp>`_ is recommended for most production
environments. ``lib_uip`` is for an application which needs the smallest TCP/IP stack and can work
within the limits of uIP.

``lib_uip`` holds no network code of its own. uIP is a git submodule in ``third_party/uip``, of
`xmosforks/uip <https://github.com/xmosforks/uip>`_, a maintained fork of uIP 1.0 which fixes
faults in the handling of received packets, among them those of the AMNESIA:33 study. Its
``CHANGELOG.rst`` lists each change.

* Upstream: https://github.com/adamdunkels/uip
* Upstream version: ``uip-1-0`` (uIP 1.0)
* XMOS downstream revision: ``uip-1-0+xmos.1``

uIP keeps its own licence, which is in ``third_party/uip/LICENSE``. The files of this library are
under the XMOS Public Licence in ``LICENSE.rst``.

********
Features
********

* TCP, UDP and ICMP echo over IPv4, from uIP 1.0
* Configured by an optional ``uip_conf.h`` in the application
* Optional reception of UDP for an IPv4 multicast group, for example for mDNS
* Optional packet buffer supplied by the application

************
Known issues
************

* uIP sends one TCP segment and waits for its acknowledgement before it sends the next, which is
  slow to a host that delays its acknowledgements.
* The ARP, timer, protosocket, forwarding and packet splitting modules of uIP are not built.
* See the ``README`` of uIP in ``third_party/uip`` for the known issues of uIP itself.

****************
Development repo
****************

* `lib_uip <https://www.github.com/xross/lib_uip>`_

**************
Required tools
**************

* XMOS XTC Tools: 15.3.1

*********************************
Required libraries (dependencies)
*********************************

* None

*************************
Related application notes
*************************

* None

*******
Support
*******

Issues can be raised against the software at https://www.github.com/xross/lib_uip/issues
