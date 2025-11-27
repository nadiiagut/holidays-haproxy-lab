"""Tests for the genhaproxyconfig.pl lab script.

These tests are intentionally much smaller than the original
CDS genhaproxyconfs.pl suite but follow a similar idea:
- generate haproxy.cfg
- simulate different environments using helpers (C fakelibs)
- verify both happy-path and error scenarios.
"""

from pathlib import Path

import pytest


@pytest.mark.prio1
def test_happy_path_creates_config_and_binds(run_script, tmp_path):
    """Script should generate haproxy.cfg and exit with 0 when bind succeeds."""

    result = run_script(
        extra_env={
            "HAPROXY_BASE_DIR": str(tmp_path / "haproxy_lab"),
            "HAPROXY_BIND_ADDR": "127.0.0.1",
            "HAPROXY_BIND_PORT": "8080",
            # fake_sockets default: if fake_bind_code is unset -> call real bind
        }
    )

    assert (
        result.returncode == 0
    ), f"Expected exit code 0, got {result.returncode}, stderr: {result.stderr}"

    cfg_file = tmp_path / "haproxy_lab" / "etc" / "haproxy" / "haproxy.cfg"
    assert cfg_file.exists(), "haproxy.cfg was not created"

    content = cfg_file.read_text()
    assert "frontend http-in" in content
    assert "backend servers" in content
    assert "bind 127.0.0.1:8080" in content


@pytest.mark.prio1
def test_bind_failure_uses_fake_sockets(run_script, tmp_path):
    """When fake_sockets forces bind() to fail, script should exit non-zero."""

    # Force bind() to fail via fake_sockets.c environment variables.
    # The exact semantics come from fake_sockets.c; here we assume
    # that setting fake_bind_code to -1 simulates an error.
    result = run_script(
        extra_env={
            "HAPROXY_BASE_DIR": str(tmp_path / "haproxy_lab"),
            "HAPROXY_BIND_ADDR": "127.0.0.1",
            "HAPROXY_BIND_PORT": "8081",
            "fake_bind_code": "-1",
            "fake_bind_errno": "98",  # EADDRINUSE on many systems
        }
    )

    assert result.returncode != 0, "Expected non-zero exit code when bind fails"
    assert "failed to bind" in result.stderr.lower()

    cfg_file = tmp_path / "haproxy_lab" / "etc" / "haproxy" / "haproxy.cfg"
    # Config file is still generated even if bind fails; this mirrors real-world
    # behavior where config can be written but startup can fail.
    assert cfg_file.exists(), "haproxy.cfg should still be created on bind failure"


@pytest.mark.prio1
def test_custom_bind_port_reflected_in_generated_config(run_script, tmp_path):
    """Config should reflect custom bind port provided via environment."""

    port = 9090
    result = run_script(
        extra_env={
            "HAPROXY_BASE_DIR": str(tmp_path / "haproxy_lab"),
            "HAPROXY_BIND_ADDR": "127.0.0.1",
            "HAPROXY_BIND_PORT": str(port),
        }
    )

    assert result.returncode == 0, result.stderr

    cfg_file = tmp_path / "haproxy_lab" / "etc" / "haproxy" / "haproxy.cfg"
    content = cfg_file.read_text()
    assert f"bind 127.0.0.1:{port}" in content
