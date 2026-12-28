; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 7 .bss symbols, range 0x021a18b4..0x021a1974.
; split from the original single-TU cluster to carve out matched symbols (fragment 5 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 4 of 8, cm-bss-convert-2).

        .bss

        .global gG2dCellTransferStates
gG2dCellTransferStates:
        .space 0x4
        .global gG3dGlobal
gG3dGlobal:
        .space 0x8
        .global gG3dGlobal_ProjectionMatrix
gG3dGlobal_ProjectionMatrix:
        .space 0x44
        .global gNNS_G3dGlb_CameraMtx
gNNS_G3dGlb_CameraMtx:
        .space 0x9
        .global data_021a190d
data_021a190d:
        .space 0x2b
        .global gG3dGlobal_LightVectors
gG3dGlobal_LightVectors:
        .space 0x28
        .global gG3dGlobal_LightColors
gG3dGlobal_LightColors:
        .space 0x14
