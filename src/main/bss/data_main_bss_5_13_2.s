; Cluster A .bss wave 1 — main module residue (after 10-symbol pilot at 0x02102c60).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.
;
; 8 .bss symbols, range 0x021a08bc..0x021a09f4.
; split from the original single-TU cluster to carve out matched symbols (fragment 5 of 5, cm-bss-convert-1).
; split from the original cluster to carve out matched symbols (fragment 1 of 8, cm-bss-convert-2).
; split from the original cluster to carve out matched symbols (fragment 6 of 6, cm-bss-convert-3).
; split from the original cluster to carve out matched symbols (fragment 2 of 2, cm-bss-convert-8).

        .bss

        .global gWcmRssiRingIndex
gWcmRssiRingIndex:
        .space 0x4
        .global gWcmRssiHistory
gWcmRssiHistory:
        .space 0x10
        .global gRootHeapListInitialised
gRootHeapListInitialised:
        .space 0x4
        .global gRootHeapList
gRootHeapList:
        .space 0xc
        .global gGfdTexVramSlotCount
gGfdTexVramSlotCount:
        .space 0x4
        .global gGfdFrmPlttVramState
gGfdFrmPlttVramState:
        .space 0xc
        .global gOamManagerNextId
gOamManagerNextId:
        .space 0x4
        .global gNNS_G2dOamManagerBuffers
gNNS_G2dOamManagerBuffers:
        .space 0x100
