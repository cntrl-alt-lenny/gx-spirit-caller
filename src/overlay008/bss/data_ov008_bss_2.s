; Cluster A wave 4 — overlay 008 (brief 139).
; mwasmarm syntax + dsd LCF auto-routing.
; 5 .bss symbols, range 0x021b2d28..0x021b2dc8.
; split from the original cluster to carve out matched symbols (fragment 2 of 2, cm-bss-convert-6).

        .bss

        .global data_ov008_021b2d28
data_ov008_021b2d28:
        .space 0xc
        .global data_ov008_021b2d34
data_ov008_021b2d34:
        .space 0x40
        .global data_ov008_021b2d74
data_ov008_021b2d74:
        .space 0x4c
        .global data_ov008_021b2dc0
data_ov008_021b2dc0:
        .space 0x0
        .global data_ov008_021b2dc0_alias
data_ov008_021b2dc0_alias:
        .space 0x8
