import os
import subprocess
from pathlib import Path

import pytest


PROJECT_ROOT = Path(__file__).resolve().parents[1]
SCRIPT_TO_TEST = PROJECT_ROOT / "test_resources" / "genhaproxyconfig.pl"
FAKELIB_PATH = PROJECT_ROOT / "fakelib.so"
FAKE_SOCKETS_PATH = PROJECT_ROOT / "fake_sockets.so"


@pytest.fixture(scope="session")
def project_root() -> Path:
    return PROJECT_ROOT


@pytest.fixture(scope="session")
def fakelib_paths() -> dict:
    return {
        "fakelib": FAKELIB_PATH,
        "fake_sockets": FAKE_SOCKETS_PATH,
    }


@pytest.fixture(scope="session")
def require_compiled_fakelibs(fakelib_paths: dict) -> None:
    """Ensure the C helper libraries are present.

    Compilation is expected to be done manually as described in README.
    """
    missing = [str(p) for p in fakelib_paths.values() if not p.exists()]
    if missing:
        pytest.skip(
            "Required fakelib shared objects are missing: " + ", ".join(missing)
        )


@pytest.fixture()
def haproxy_lab_dir(tmp_path: Path) -> Path:
    base = tmp_path / "haproxy_lab"
    base.mkdir()
    return base


@pytest.fixture()
def base_env(require_compiled_fakelibs, fakelib_paths: dict, tmp_path: Path) -> dict:
    env = os.environ.copy()
    env["LD_PRELOAD"] = f"{fakelib_paths['fakelib']}:{fakelib_paths['fake_sockets']}"
    # Use a temporary base dir for each test run
    env["HAPROXY_BASE_DIR"] = str(tmp_path / "haproxy_lab")
    return env


def run_genhaproxyconfig(env: dict, extra_args=None):
    if extra_args is None:
        extra_args = []

    cmd = ["perl", str(SCRIPT_TO_TEST), *extra_args]
    return subprocess.run(
        cmd,
        env=env,
        cwd=str(PROJECT_ROOT),
        capture_output=True,
        text=True,
    )


@pytest.fixture()
def run_script(base_env: dict):
    def _run(extra_env=None, extra_args=None):
        env = base_env.copy()
        if extra_env:
            env.update(extra_env)
        return run_genhaproxyconfig(env, extra_args=extra_args)

    return _run
