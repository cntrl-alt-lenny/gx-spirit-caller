; Cluster A wave 4 — overlay 010 (brief 139).
; mwasmarm syntax + dsd LCF auto-routing.
; 4 .bss symbols, range 0x021b8c20..0x021b8d08.
; split from the original cluster to carve out matched symbols (fragment 1 of 3, cm-bss-convert-3).

        .bss

        .global data_ov010_021b8c20
data_ov010_021b8c20:
        .space 0xc
        .global data_ov010_021b8c2c
data_ov010_021b8c2c:
        .space 0xa4
        .global data_ov010_021b8cd0
data_ov010_021b8cd0:
        .space 0x14
        .global data_ov010_021b8ce4
data_ov010_021b8ce4:
        .space 0x24
