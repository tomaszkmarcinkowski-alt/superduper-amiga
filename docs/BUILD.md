# Build SuperDuper 3.50

## Requirements

- A POSIX host with GNU Make.
- Amiga GCC toolchain: tested with the AmigaDev GCC 16.2.1b SDK and
  `vasmm68k_mot` 2.0f. The SDK needs its usual Amiga NDK headers, includes
  and `libamiga`. The output is a classic Amiga Hunk executable for MC68000.
- XPK developer headers. Get [xpk_Develop.lha](https://aminet.net/package/util/pack/xpk_Develop)
  separately from Aminet. Extract it locally with an LHA extractor and find
  the `Include/C` directory containing `xpk/` and `proto/xpkmaster.h`. The
  tested archive SHA-256 is
  `b1fb63ef7f28aff805be5e003e160296704ae7acf0503269e75919e6b4225a33`.

Neither the SDK nor XPK material is shipped with this repository or release.
Do not install XPK merely to use standard ADF; it is for the original
compression-related functionality.

## Build and test

From the repository root:

```sh
make -f Makefile.m68k SDK=/opt/m68k-amigaos XPK_INCLUDE=/path/to/Include/C
sh host/test.sh
```

The build produces `gcc-build/SD` and `gcc-build/SD.info`. Override `SDK` with
its absolute root (the directory with `bin/` and `m68k-amigaos/`). If you do not
override `XPK_INCLUDE`, Make looks in `deps/xpk_Develop/Include/C`. The old
`SD3/Makefile` is a historical SAS/C build file; it is not the supported
3.50 build.

The host suite uses a native C compiler and produces temporary executables.
To build the separate native m68k smoke harness:

```sh
make -f Makefile.m68k SDK=/opt/m68k-amigaos XPK_INCLUDE=/path/to/Include/C gcc-build/smoke
```

The harness checks native interfaces and a complete DD image round trip
through the DOS file adapter; use only a test guest (writes to RAM:).
A successful host or native smoke test does not certify trackdisk I/O
on a physical drive.

## Produce the release ZIP

After building, run `sh scripts/package.sh` (requires `zip`, `install`, and
`sha256sum`). It creates the archive and checksum under `dist/`. The guide
is also included beside the executable for the built-in Help menu. Only the
executable, icon, documentation and license are staged; no SDK material or
working-tree test data is picked up.

## Rebuild the Test 3 binary package

After building the executable, run `scripts/package.sh` (Python 3 required).
To package a non-default build directory, pass it as the first argument;
the optional second argument is the output directory.

```sh
scripts/package.sh gcc-build dist
(cd dist && sha256sum -c SHA256SUMS)
```

With identical inputs and the same Python/zlib implementation, the archive
is reproducible. It has a fixed timestamp, stable ordering and file modes,
and contains no ROMs, emulator state or SDK files.
