
#########################
lib_uip: uIP TCP/IP stack
#########################

************
Introduction
************

This library builds the uIP TCP/IP stack for an application. uIP is a very small TCP/IP stack by
Adam Dunkels, for devices with little memory. It needs no operating system and no dynamic memory,
and works on one packet at a time in a single buffer.

`lib_xtcp <https://www.xmos.com/libraries/lib_xtcp>`_ is recommended for most production
environments. ``lib_uip`` is for an application which needs the smallest TCP/IP stack and can work
within the limits of uIP.

uIP is a git submodule of the library's repository, in ``third_party/uip``. It is a maintained fork
of uIP 1.0 which fixes faults in the handling of received packets and adds a small number of
options, which are off by default. The ``CHANGELOG.rst`` of uIP lists each of them.

* Upstream: https://github.com/adamdunkels/uip
* Upstream version: ``uip-1-0`` (uIP 1.0)
* XMOS downstream revision: ``uip-1-0+xmos.1``

``lib_uip`` is intended to be used with `XCommon CMake <https://www.xmos.com/file/xcommon-cmake-documentation/?version=latest>`_,
the `XMOS` application build and dependency management system.

*****
Usage
*****

To use this module, include ``lib_uip`` in the application's ``APP_DEPENDENT_MODULES`` list. Until
the library has a release under the `xmos` organisation, give the organisation it is in::

    set(APP_DEPENDENT_MODULES "xross/lib_uip(1.0.0)")

`XCommon CMake` fetches uIP along with the library. In a copy of the repository made by hand, run
``git submodule update --init``: the build stops with a message if uIP is missing.

The library builds ``uip.c`` and ``uiplib.c`` of uIP: TCP, UDP and ICMP echo over IPv4. It does not
build the ARP, timer or protosocket modules. An application includes the header files of uIP by
their own names: ``uip.h``, ``uip_arch.h`` and ``uiplib.h``. They are in the library's ``api``
directory, from where they include those of uIP. The
directory of uIP itself is not on the include path of the application, since it has a ``timer.h``,
a name which the XMOS tools also use.

uIP is written in C and its header files cannot be included in XC. Call uIP from C, and call that
code from XC.

The documentation of uIP is in ``third_party/uip/doc``. An application passes each received packet
to uIP, calls uIP periodically for its timers, and sends what uIP leaves in its buffer. uIP calls
the application for each event on a connection.

*************
Configuration
*************

uIP is configured at compile time. An application which needs other than its defaults has a file
named ``uip_conf.h`` in one of its include directories, which `XCommon CMake` detects. In it are
the ``UIP_CONF_`` definitions which are described in ``uipopt.h`` of uIP, for example:

.. code-block:: c

    #define UIP_CONF_MAX_CONNECTIONS 4
    #define UIP_CONF_BUFFER_SIZE     1514
    #define UIP_CONF_UDP             1

Without a ``uip_conf.h`` uIP has its defaults: TCP without UDP, ten connections and a packet buffer
of 400 bytes. The following are particular to this library.

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Definition
     - Purpose
   * - ``UIP_APPCALL``
     - The function which uIP calls for an event on a TCP connection. The default is
       ``uip_appcall()``, which the application defines.
   * - ``UIP_UDP_APPCALL``
     - The function which uIP calls for an event on a UDP connection, where UDP is on. The default
       is ``uip_udp_appcall()``.
   * - ``UIP_CONF_TCP_APPSTATE``
     - The type of the state which the application keeps with each TCP connection, in the
       ``appstate`` member of ``struct uip_conn``. The default is ``void *``.
   * - ``UIP_CONF_UDP_APPSTATE``
     - As ``UIP_CONF_TCP_APPSTATE``, for a UDP connection.

The fork adds these options, among others:

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Definition
     - Purpose
   * - ``UIP_CONF_EXTERNAL_BUFFER``
     - An expression for the packet buffer, which the application supplies in place of ``uip_buf``.
       uIP can then work in place on a frame which the application holds.
   * - ``UIP_CONF_ACTIVE_OPEN``
     - Define as 0 to leave out ``uip_connect()``, where the application only accepts connections.
   * - ``UIP_CONF_IPV4_MULTICAST``
     - Define as 1 for a UDP connection to an IPv4 multicast group to receive what is sent to that
       group. There is no IGMP.

*****
Tests
*****

The ``tests`` directory builds the library for two applications, one with a ``uip_conf.h`` and one
without. ``tests/test_lib_uip.py`` runs each in the simulator, with ``Pyxsim`` of
`test_support <https://www.github.com/xmos/test_support>`_, and compares what it prints with a file
in ``tests/expected``: the settings uIP was built with, and whether it answers a request for a TCP
connection.

.. code-block:: console

    cd tests
    pip install -r requirements.txt
    cmake -G "Unix Makefiles" -B build
    xmake -C build
    pytest

The tests of uIP itself are in its own repository, and run on a host: see ``third_party/uip/tests``.
