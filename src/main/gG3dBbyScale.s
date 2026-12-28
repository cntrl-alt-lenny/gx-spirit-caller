; gG3dBbyScale (12 bytes, 4-aligned): fx32 x, y, z -- write-only runtime
; scratch, the twin of gG3dBillboardScale for mirror handler NNSi_G3dFuncSbc_BBY
; (dispatch table gG3dSbcCommandFuncs slot 8): the per-axis scale magnitude
; vector (GX FIFO MTX_SCALE args).
; See docs/research/data/cm-restock-carve-2-2026-08-08.md for the full
; consumer/relocation writeup (relocs.txt from:0x02083a80).
;
; Hand-written .s, not .c: see gG3dBillboardPosition.s's header comment --
; mwcc folds an all-zero-initialized global into .bss regardless of
; delinks.txt's .data intent; mwasmarm's `.byte` has no such fold.

        .section .data

        .global gG3dBbyScale
gG3dBbyScale:
        .byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
