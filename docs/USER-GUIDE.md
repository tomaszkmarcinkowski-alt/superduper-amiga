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

ADF and both Options **?** buttons require `asl.library` V37 or newer.
Without it, the physical **DF3** slot stays in place and the **Filename**
and Virtual Disk **Name** fields can still be entered manually.

1. Open **Options** and select **Enable ADF**. The **DF3:** row becomes **ADF** on
   both sides of the main window. To use the physical **DF3:** again, clear
   **Enable ADF**.
2. For export, choose **DF0:**, **DF1:** or **DF2:** as source and **ADF** as a
   destination. For import, choose **ADF** as source and select the target
   floppy drive(s). The ADF selection cannot be active on both sides.
3. Leave the cylinder range at **0–79**, insert the required media, and
   select **Copy**. ASL opens in save mode for export and open mode for import.
   Cancelling ASL does not start the copy. Selecting an ADF slot does not open
   ASL on its own.
4. For an import, **Verify** reads target tracks after writing and compares
   them to the image. Never use your only copy for a write test. Stopping a
   disk write can leave a partly written destination; an image export stages
   the file before replacing the output. If an error leaves a staging drawer
   containing `previous`, keep it: it may hold the old image.

The supported format is a flat, standard Amiga DD ADF: 80 cylinders,
two sides, 11 sectors per track, 512 bytes per sector, **901,120 bytes**
(880 KiB). HD, extended or raw-track ADFs, special copy-protection data, and
ADF-to-ADF transfers are outside this prerelease. The image file must be on
a separate volume from the floppies involved. ADF does not use or replace the
HD Buffer file. ADF mode is operated from the GUI, not through ARexx or
automatic copy mode.

## Options changes

| Control | Purpose |
| --- | --- |
| **Enable ADF** | Toggle use of the fourth slot for files rather than DF3. Key **F** in Options. |
| **Filename → ?** | Browse for the separate HD Buffer file. This is not the ADF path. |
| **Virtual Disk → Name → ?** | Browse `DEVS:` for files matching `#?.device`; the name field receives the device basename, e.g. `trackdisk.device`. |
| **− / +** | Adjust the associated numeric field by one, subject to its allowed range. |
| **PrintErrors / IncName** | Keyboard shortcuts **E** and **C** in Options, respectively. |

Options has no resize gadget. Its dimensions are calculated when it opens,
using the current font, so the controls do not depend on one fixed font size.

## Reporting a problem

Include the program version, AmigaOS version, Amiga hardware or WinUAE
version, enabled drives, operation, DD image size, error text and exact steps.
State whether **Verify** was on. Where possible, report hashes of synthetic
test images instead of uploading personal disk contents or ROM files.

## Skrócona instrukcja po polsku

Wypakuj paczkę do osobnego katalogu; uruchom `SD` z Workbencha lub Shell.
W **Options → Enable ADF** zmienisz czwarty slot **DF3:** w **ADF**. Wybierz
źródło i cel, ustaw cylindry **0–79** i naciśnij **Copy**. Dopiero wtedy
pojawi się okno wyboru pliku. Obsługiwany jest zwykły obraz DD o rozmiarze
**901 120 bajtów**. Najpierw testuj na kopiach, nie na oryginalnych dyskietkach.
