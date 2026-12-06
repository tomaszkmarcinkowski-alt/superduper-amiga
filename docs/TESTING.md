# SuperDuper 3.50 Test 3 verification

| Test | Result |
| --- | --- |
| MC68000 GCC/vasm build, host test suite | Passed. Release executable from the current Test 3 candidate. |
| WinUAE / AmigaOS 3.2, 880 KiB DD | Verify-enabled import and export matched all 901,120 bytes. |
| WinUAE / AmigaOS 3.2, 1760 KiB HD | Export and verified import into two distinct emulated HD floppies both matched all 1,802,240 bytes. |
| Mixed DD/HD import preflight | WinUAE rejected both mismatches without writing any selected target. |
| UI and requester paths | Drive and mode selection locks, Cancel in both directions, modern native iconify and font-dependent layout covered by development QA; see the linked evidence. |
| Exact binary without asl.library | In a separate AmigaOS 3.2 boot copy with the on-disk library omitted: ADF Image visibly disabled and not selectable; Virtual Disk browse disabled; device name remained manually editable. |
| Conventional Disk2Disk and Verify | No clean Verify on the tested WinUAE profile; see controls below. |
| Physical floppy drives, older AmigaOS, full compatibility matrix | Not certified; no AmigaOS 2.x execution or physical HD/DD testing. |

See the [detailed ADF results](ADF-IMAGE.md) for executable and image hashes
and the differences between development baselines. This candidate does not
retroactively qualify the [public 3.50 Test 2](TESTING-3.50-TEST.2.md).

The first conventional-copy test used an unformatted pattern fixture on the older HD development build. WinUAE reported a non-standard format, and SuperDuper reported an error. The final target had 7,140 differing bytes. This run is not counted as a pass.

### Conventional Disk2Disk control

On WinUAE AmigaOS 3.2, A600/ECS, 68020, real CPU speed and floppy speed
100%, we copied a known-good, formatted DOS/1 DD image to separate
disposable targets. The source was write protected, Verify on, Date off.

| Executable / profile | SuperDuper result | Final target vs source |
| --- | --- | --- |
| Test 3 candidate, standard profile | “There were errors.” | All 901,120 bytes matched. |
| Released Test 2, same profile | “There were errors.” | All 901,120 bytes matched. |
| Author’s original 3.13, same profile | “There were errors.” | 12,424 differing bytes across 25 sectors. |
| Original 3.13 with `cycle_exact=true` in the profile | “There were errors.” after the WinUAE non-standard floppy warning | All 901,120 bytes matched. |

Source SHA-256:
`f4da31733a9937e22d67549a36eaedd4883e6580821010a382f43695cae3806c`.
Original 3.13 comes from [Sebastiano Vigna’s own
archive](https://vigna.di.unimi.it/amiga/SD3V13.lha); its SD binary hash is
`63bfc80582303b2b989aa055b9d16289b617aabb035ce50ef9315ee26e628208`.
The original standard-profile differences were at sectors 866–868,
902–912 and 924–934, counting from zero. The timing-profile run improved the
image comparison but did not make Verify pass. This reproduces the error
before Test 3, not its cause. Disk2Disk uses the legacy raw floppy path;
the separate ADF Image mode passed the DD/HD tests above.
