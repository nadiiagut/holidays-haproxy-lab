# Holidays Project

A Python project for managing and calculating holidays.

## Setup

1. Create a virtual environment:
   ```bash
   python -m venv venv
   source venv/bin/activate  # On Windows: .\venv\Scripts\activate
   ```

2. Install dependencies:
   ```bash
   pip install -r requirements.txt
   ```

## Installing HAProxy (system-wide)

The lab script `genhaproxyconfig.pl` is designed to *model* how HAProxy would be
configured. It does **not** require a real HAProxy binary to run, but if you
want HAProxy installed on your system for experimentation, use your OS package
manager, for example:

- On Debian/Ubuntu:
  ```bash
  sudo apt-get update
  sudo apt-get install haproxy
  ```

- On RHEL/CentOS/Rocky:
  ```bash
  sudo yum install haproxy
  ```

- On macOS (Homebrew):
  ```bash
  brew install haproxy
  ```

The tests in this project do **not** depend on a system HAProxy install; they
only check the generated `haproxy.cfg` and a simulated `bind()` call.

## Compiling C helper libraries (optional but recommended)

Some tests use LD_PRELOAD helpers built from C sources in
`test_resources/c_helpers/`. From the `holidays/` directory run:

```bash
gcc -Wall -shared -fPIC test_resources/c_helpers/fakelib.c -o fakelib.so -ldl
gcc -Wall -shared -fPIC test_resources/c_helpers/fake_sockets.c -o fake_sockets.so -ldl
```

The test suite will skip tests that require these helpers if the `.so` files
are not present.

## Running the genhaproxyconfig.pl script

From the `holidays/` directory:

```bash
perl genhaproxyconfig.pl
```

By default this will:

- Create a lab directory `haproxy_lab/etc/haproxy/` under the current
  working directory.
- Write a minimal `haproxy.cfg` into that directory.
- Attempt to bind to `127.0.0.1:8080` to simulate HAProxy startup.

You can control the behavior via environment variables:

```bash
HAPROXY_BASE_DIR=/tmp/haproxy_lab \
HAPROXY_BIND_ADDR=127.0.0.1 \
HAPROXY_BIND_PORT=9090 \
perl genhaproxyconfig.pl
```

## Running Tests

From the `holidays/` directory, after installing Python dependencies:

```bash
pytest tests/
```

The HAProxy lab tests for `genhaproxyconfig.pl` live in
`tests/test_genhaproxyconfig_pl.py` and use the C helper libraries (if
compiled) to simulate different `bind()` outcomes.
