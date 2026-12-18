# wic-linux — native Linux WarpIN packer

This directory builds a Linux command-line packer from **WarpIN's own archive
backend** (`src/wiarchive/wiarchive.cpp`, `wiarchiverw.cpp`, `wicomp.cpp`,
`widecomp.cpp`, `include/wiarchive/wiarchive.h`). The OS/2 PM front end
(`src/wic/wic.cpp`) is not used — it depends on OS/2 APIs and cannot run under
Wine. The result is a real `.wpi` archive written by WarpIN code, not a
reimplementation of the format.

## Build

```sh
cd /data/warpin/linux
make clean && make
```

Compatibility shims under `linux/compat/` replace the OS/2-only dependencies:

- `cppbase/bs_base.h`, `cppbase/bs_list.h` — minimal `BSRoot`/`list` layer
  (upstream lives in `https://svn.netlabs.org/repos/xwphelpers/trunk`),
- `libbz2/bzlib.h` — forwards to the system bzip2 header,
- `io.h`, `direct.h`, `sys/utime.h` — `_tell`/`_filelength`/`_chsize`,
  `O_BINARY`, `S_IREAD`/`S_IWRITE`, OS/2-style include names.

The binary structures in `include/wiarchive/wiarchive.h` were changed from
32-bit-assuming `long` to fixed `int32_t`/`uint32_t` fields, so their sizes on
64-bit Linux match WarpIN's 32-bit format (`WIArcHeader=532`,
`WIPackHeader=48`, `WIFileHeader=285`).

## Usage

```sh
/data/warpin/bin/wic OUTPUT.wpi \
  -c STAGING_DIR -s SCRIPT.wis \
  -n "Vacuum" -x sdk [-a 1] [-q] [mask ...]
```

| Option | Meaning |
|---|---|
| `-c DIR` | root of the staged installation tree |
| `-s FILE` | WIS installation script (plain text, trailing NUL added) |
| `-n NAME` | package name |
| `-a N` | package number (default 1) |
| `-x TOPDIR` | exclude a top-level directory (repeatable; e.g. `sdk`) |
| `-q` | quiet |
| masks | `fnmatch` patterns for archive names (default `*`) |

The output file must not exist: WarpIN validates an existing archive before
updating it and rejects files written by an incompatible earlier build.

## Verification

```sh
file OUTPUT.wpi                       # must report "OS/2 WarpIN Archive"
```

For a full check, parse the archive back: read the compressed WIS script after
the 532-byte header, walk every `WIFileHeader` plus payload, bzip2-decompress
method-1 entries and compare them with the staged files. The Vacuum archive
built from `build-os2/wpi-stage` contains 916 files and every entry is
byte-identical to its source file.

Note: WarpIN itself does not validate CRC values when extracting. Upstream
`wic.exe` writes inconsistent CRCs for stored entries (a bug in `Store()`);
this port fixes the CRC finalisation, but the CRC field should not be used as
the sole acceptance criterion. Byte-level round-trip comparison is.
