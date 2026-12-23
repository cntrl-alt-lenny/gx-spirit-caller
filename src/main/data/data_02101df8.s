; data_02101df8 (4 bytes): an empty string, padded to a word: the default
; that func_0206b06c copies when it is given no source. Split from the old
; 32-byte bundle that also held the host name format at data_02101dfc.
; Kept as assembly because mwcc moves an all-zero object to .bss.

        .data
        .global data_02101df8
data_02101df8:
        .word 0x00000000
