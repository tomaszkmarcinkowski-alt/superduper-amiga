# SuperDuper 3.50 user guide

## Start and choose a mode

`SD` is an AmigaOS m68k executable with a matching `SD.info` Workbench icon.
Start it by double-clicking the icon or running `SD` from the directory in
AmigaDOS Shell. The classic program is designed for AmigaOS Release 2 or later;
this prerelease is not a certification of all older systems or all drives.
Consult [TESTING.md](TESTING.md) before relying on an untested combination.

Without ADF mode, the regular disk-copy modes and **DF0:** through **DF3:** are
available as before, subject to drive availability. The
[original manual](SuperDuper.doc) covers those modes, buffers, startup options,
hotkeys, and ARexx. The same full documentation is also supplied in
[AmigaGuide](SuperDuper.guide) and [Texinfo](SuperDuper.texinfo).
It documents the original 3.13 release; the differences below apply to 3.50.

## Copy between a drive and a standard ADF

**ADF Image** requires `asl.library` V37 or newer. Without it, the three
classic modes remain available through the usual controls, and the Virtual Disk
device name can still be typed manually.

1. Choose **ADF Image** in the main window. The physical drives DF0–DF3
   remain in place. Select one source drive to export, or one or more
   destination drives to import. Deselect the last selection to switch
   direction.
2. Leave the cylinder range at **0–79**, insert the required media, and
   select **Copy**. ASL opens in save mode for export and open mode for import.
   Both requesters filter for `#?.adf`. Cancelling does not start I/O.
3. **Verify** reads back target tracks after writing and compares them to the
   image. Never use your only copy for a write test. Stopping a disk write
   can leave partly written destinations. Export stages the complete image
   before replacing an existing output file.

Supported images are flat standard Amiga ADFs: 80 cylinders, two sides,
512 bytes per sector. DD is 11 sectors per track (901,120 bytes); HD is 22
(1,802,240 bytes). On import every target must match the image geometry.
Extended or raw-track ADFs, copy-protection data, ADF-to-ADF transfers,
and automatic or ARexx ADF copies are not supported. Use an image on a
volume separate from the floppy drives in use.

## Options changes

| Control | Purpose |
| --- | --- |
| **Virtual Disk → Name → ?** | Browse `DEVS:` for files matching `#?.device`; the name field receives the device basename. |
| **− / +** | Adjust the associated numeric field by one, subject to its allowed range. |
| **PrintErrors / IncName** | Keyboard shortcuts **E** and **C** in Options. |

Options has no resize gadget. Its dimensions are calculated for the current
font. **ADF Image** replaces the old HD Buffer mode, and its **Filename**
control is no longer present. The separate **VD Buffer** and its **Name**
control are retained. The [ADF Image guide](ADF-IMAGE.md) describes legacy
preferences, old ARexx command handling, and requester compatibility.

## Reporting a problem

Include the program version, AmigaOS version, Amiga hardware or WinUAE
version, enabled drives, operation, ADF image size, error text and exact steps.
State whether **Verify** was on. Where possible, report hashes of synthetic
test images instead of uploading personal disk contents or ROM files.

## Skrócona instrukcja po polsku

Wypakuj paczkę do osobnego katalogu; uruchom `SD` z Workbencha lub Shell.
W głównym oknie wybierz **Mode → ADF Image**. Do eksportu zaznacz jeden napęd
po stronie źródła, do importu jeden lub więcej po stronie celu. Po kliknięciu
**Copy** pojawi się okno wyboru pliku. Obsługiwane są standardowe ADF-y DD
(**901 120 bajtów**) i HD (**1 802 240 bajtów**). Testuj na kopiach dyskietek.
