# Neo Geo verification log

| Phase | Evidence | Coverage |
| --- | --- | --- |
| P1 | The table generated from MAME 0.289 `snk/neogeo.cpp` holds 289 sets. Regenerating the CPS-2 table with the shared generator reproduced the same 324 sets, regions and chips. On a 285-ZIP MVS folder, the audit (also with `--verify`) found 286 sets complete and both BIOS sets complete (31 MVS and 14 AES options). The 3 incomplete sets (`lbowling`, `trally`, `dragonsh`) each need a chip MAME lists as undumped. The C loader loaded all 286 complete sets and refused the 3 incomplete ones with the same reason. `mslug`'s program ROM, loaded through `ROM_CONTINUE`, starts with the 68000 stack pointer `0010F300`. `romset_test` covers the 32-bit wirings, fills, copies and BIOS options. | [Loader](../README.md#loading-a-set), [audit](../README.md#auditing-a-folder) |
