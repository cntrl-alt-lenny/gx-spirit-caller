; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 6 .bss symbols, range 0x02186a68..0x02186b00.
; split from the original single-TU cluster to carve out matched symbols (fragment 2 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-3).
; split from the original cluster to carve out matched symbols (fragment 2 of 2, cm-bss-convert-5).
; split from the original cluster to carve out matched symbols (fragment 1 of 2, cm-bss-convert-6).

        .bss

        .global data_02186a68
data_02186a68:
        .space 0x80
        .global gObject3dState
gObject3dState:
        .space 0x6
        .global gObject3dState_FirstRangeCount
gObject3dState_FirstRangeCount:
        .space 0x2
        .global gObject3dState_TextureSkipMask
gObject3dState_TextureSkipMask:
        .space 0x8
        .global gModelPaletteSkipMask
gModelPaletteSkipMask:
        .space 0x4
        .global data_02186afc
data_02186afc:
        .space 0x4
