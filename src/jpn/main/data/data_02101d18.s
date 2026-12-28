; gGsServerEmptyString (4 bytes): an empty string, padded to a word: the default
; that is copied when no source is given.
; Kept as assembly because mwcc moves an all-zero object to .bss.

        .data
        .global gGsServerEmptyString
gGsServerEmptyString:
        .word 0x00000000
