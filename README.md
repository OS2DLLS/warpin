# WarpIN on Linux

This checkout contains the official WarpIN sources (Netlabs SVN trunk, r626).
WarpIN's original `wic.exe` is an OS/2 Presentation Manager program and cannot
run on Linux (Wine does not execute OS/2 PM binaries). This workspace therefore
builds a **native Linux packer** from WarpIN's own archive backend,
`WIArchiveRW`, instead of porting the OS/2 GUI front end.

The result is a genuine `.wpi` archive: the same headers, bzip2 compression,
WIS script handling and CRC algorithm as WarpIN produces on OS/2.

## Layout

```text
/data/warpin/
├── include/                  upstream headers
├── src/wiarchive/            archive backend (used by the Linux build)
├── src/wic/                  original OS/2 command-line front end (not built)
├── linux/
│   ├── Makefile              native Linux build
│   ├── wic_linux.cpp         slim CLI over WIArchiveRW
│   ├── compat/               OS/2-to-Linux compatibility headers
│   └── README.md             build and verification details
└── bin/wic                   installed Linux binary
```

`linux/compat` replaces the two OS/2-only dependencies that are not shipped in
the WarpIN repository: `cppbase` (from `xwphelpers`) and the OS/2 C runtime
helpers. The binary structures in `include/wiarchive/wiarchive.h` use fixed
32-bit field types so their on-disk layout matches WarpIN's 32-bit format on a
64-bit Linux host.

## Build

```sh
cd /data/warpin/linux
make clean && make
make install        # installs /data/warpin/bin/wic
```

No packages are installed system-wide; only the system bzip2 development
headers and a C++ compiler are required.

## Pack a directory into a WPI

Stage a complete installation tree first. For an OS/2 Qt application this must
include the application and plugins, the Qt 6 DLLs and Qt plugins, OpenSSL,
pthreads, and the kLIBC/GCC runtime DLLs. Do not include the plugin SDK in an
end-user archive.

```sh
/data/warpin/bin/wic OUTPUT.wpi \
  -c STAGING_DIR \
  -s SCRIPT.wis \
  -n "Vacuum" \
  -x sdk
```

Options:

| Option | Meaning |
|---|---|
| `-c DIR` | root of the staged installation tree |
| `-s FILE` | WIS installation script (plain text; the trailing NUL is added automatically) |
| `-n NAME` | package name |
| `-a N` | package number, default `1` |
| `-x TOPDIR` | exclude a top-level directory; repeatable |
| `-q` | quiet |
| `mask ...` | `fnmatch` patterns for archive names; default `*` |

The output file must not already exist: WarpIN validates an existing archive on
open and rejects archives written by an incompatible earlier build. Remove it
before repacking.

A minimal WIS script (ASCII, no `CODEPAGE`, no WPS object):

```xml
<WARPIN>
<HEAD>
<PCK INDEX=1 PACKAGEID="Vendor\App\2\2\0"
     TARGET="$(WARPIN_DEFAULTAPPSPATH)\App" TITLE="App 2.2.0"
     SELECT NODESELECT
     >App with all runtime dependencies.</PCK>
</HEAD>
<BODY>
<PAGE INDEX=1 TYPE=TEXT>
<NEXTBUTTON TARGET=0>~Install</NEXTBUTTON>
<TEXT>Installing App.</TEXT>
</PAGE>
</BODY>
</WARPIN>
```

Add `CREATEOBJECT` only after this baseline installs successfully: WPS-object
creation runs through additional codepage conversion paths and has been
observed to surface as `pCodec is NULL.` on older WarpIN builds.

Known upstream failure: `pCodec is NULL.`

This message comes from xwphelpers (`BSString`/`BSUniCodec`), but a verified
report in `comp.os.os2.apps` shows the usual cause is a **mismatched WarpIN
runtime**: a new `warpin.exe` together with an old `wpirtl.dll` found earlier in
`LIBPATH`. The reporter fixed it by replacing the old DLL. See
`https://groups.google.com/g/comp.os.os2.apps/c/xcTIzRzMUE8`.

On OS/2, check before blaming the package:

```cmd
echo %LIBPATH%
dir \os2\dll\wpirtl.dll
dir \ecs\install\warpin\wpirtl.dll
```

Make sure the `wpirtl.dll` from the **same WarpIN 1.0.26 installation** as
`warpin.exe` is the first one in `LIBPATH`; remove or rename stale copies from
older WarpIN/eCS installations. Also verify that `CONFIG.SYS` uses a supported
codepage (`CODEPAGE=437,850` or `850`). xwphelpers explicitly supports 850.

## Verification

```sh
file OUTPUT.wpi
```

This must report `OS/2 WarpIN Archive`. For a full check, parse the archive
back: the bzip2-compressed WIS script sits directly after the 532-byte archive
header, followed by the package header and then one `WIFileHeader` plus payload
per file. Decompress method-1 entries and compare them byte-for-byte with the
staged files. See `linux/README.md` for the CRC caveat.

Known upstream quirk: WarpIN does not validate entry CRCs when extracting, and
the original `wic.exe` writes inconsistent CRC values for stored files. This
build fixes CRC finalisation, but a byte-level round trip is the reliable
acceptance test.

## Related tooling

The Hermes MCP server at `/data/mcp` bundles the WarpIN format knowledge and a
header-based OS/2 API lookup; its `warpin-linux-tool` skill describes this
packer. Update that copy after changing the port:

```sh
cp -a /data/mcp/. "${HERMES_HOME:-$HOME/.hermes}/mcp-servers/os2-mcp/"
cd "${HERMES_HOME:-$HOME/.hermes}/mcp-servers/os2-mcp" && go build -o os2-mcp .
```
