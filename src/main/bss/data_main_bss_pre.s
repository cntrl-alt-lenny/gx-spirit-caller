; Cluster A .bss wave 1 — pre-cluster (0x02102c60..0x02102d44, 10 symbols).
; Per brief 116. mwasmarm syntax + dsd LCF auto-routing.

        .bss

        .global gSceneCallback
gSceneCallback:
        .space 0x4

        .global gRandom
gRandom:
        .space 0x18

        .global gTextSettings
gTextSettings:
        .space 0x14

        .global gTextState
gTextState:
        .space 0x34

        .global gTextCachedGlyphCodes
gTextCachedGlyphCodes:
        .space 0x40

        .global gTextFontSheets
gTextFontSheets:
        .space 0x4

        .global gTextFullWidthFontSheets
gTextFullWidthFontSheets:
        .space 0x24

        .global gTextGlyphSheets8
gTextGlyphSheets8:
        .space 0x8

        .global gTextOwnGlyphs10
gTextOwnGlyphs10:
        .space 0x8

        .global gOwnGlyphSheets12
gOwnGlyphSheets12:
        .space 0x8
