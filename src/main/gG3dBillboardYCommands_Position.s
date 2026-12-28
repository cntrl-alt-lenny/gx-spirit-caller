; gG3dBillboardYCommands_Position (12 bytes, 4-aligned): fx32 x, y, z -- write-only runtime
; scratch, the twin of gG3dBillboardPosition for mirror handler NNSi_G3dFuncSbc_BBY
; (dispatch table gG3dSbcCommandFuncs slot 8): translation (row 3) of an
; on-stack 4-row matrix ahead of a GX FIFO MTX_MULT_4x3 command.
; See docs/research/data/cm-restock-carve-2-2026-08-08.md for the full
; consumer/relocation writeup (relocs.txt from:0x02083a7c).
;
; Hand-written .s, not .c: see gG3dBillboardPosition.s's header comment --
; mwcc folds an all-zero-initialized global into .bss regardless of
; delinks.txt's .data intent; mwasmarm's `.byte` has no such fold.

        .section .data

        .global gG3dBillboardYCommands_Position
gG3dBillboardYCommands_Position:
        .byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
