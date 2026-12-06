# SuperDuper 3.50 Test 4

Prerelease for classic Amiga (MC68000 minimum). This continuation of
Sebastiano Vigna's SuperDuper retains the original MIT copyright notice
and includes the Workbench icon and manual. AmigaOS Version reports 37.50.

## What's new

- **ADF Image uses classic drive I/O.** Both directions now use
  SuperDuper's raw DMA and shared MFM code. DD and HD standard ADFs remain
  supported; the file still contains decoded sectors, not raw MFM data.
- **Info shows ADF progress and retries.** Recoverable track failures use
  the configured retry count and do not stop the rest of the copy. ADF
  uses the normal final requester, **There were errors.**
- **Completed salvage keeps the chosen ADF filename.** Unreadable
  source tracks are zero-filled. No separate partial image is created.
  Use a new filename if you want to keep an existing ADF. Cancellation
  or a file I/O error prevents installation of the new output.

Use write-protected source disks and disposable targets, with **Verify**
enabled for writes. Do not remove or exchange media during a transfer.

## Validation

- Host suite and MC68000 build passed for this release. The compiled
  executable contains the single shared final error string.
- WinUAE / AmigaOS 3.2 at 100% floppy speed, configured Cycle Exact:
  the shared-DMA development build imported a DD image byte-for-byte.
  A DD export completed with four unreadable tracks zero-filled. The
  source was unchanged.
- The shared-DMA development build was reported working on a physical
  Amiga. Hardware details, checksums and test coverage were not reported.
  This release aligns the requester wording; it was not rerun on hardware.
- HD with the new raw DMA path is covered by host transfer tests, not by
  a complete run on physical HD drives or in WinUAE. AmigaOS 2.x was not
  run. See [ADF test details](ADF-IMAGE.md#development-qa-shared-raw-dmamfm-backend)
  and the [classic Disk2Disk controls](TESTING.md#conventional-disk2disk-control).
