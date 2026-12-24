#include "ov004_wifi.h"

typedef struct {
    u16 unk00;
    u16 defaultIndex;
} FontInfo;

typedef struct {
    s8 left;
    u8 width;
    s8 advance;
} CharWidths;

extern u16 NNS_G2dFontFindGlyphIndex(Font *font, u32 key);
extern void *NNS_G2dFontGetCharWidthsFromIndex(Font *font, u32 index);

static inline CharWidths *GetWidths(Font *font, u16 character) {
    u16 index = NNS_G2dFontFindGlyphIndex(font, character);

    if (index == 0xffff) {
        index = ((FontInfo *)font->resource)->defaultIndex;
    }
    return NNS_G2dFontGetCharWidthsFromIndex(font, index);
}

/* Draws each character in the middle of a column `pitch` pixels wide. */
void Ov004_DrawSpacedText(UiCanvas *canvas, int x, int y, int color, int pitch, const u16 *text,
                          int fontIndex) {
    while (*text != 0) {
        Font *font = &gOv004_Text->fonts[fontIndex];
        CharWidths *widths = GetWidths(font, *text);
        int width = font->unk_08 ? widths->left + widths->width : widths->advance;

        Ov004_DrawCharacter(&canvas->canvas, x + ((pitch - width) >> 1), y, color, *text,
                            fontIndex);
        x += pitch;
        text++;
    }
}
