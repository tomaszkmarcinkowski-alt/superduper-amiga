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
