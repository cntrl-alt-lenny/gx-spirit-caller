; gDwcOnlineEmptyStatusText (4 bytes): an empty string, padded to a word. Referenced on
; its own by 0x02046084, 0x02046c5c and 0x02046e7c (relocs.txt). Split from
; the old 12-byte bundle that also held the "GPCM" tag at gDwcBuddyMessageTag.
; Kept as assembly because mwcc moves an all-zero object to .bss.

        .data
        .global gDwcOnlineEmptyStatusText
gDwcOnlineEmptyStatusText:
        .word 0x00000000
