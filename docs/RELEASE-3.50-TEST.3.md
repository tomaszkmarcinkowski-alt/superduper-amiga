# SuperDuper 3.50 Test 3

Prerelease for classic Amiga, MC68000 minimum. The icon and original
documentation are included; AmigaOS Version reports 37.50. This continuation
is based on Sebastiano Vigna's MIT-licensed SuperDuper. The package preserves
the original notice in LICENSE.

**ADF Image** replaces HD Buffer. Use any installed floppy drive. Export
one drive, or import to one or more matching drives, in standard 880 KiB
DD or 1760 KiB HD format. See [the user guide](USER-GUIDE.md) and
[the ADF verification notes](ADF-IMAGE.md) for workflow, test results and
limits. Use disposable media first; disk writes overwrite data.

## Known limit: classic Disk2Disk

Classic floppy-to-floppy copying reported Verify errors under WinUAE in
Test 3, released Test 2 and the author’s original 3.13. The formatted Test 3
destination matched the source byte-for-byte, but the operation did not
report clean verification. Cycle-exact configuration did not eliminate
the original program’s warning and error. The cause is not confirmed, and
physical floppy drives and AmigaOS 2.x have not been tested. Standard
ADF Image DD/HD round-trips are separate and passed under WinUAE. See
[verification details](TESTING.md).

## Quick physical-Amiga check

1. Use a known-good formatted test floppy as the **write-protected**
   source and a second, disposable floppy as the destination. Do not use
   important disks. Confirm the selected drives before clicking Copy.
2. Select Disk2Disk, turn **Verify on** and **Date off**, and start Copy.
3. Record the model/CPU, OS, drive/density, any final requester, and the
   Info window’s retries/errors. If available, read both disks back into
   ADFs with the same tool and compare their SHA-256 checksums.
