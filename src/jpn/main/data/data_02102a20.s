; gWideEmptyString (4 bytes): empty UTF-16 string, padded to a word, and
; gWideFormatNullString (4 bytes): empty byte string, padded to a word. The wide
; printf (__wpformatter) prints them for a null %ls and a null %s argument,
; one relocation each.
; Kept as assembly because mwcc moves an all-zero object to .bss.

        .data
        .global gWideEmptyString
gWideEmptyString:
        .word 0x00000000

        .global gWideFormatNullString
gWideFormatNullString:
        .word 0x00000000
