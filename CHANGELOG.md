# Changelog

## 3.50 Test 4 (AmigaOS version 37.50)

- ADF export and import use the same raw DMA drive access and MFM codec
  as classic buffered copying, rather than trackdisk sector/format commands.
- Info shows ADF progress per drive. Track failures follow the selected
  retry count; copying continues after recoverable track failures.
- A completed export with unreadable tracks fills those tracks with
  zeroes under the chosen ADF filename, with no second partial image.
  Stop or file I/O failure still prevents replacing the selected ADF.
- ADF and classic modes share “There were errors.” and the same disk
  presence, write protection and incompatible-drive messages. ADF-specific
  file and size errors retain their own messages.

## 3.50 Test 3 (AmigaOS version 37.50)

- **ADF Image** replaces HD Buffer. DF0–DF3 are always physical drives.
  Select one source to export or one or more destinations to import. ADF
  and physical endpoints cannot be selected in conflicting directions.
- Supports standard 880 KiB DD and 1760 KiB HD ADFs. All selected destinations
  are checked before any write. **Verify** reads back each written track.
- Fixed a Test 2 stall after selecting/cancelling ADF. The classic drive-click
  timer no longer leaves the ADF event loop spinning.
- Preserved the device chooser and manual Name entry. ASL V37 uses an
  Intuition modal guard; V38+ uses native ASL parent-window sleep. If ASL
  is absent, the classic modes still work.
- Centered the physical drive labels and added native title-bar iconification
  on Intuition V47 and newer. Earlier versions retain the existing button.
- Removed the obsolete HD Buffer Filename control. Legacy `Mode HDBuffer`
  is rejected instead of initiating an unintended physical copy.

## 3.50 Test 2 (AmigaOS version 37.50)

- Aligned the shared drive/ADF labels and used uppercase DF0–DF3 without colons in the main window.
- Added Tomasz Marcinkowski to the main window title alongside original
  author Sebastiano Vigna. The original copyright remains unchanged.

- Fixed Guru 8000 0003 when exiting: unopened library bases now start at
  zero, and shutdown no longer accesses the terminated copier process.
- If ASL V37 cannot be opened, keep the physical DF3 slot and manual Options
  fields; disable Enable ADF and the two Options browse buttons.

## 3.50 Test 1 (AmigaOS version 37.50)

Known issue: the original Test 1 can raise Guru 8000 0003 when closing.
Use Test 2 for testing.

### Added

- **Enable ADF** in Options. The DF3 slot becomes a file endpoint while enabled;
  DF0–DF2 remain drive slots. The opposite ADF endpoint is blocked, so no
  ADF-to-ADF copy can be started.
- AmigaOS ASL open/save requester for the ADF endpoint, launched from **Copy**.
  Reads and writes use standard 880 KiB DD images.
- ADF export stages a complete image before installing it and attempts to
  restore any previous file if final replacement fails. Drive transfers check
  geometry, media presence and write protection; **Verify** reads back target
  tracks when enabled.
- Options: **?** next to **Filename** for the separate HD Buffer path, **?** next
  to Virtual Disk **Name** for a `.device` in `DEVS:`, and **− / +** next to numeric
  controls. The device chooser keeps only the registered device basename.
- Options shortcuts: **F** for Enable ADF, **E** for PrintErrors, and **C** for
  IncName. Main-window shortcuts were not reassigned.

### Changed

- Options uses font measurements for the layout and opens at a fixed size
  chosen for the current interface font. Manual resizing is disabled.
- The MC68000 build uses Amiga GCC and vasm rather than requiring SAS/C. The
  original 68000 disk/interrupt assembly is retained, with a GCC-compatible
  calling convention and startup path.

### Scope

ADF operations are a GUI-only copy mode for whole DD disks (cylinders 0–79).
No HD, extended/raw-track or copy-protected ADF, image-to-image mode, or ADF
automation through ARexx is offered. XPK remains a separate optional runtime
dependency for the relevant legacy features, not an ADF requirement.

## 3.13 and earlier

See the [original changes](docs/Upstream-Changes.txt) and
[original README](docs/Upstream-README.txt).
