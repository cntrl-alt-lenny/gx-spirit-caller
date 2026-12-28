; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 4 .bss symbols, range 0x0219a93c..0x0219adb8.
; split from the original single-TU cluster to carve out matched symbols (fragment 3 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 2 of 2, cm-bss-convert-2).

        .bss

        .global gCardData
gCardData:
        .space 0xc
        .global gTextReadBuffer
gTextReadBuffer:
        .space 0x400
        .global gCardText
gCardText:
        .space 0x30
        .global gCardTextTextState
gCardTextTextState:
        .space 0x40
