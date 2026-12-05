# SuperDuper 3.50 Test 1

First public test build of the MC68000 continuation of Sebastiano Vigna's
classic Amiga floppy copier.

- Standard 880 KiB ADF as source or destination, using the AmigaOS file
  requester when **Copy** is started.
- Switch between real **DF3:** and **ADF** with **Options → Enable ADF**.
- Filename and Virtual Disk device browsers, numeric step controls, and a
  fixed-size, font-aware Options window.
- Built from source with Amiga GCC and vasm. All six host test programs
  passed. See the [test matrix](TESTING.md) and [changelog](../CHANGELOG.md)
  for scope and known limitations.

**Pre-release:** test with disposable images first. An ADF import writes
floppy tracks and can overwrite all existing data. The ZIP contains the
Amiga binary, Workbench icon, both the original and updated manuals, and
the MIT license. It does not contain AmigaOS, ROMs, XPK, or private QA data.
