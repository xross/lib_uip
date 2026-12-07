# Copyright 2026 XMOS LIMITED.
# This Software is subject to the terms of the XMOS Public Licence: Version 1.

"""Runs lib_uip as it is built for xcore, with and without a uip_conf.h, in
the simulator. Build the applications first, in this directory:

    cmake -G "Unix Makefiles" -B build
    xmake -C build
"""

from pathlib import Path

import Pyxsim
import pytest


@pytest.mark.parametrize("test_name", [
    "default_test",         # The defaults of uIP
    "configured_test",      # The settings of config/uip_conf.h
])
def test_lib_uip(capfd, request, test_name):
    cwd = Path(request.fspath).parent
    binary = cwd / test_name / "bin" / f"{test_name}.xe"

    assert binary.exists(), f"Cannot find {binary}"

    tester = Pyxsim.testers.AssertiveComparisonTester(
        f"{cwd}/expected/{test_name}.expect",
        regexp=False,
        ordered=True,
    )

    Pyxsim.run_on_simulator_(
        str(binary),
        tester=tester,
        do_xe_prebuild=False,
        simthreads=[],
        capfd=capfd,
    )
