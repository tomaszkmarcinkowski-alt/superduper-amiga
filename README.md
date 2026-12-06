# SuperDuper for Amiga

SuperDuper is Sebastiano Vigna's classic Amiga floppy-disk copier. This
continuation starts at **3.50** and adds standard ADF transfers and a more
usable Options window. The Amiga executable is called `SD`; AmigaDOS Version
reports `37.50`.

**3.50 Test 4 is a prerelease.** Use disposable floppy images in WinUAE first.
Writing to a floppy replaces its contents. Keep originals write-protected and
back up an existing ADF before replacing it.

## Screenshots

**Main window (Test 3 screenshot; layout unchanged in Test 4):** **ADF Image** is selected in the **Mode** panel;
DF0–DF3 remain physical drive slots.

![SuperDuper 3.50 Test 3 with ADF Image selected in the Mode panel](docs/superduper-test3-main-adf-image.png)

The **Options** window:

![SuperDuper Options window](docs/superduper-options.png)

Without ASL, the fourth choice remains visible but disabled:

![SuperDuper with unavailable ADF Image mode](docs/superduper-no-asl.png)

## Get started

1. Download [SuperDuper-3.50-test.4-m68k.zip](https://github.com/tomaszkmarcinkowski-alt/superduper-amiga/releases/download/v3.50-test.4/SuperDuper-3.50-test.4-m68k.zip) and extract it to a new drawer.
2. Keep `SD` and `SD.info` together. Double-click `SD` in Workbench or run it
   from the AmigaDOS Shell.
3. Choose **ADF Image** in **Mode**. Select one source drive to export or
   one or more destination drives to import, then click **Copy**. DF0–DF3
   always refer to real floppy drives. Standard Amiga DD (880 KiB) and
   HD (1760 KiB) ADFs are supported. Without `asl.library` V37 or newer,
   **ADF Image** is displayed but unavailable and the Virtual Disk browse button is
   disabled; ordinary floppy copying and manual device-name entry still work.

## Compatibility and testing

Test 4 uses the original SuperDuper drive I/O (raw DMA and MFM) for
both ADF directions instead of the Test 3 `trackdisk.device` transfer
path. **Info** shows per-drive progress and retries. The final track-error
requester is the same as for Disk2Disk: **There were errors.** An export
that reaches the end despite unreadable tracks saves the chosen ADF with
those tracks filled with zeroes.

In WinUAE, the Test 4 development build imported DD byte-for-byte, but
its export encountered four unreadable tracks. A physical-Amiga smoke
test was reported successful for that development build; it was not a
full DD/HD or byte-for-byte test matrix. Test 3's previous ADF backend
passed DD/HD emulator round-trips. Classic Disk2Disk can report
verification errors in WinUAE, including in the original 3.13; the
cause remains unconfirmed. See the [Test 4 release notes](docs/RELEASE-3.50-TEST.4.md)
and [Disk2Disk control results](docs/TESTING.md#conventional-disk2disk-control).

See the [3.50 user guide](docs/USER-GUIDE.md) for all new controls, the supported
ADF format, and known limitations; the [test matrix](docs/TESTING.md) separates
confirmed results from untested scenarios. For the original copier, buffering,
preferences, or ARexx, read the complete [classic manual](docs/SuperDuper.doc)
or open `docs/SuperDuper.guide` on AmigaOS. The historical manual describes
3.13, not the new controls.

- [Change log](CHANGELOG.md)
- [Build instructions](docs/BUILD.md)
- [Origin and third-party dependencies](docs/PROVENANCE.md)
- [MIT license](LICENSE)

Original program and documentation: copyright (c) 1991–1994 Sebastiano Vigna.
The official [SuperDuper V3 source](https://vigna.di.unimi.it/amiga/SD3.zip)
is available from [the author's software page](https://vigna.di.unimi.it/software.php).
