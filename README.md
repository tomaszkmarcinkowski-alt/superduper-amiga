# SuperDuper for Amiga

SuperDuper is Sebastiano Vigna's classic Amiga floppy-disk copier. This
continuation starts at **3.50** and adds standard ADF transfers and a more
usable Options window. The Amiga executable is called `SD`; AmigaDOS Version
reports `37.50`.

**3.50 Test 2 is a prerelease.** Use disposable floppy images in WinUAE first.
Writing to a floppy replaces its contents. Keep originals write-protected and
back up an existing ADF before replacing it.

## Screenshots

Main window with **Enable ADF** active:

![SuperDuper main window with ADF enabled](docs/superduper-main-adf.png)

The **Options** window:

![SuperDuper Options window](docs/superduper-options.png)

## Get started

1. Download the `SuperDuper-3.50-test.2-m68k.zip` asset from
   [Releases](../../releases) and extract it to a new drawer.
2. Keep `SD` and `SD.info` together. Double-click `SD` in Workbench or run it
   from the AmigaDOS Shell.
3. For ADF, open **Options**, enable **Enable ADF**, select the source and
   destination, then click **Copy**. SuperDuper opens the AmigaOS file requester
   at that point. With ADF disabled, the **DF3** slot uses the physical drive.
   If `asl.library` V37 or newer is unavailable, ADF and both Options **?**
   buttons are disabled; regular floppy operations and manual entry still work.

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
