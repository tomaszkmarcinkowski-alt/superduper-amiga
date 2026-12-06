# 3.50 Test 2 verification

| Test | Result |
| --- | --- |
| Clean MC68000 GCC/vasm build | Pass. Amiga Hunk executable. |
| Host tests, `sh host/test.sh` | Six test programs passed: file adapter, transfer mock, ADF format, requester/numeric controls, shortcuts, font-aware layout. |
| Corrected drive labels and title, Options | Pass in WinUAE / AmigaOS 3.2. Main view with ADF enabled and Options captured from the verified binary. |
| Native close, Escape, and close after opening and cancelling Filename ASL | Pass in WinUAE / AmigaOS 3.2. Each returned to the same Shell session and retained a RAM: test file; the Filename value was unchanged by Cancel. |
| ASL unavailable at startup | Pass in WinUAE / AmigaOS 3.2 with a separate build forcing only the ASL open result to fail: both browse buttons and Enable ADF disabled, Options F shortcut ignored, manual fields and physical slots retained, clean exit without resetting. Installed libraries unchanged. |
| End-to-end timing and copying on physical Amigas | Not certified for this prerelease. |
| Full compatibility matrix across Kickstart/Workbench and drive models | Not yet run. |

## Shutdown diagnosis

Test 1 reproduced address-error Guru 8000 0003 on native window close.
The GNU build starts without the SDK startup code and opens its libraries
explicitly. With common symbols, the linker substituted SDK autolib
records with an initial base of `0xffffffff` for several library handles.
Exit attempted to close the unopened translator and, once past that, the
unopened ASL base. The build now uses strong zero-initialized library-base
definitions. The optional Talk feature and ASL requester are retained.

## ADF follow-up in WinUAE / AmigaOS 3.2

**Known issue in the released Test 2 ZIP:** selecting DF0 → ADF and cancelling
the save requester returned to the main window, but the application could
then spin on a completed floppy polling timer. No ADF was written and the
source image remained unchanged. The results in the following table are
from a **subsequent development build** with the idle-loop fix, not from
the Test 2 ZIP.

| Scenario | Development build result |
| --- | --- |
| Cancel ASL in both directions; block the second ADF endpoint | Pass. The application and automation remained responsive. |
| DF0 → ADF → DF1 with Verify on | Pass. Export and destination each matched all 901,120 bytes of the untouched DD source. |
| Reject a 901,119-byte file and a 1,802,240-byte HD ADF | Pass. Standard DD size required. |
| Missing media and write-protected destination | Pass. Distinct messages; the target was not changed. |
| Stop export over an existing disposable ADF | Pass. Existing file preserved and partial staging removed. |
| Options and drive controls | Pass for both browsers, separate paths, bare device name, F/E/C shortcuts, Retry −/+ and four physical slots. |
| Larger screen font and physical Amiga | Not covered by this follow-up. |

These results describe the original DF3/ADF selector. A redesigned ADF
mode needs its own end-to-end verification.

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
