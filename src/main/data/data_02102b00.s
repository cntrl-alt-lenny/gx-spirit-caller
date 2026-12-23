; data_02102b00 (4 bytes): empty UTF-16 string, padded to a word, and
; data_02102b04 (4 bytes): empty byte string, padded to a word. func_020ae474
; (wide printf) prints them for a null %ls and a null %s argument, one
; relocation each. Split from the old 72-byte bundle that also held the
; powers of ten at data_02102b08.
; Kept as assembly because mwcc moves an all-zero object to .bss.

        .data
        .global data_02102b00
data_02102b00:
        .word 0x00000000

        .global data_02102b04
data_02102b04:
        .word 0x00000000
