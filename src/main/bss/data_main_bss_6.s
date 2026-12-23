; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 3 .bss symbols, range 0x02104f4c..0x02104f58.
; split from the original single-TU cluster to carve out matched symbols (fragment 1 of 5, cm-bss-convert-1).
; data_02104f3c, just before, belongs to src/main/func_02008024.c.

        .bss

        .global data_02104f4c
data_02104f4c:
        .space 0x4
        .global data_02104f50
data_02104f50:
        .space 0x4
        .global data_02104f54
data_02104f54:
        .space 0x4
