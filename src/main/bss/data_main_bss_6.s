; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 3 .bss symbols, range 0x02104f4c..0x02104f58.
; split from the original single-TU cluster to carve out matched symbols (fragment 1 of 5, cm-bss-convert-1).
; gSaveState, just before, belongs to src/main/Save_CheckBackup.c.

        .bss

        .global gSave
gSave:
        .space 0x4
        .global gSave_OptionBits
gSave_OptionBits:
        .space 0x4
        .global gSave_ListPictureBits
gSave_ListPictureBits:
        .space 0x4
