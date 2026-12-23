; Cluster A wave 4 — overlay 015 (brief 139).
; mwasmarm syntax + dsd LCF auto-routing.
; 2 .bss symbols, range 0x021b5df0..0x021b5e28.
; split from the original cluster to carve out matched symbols (fragment 2 of 3, cm-bss-convert-4).

        .bss

        .global data_ov015_021b5df0
data_ov015_021b5df0:
        .space 0x14
        .global data_ov015_021b5e04
data_ov015_021b5e04:
        .space 0x24
