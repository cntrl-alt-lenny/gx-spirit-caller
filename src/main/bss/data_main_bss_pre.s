        .bss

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

        .global gOwnGlyphSheets16
gOwnGlyphSheets16:
        .space 0x8

        .global gTextSettings_Glyphs
gTextSettings_Glyphs:
        .space 0xd94

        .global data_02103ae0
data_02103ae0:
        .space 0x18

        .global data_02103af8
data_02103af8:
        .space 0x254

        .global gTextCachedGlyphSizes
gTextCachedGlyphSizes:
        .space 0x20
