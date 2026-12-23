; Two empty strings, each padded to a word, that func_020a8d50 prints in
; place of a null pointer: data_02102a98 is the wide one ("%ls", relocs.txt
; from:0x020a956c) and data_02102a9c the plain one ("%s", from:0x020a9570).
; Split from the old 12-byte bundle that also held "nan" at data_02102a94.
; Kept as assembly because mwcc moves an all-zero object to .bss.

        .data
        .global data_02102a98
data_02102a98:
        .word 0x00000000

        .global data_02102a9c
data_02102a9c:
        .word 0x00000000
