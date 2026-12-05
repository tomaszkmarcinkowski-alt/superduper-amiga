# 3.50 Test 1 verification

| Test | Result |
| --- | --- |
| Clean MC68000 GCC/vasm build | Pass. Amiga Hunk executable. |
| Host tests, `sh host/test.sh` | Six test programs passed: file adapter, transfer mock, ADF format, requester/numeric controls, shortcuts, font-aware layout. |
| Latest graphical QA build vs clean rebuild | Identical executable bytes. Visual review of fixed-size Options was on WinUAE / AmigaOS 3.2. |
| End-to-end timing and copying on physical Amigas | Not certified for this prerelease. |
| Full compatibility matrix across Kickstart/Workbench and drive models | Not yet run. |

## Suggested WinUAE checklist

Use only fresh copies of test images. Keep a second untouched copy and write
down SHA-256 values before testing. Enable two standard DD floppy drives.

1. With **Enable ADF** off, check that **DF3** is available if WinUAE exposes
   the fourth drive; inspect Options with a small and a large screen font.
2. Enable ADF and verify that the fourth row reads **ADF** in both groups.
   Select ADF on one side at a time; the opposite ADF gadget must be disabled.
3. Try opening and cancelling the ADF file requester in both directions. No
   file or disk should be changed.
4. Image a DD source to a new ADF. Compare **all** 901,120 bytes to the
   original image, including the final track. Import that ADF to a disposable
   blank DD image with Verify enabled; compare all bytes again.
5. Check rejection of HD, wrong-length source files, missing media and
   write-protected destinations. Stop an export to check that an old target
   ADF, if present, still survives.
6. In Options, check the two **?** buttons do not share paths. The selected
   Virtual Disk entry should contain a device name, not a drawer prefix.
   Try **F**, **E**, and **C** and the numeric **− / +** controls.
