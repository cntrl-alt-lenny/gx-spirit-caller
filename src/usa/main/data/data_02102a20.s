; data_02102a20 (4 bytes): empty UTF-16 string, padded to a word, and
; data_02102a24 (4 bytes): empty byte string, padded to a word. The wide
; printf (__wpformatter) prints them for a null %ls and a null %s argument,
; one relocation each.
; Kept as assembly because mwcc moves an all-zero object to .bss.

        .data
        .global data_02102a20
data_02102a20:
        .word 0x00000000

        .global data_02102a24
data_02102a24:
        .word 0x00000000
