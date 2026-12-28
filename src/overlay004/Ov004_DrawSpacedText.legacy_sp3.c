#include "ov004_wifi.h"

extern u16 NNS_G2dFontFindGlyphIndex(G2dFont *font, u32 key);
extern signed char *NNS_G2dFontGetCharWidthsFromIndex(G2dFont *font, u32 key);

static inline const s8 *GetWidths(Font *font, u16 character) {
    u16 index = NNS_G2dFontFindGlyphIndex(font, character);

    if (index == 0xffff) {
        index = font->info->fallback;
    }
    return NNS_G2dFontGetCharWidthsFromIndex(font, index);
}

/* Draws each character in the middle of a column `pitch` pixels wide. */
void Ov004_DrawSpacedText(UiCanvas *canvas, int x, int y, int color, int pitch, const u16 *text,
                          int fontIndex) {
    while (*text != 0) {
        Font *font = &gOv004_Text->fonts[fontIndex];
        const s8 *widths = GetWidths(font, *text);
        int width = font->oldFormat ? widths[0] + (u8)widths[1] : widths[2];

        Ov004_DrawCharacter(&canvas->canvas, x + ((pitch - width) >> 1), y, color, *text,
                            fontIndex);
        x += pitch;
        text++;
    }
}
