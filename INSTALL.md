# Install

Contents:

- [Prerequisites](#prerequisites)
- [Build the ROM](#build-the-rom)
- [Matching the whole ROM](#matching-the-whole-rom)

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

A successful build ends with one of these lines:

- `rods_usa.nds: OK`: the ROM is identical to the original.
- `rods_usa.nds: OK except for the secure area and header CRCs, which need arm7_bios.bin`: everything is identical except four bytes of checksums in the ROM header. See the next section.

> [!NOTE]
> On Linux, wibo runs the compiler. To use Wine instead, run `configure.py` with `-w <path/to/wine>`.

## Matching the whole ROM

The ROM header holds a checksum of the *encrypted* secure area at `0x6c`, and a header checksum at `0x15e` that covers the first one. Encrypting the secure area needs a key table from the DS's ARM7 BIOS. Without it, the build compares every other byte with your base ROM.

To check those four bytes too, [dump the ARM7 BIOS from your DS](https://wiki.ds-homebrew.com/ds-index/ds-bios-firmware-dump) to `arm7_bios.bin` in the root of this repository, then run `configure.py` and `ninja` again. These dumps are supported:

| File name       | SHA-1                                      |
| --------------- | ------------------------------------------ |
| `arm7_bios.bin` | `6ee830c7f552c5bf194c20a2c13d5bb44bdb5c03` |
| `arm7_bios.bin` | `24f67bdea115a2c847c8813a262502ee1607b7df` |
