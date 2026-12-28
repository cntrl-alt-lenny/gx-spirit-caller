; gGsServerEmptyString (4 bytes): an empty string, padded to a word: the default
; that GsServerList_AppendString copies when it is given no source. Split from the old
; 32-byte bundle that also held the host name format at gGsServerListHostFormat.
; Kept as assembly because mwcc moves an all-zero object to .bss.

        .data
        .global gGsServerEmptyString
gGsServerEmptyString:
        .word 0x00000000
