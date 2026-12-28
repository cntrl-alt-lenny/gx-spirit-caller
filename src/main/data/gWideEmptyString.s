; gWideEmptyString (4 bytes): empty UTF-16 string, padded to a word, and
; gWideFormatNullString (4 bytes): empty byte string, padded to a word. __wpformatter
; (wide printf) prints them for a null %ls and a null %s argument, one
; relocation each. Split from the old 72-byte bundle that also held the
; powers of ten at gDec2NumPowersOfTen.
; Kept as assembly because mwcc moves an all-zero object to .bss.

        .data
        .global gWideEmptyString
gWideEmptyString:
        .word 0x00000000

        .global gWideFormatNullString
gWideFormatNullString:
        .word 0x00000000
