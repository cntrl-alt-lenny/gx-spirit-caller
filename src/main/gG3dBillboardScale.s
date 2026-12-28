; gG3dBillboardScale (12 bytes, 4-aligned): fx32 x, y, z -- write-only runtime
; scratch, the per-axis scale magnitude vector for NNSi_G3dFuncSbc_BB's
; (dispatch table gG3dSbcCommandFuncs slot 7) matrix decomposition; bytes
; 0x30-0x3b of the contiguous 60-byte GX param region documented in
; gG3dBillboardPosition.s (holds the GX FIFO MTX_SCALE args).
; See docs/research/data/cm-restock-carve-2-2026-08-08.md for the full
; consumer/relocation writeup (relocs.txt from:0x02083db0).
;
; Hand-written .s, not .c: see gG3dBillboardPosition.s's header comment --
; mwcc folds an all-zero-initialized global into .bss regardless of
; delinks.txt's .data intent; mwasmarm's `.byte` has no such fold.

        .section .data

        .global gG3dBillboardScale
gG3dBillboardScale:
        .byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
