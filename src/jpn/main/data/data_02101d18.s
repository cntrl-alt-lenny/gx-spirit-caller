; data_02101d18 (4 bytes): an empty string, padded to a word: the default
; that is copied when no source is given.
; Kept as assembly because mwcc moves an all-zero object to .bss.

        .data
        .global data_02101d18
data_02101d18:
        .word 0x00000000
