# SuperDuper 3.50 Test 2

This prerelease keeps AmigaDOS Version 37.50 and standard 880 KiB DD
ADF support from Test 1. The shared source/destination drive labels now
use uppercase DF0–DF3 without colons and align consistently with the replacement ADF
label. The main window credits Sebastiano Vigna and Tomasz Marcinkowski.

This build fixes the Guru 8000 0003 seen when closing Test 1. Mouse
close and Escape both returned to the same AmigaDOS session in WinUAE
with AmigaOS 3.2, including after opening and cancelling an ASL requester. If
`asl.library` V37 cannot be opened, the physical DF3 slot and manual
Options fields remain available, while ADF and browse controls are disabled.

See the [changelog](../CHANGELOG.md), [user guide](USER-GUIDE.md), and
[test matrix](TESTING.md). Use disposable images first; tests on a
physical Amiga are not certified for this prerelease.
