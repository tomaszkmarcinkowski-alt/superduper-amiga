# ADF Image mode (development; not SuperDuper 3.50 Test 2)

Copy Mode now lists **Disk2Disk**, **Buffer**, **VD Buffer**, and
**ADF Image**, in that order. DF0 through DF3 always refer to real floppy
drives. ADF Image replaces the old HD Buffer mode, not any of those drives.

1. To **export** a diskette, select **ADF Image**, select a single drive
   under **Source**, then click **Copy**. In the **Save ADF image** requester,
   choose the destination image. A failed or stopped export does not replace
   an existing output image.
2. To **import** an ADF, select one or more drives under **Destination** and
   click **Copy**. The **Open ADF image** requester selects the input. Import
   overwrites all selected diskettes; use a blank disposable diskette for
   testing. Enable **Verify** in Options to verify the disk writes.
3. A selected source locks the other sources and every destination. Selecting
   one or more destinations locks every source, but leaves destinations
   selectable. Deselect the last selected drive to change direction. Switching
   into or out of ADF Image clears the endpoints. Cancelling either requester
   does not start I/O. Both requesters filter for `#?.adf`.

Only raw 80-cylinder, two-head Amiga ADFs are supported: DD (11 sectors per
track, 901,120 bytes) and HD (22 sectors per track, 1,802,240 bytes). For
export, the inserted media determines the output geometry. On import, the
file length determines the geometry; every selected disk must match it
before SuperDuper writes to any drive. If `asl.library` V37 or newer is
unavailable, the ordinary modes still work; ADF Image is shown but disabled and the
Virtual Disk Name browse button is disabled. The device name can still be
typed manually.

## Progress, retries, and unreadable tracks

ADF uses SuperDuper's original disk.resource acquisition, raw DMA
`StartRead` / `StartWrite` and MFM sector codecs, not the
`trackdisk.device` read/format path. The file adapter converts between
logical ADF sectors and the same buffers as the buffered copy modes.
Verify uses the original MFM track comparison after a separate read.
Only selected floppy filesystems are inhibited during ADF I/O. Open
the file requester before reserving drives and keep the ADF on a
different volume from the disk being copied. Do not remove or exchange
media during the operation.

The Info window shows the track grid for the source on export and for each
active destination on import. Recoverable track errors follow the configured
retry count; after the last attempt the failed track is marked, copying
continues on other tracks and drives, and the error summary appears at the end.
The existing **Print Errors** option also applies to ADF track errors.

An export that reaches the end despite unreadable source tracks writes zeroes
for those tracks and installs the resulting image at the requested ADF path.
The final requester says “There were errors.”, just like Disk2Disk. See Info
for the affected tracks. SuperDuper does not create
a second output file. Use a new filename if you want to keep an existing ADF
alongside this salvage. If the operation is stopped or source access, output
write, or final replacement fails, no new ADF is installed; staging protects
the previous output. In an import, a failed track may be unchanged or partially
written; do not treat a disk with reported errors as an exact copy. A media
change or write protection excludes that destination if other destinations
can continue.

## Older configuration files and ARexx

The Options **Filename** field controlled the old HD Buffer. It is no longer
shown or saved. The separate **Virtual Disk / Name** and its **?** chooser
remain. The old `Filename` ARexx command is accepted as an inert legacy
setting. `Mode HDBuffer` is rejected; it does not select ADF Image or
automatically start a physical copy. Explicitly choose a supported mode and
select the drives again. `Mode Disk2Disk`, `Mode Buffer`, and `Mode VDBuffer`
retain their meanings. ADF Image uses an interactive requester and is not
enabled by ARexx or saved as an armed startup operation.

## ASL version handling

V38 and later use ASL's native parent-window sleep. V37 uses an invisible
Intuition requester and a private ASL IDCMP. This temporarily blocks parent
selection without changing the prior gadget state. The guard is ended after
success or cancellation. If a requester cannot be allocated or the guard
cannot be installed, file selection is not started. The host test exercises
both version branches and their failure paths; AmigaOS 2.x itself has not
been run.

## Development QA: multi-destination DD build

These results are for local candidate `653c97f`, not the released
3.50 Test 2. MC68000 executable SHA-256:
`3e93fc4e4e89e91d88684f04c7de49258e63e77bbb0f1ce527d04ccfe4a7073b`.

- Host suite and cross-build passed. Mocked transfer verified both
  destinations independently, including a protected second destination
  aborting preflight before writing the first.
- WinUAE / AmigaOS 3.2: observed all four real drive labels and the exact mode
  order. Confirmed both lock directions, disabled clicks, the last drive
  deselection, clearing on mode changes, and both ASL cancellation paths.
  The two target ADF fixtures remained all-zero until the accepted import.
- A single verified DD import updated two distinct disposable targets, DF1
  and DF3. Windows compared all bytes of the input and both targets; each
  was 901,120 bytes, SHA-256
  `006ea7230c103f97d4a61f4fcb6fae859531770fac37d4ff2cd2738e4a40c28f`.
  The original DF0 image did not change.
- The 901,119-byte truncated input and 1,802,240-byte HD input both triggered
  the DD-only size warning. Neither target changed after either attempt.
- No physical drive, AmigaOS 2.x system, or full Kickstart matrix was tested.

## Development QA: standard HD and DD

Local candidate `08d585e`, MC68000 executable 87,204 bytes
(+208 bytes versus the DD-only candidate); SHA-256
`041fb6cafa14dd4dbfc2e16f893ee1e6522a8f362255aee5c450fd368a4da94a`.

- Host tests passed for DD and HD file adapters and transfer paths.
  They check both densities, exact file lengths, actual track I/O and data,
  multiple destinations, and refusal before writes if a later target is
  incompatible. A nonstandard reported cylinder count is rejected.
- WinUAE / AmigaOS 3.2, three emulated 3.5-inch HD drives and one DD drive:
  HD export from read-only DF0 and Verify-enabled import into two distinct
  HD targets on DF1 and DF3. All four files were 1,802,240 bytes and matched
  byte-for-byte, SHA-256
  `575295873eb870d16f77fb5188b0b3c71e1d698cf94f9a0fbfcb5cf5c80a87da`.
- Tried an HD image with both an HD and a DD target selected, and tried a DD
  image with an HD target. Both failed preflight and all selected media
  remained unchanged.
- The same executable imported a DD ADF with Verify into DF2, then exported
  it from that DD drive. Source, written disk and output were each 901,120
  bytes and byte-identical, SHA-256
  `006ea7230c103f97d4a61f4fcb6fae859531770fac37d4ff2cd2738e4a40c28f`.
- Real hardware, especially physical HD drives, and AmigaOS 2.x were not
  run. These results do not retroactively qualify the public 3.50 Test 2.

## Development QA: ADF progress and track errors

Host tests and the MC68000 build passed. Tests include retries for read,
write and verify, continuation after exhausted retries, independent
destinations, cancellation during retry, and preservation of existing
output on Stop, output-close or final replacement failure. The completed
salvage writes the chosen ADF path with no extra output file.

WinUAE / AmigaOS 3.2, two emulated DD drives, 800% floppy speed: the
unmodified candidate showed live per-drive progress in Info for export
from DF0 and import into DF1. The source, exported ADF and imported
disk matched all 901,120 bytes. Reference SHA-256:
`006ea7230c103f97d4a61f4fcb6fae859531770fac37d4ff2cd2738e4a40c28f`.
Executable SHA-256:
`5a7226af2df73ff1acf9d4a08b8d0d76c9a106f1a74e1aa107c028c947993636`.

In a separate instrumented executable of the earlier development build,
an injected read error left only track 7 zero-filled. That build saved
`partial.adf`; the current selected-path behavior is covered by host tests. On import to an initially blank disk, an injected
format failure left only track 11 different; later tracks matched the
reference. An injected read error was also active for verify on track 7.
Both operations reached the end and showed an error summary. Neither
real hardware nor AmigaOS 2.x was exercised for this change.

## Development QA: shared raw DMA/MFM backend

Candidate `c45fe68`, MC68000 executable SHA-256
`589ed6c65ceba953fd95bcd200cb8feef71e1556d51463dbdacb81d42fbc74c0`.
Host tests exercise the ADF transfer loop and actual bridge call ordering
against mocked media, including cancellation, media change and write
protection before DMA, retries, geometry mismatch, and staged output.

WinUAE / AmigaOS 3.2, A600/ECS, 68020, 100% floppy speed, configured
Cycle Exact: both DD directions completed and showed drive progress in Info.
Export wrote a 901,120-byte ADF under the selected filename, with a warning
and zero-filled tracks 7, 32, 100 and 109. All other tracks matched the
reference, and the read-only source was unchanged. Import from the original
reference into a blank disposable disk matched all 901,120 bytes, SHA-256
`006ea7230c103f97d4a61f4fcb6fae859531770fac37d4ff2cd2738e4a40c28f`.
This does not qualify clean DD export, native HD, AmigaOS 2.x or real hardware.

The user subsequently reported that the shared-DMA test build worked on
physical Amiga hardware. No density, hardware model or byte comparison was
reported, so this is not a full hardware test matrix. The following
candidate aligns ADF requester text with the original copy modes without
changing the DMA, data, or salvage behavior.
