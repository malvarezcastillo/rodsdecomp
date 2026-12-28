# Install

Contents:

- [Prerequisites](#prerequisites)
- [Build the ROM](#build-the-rom)

## Prerequisites

The build is verified on x86-64 Linux. The tools also support Windows, but this project has not been tested there.

1. Install Python 3.11 or later and Ninja.
2. Create a virtual environment and install the Python dependencies:
```shell
python3 -m venv .venv
.venv/bin/python -m pip install -r tools/requirements.txt
```
3. Optionally, install the pre-commit hooks:
```shell
.venv/bin/pre-commit install
```
4. Put your ROM in [`extract/`](extract/README.md) as `baserom_rods_usa.nds`.

## Build the ROM

```shell
.venv/bin/python tools/configure.py usa
ninja
```

The first run downloads the compiler and the other tools, checks them against the SHA-256 sums in `tools/download_tool.py`, extracts the ROM, and then builds `rods_usa.nds`.

A successful build ends with `rods_usa.nds: OK`, which means that the ROM is identical to the original.

> [!NOTE]
> On Linux, wibo runs the compiler. To use Wine instead, run `configure.py` with `-w <path/to/wine>`.
