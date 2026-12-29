#include "../game/text.h"

void Text_DrawGlyph8bpp(TextState *text, int code, char *tiles, int x, int y, int size) {
    if (gTextSettings.halfWidth != 0) {
        Text_DrawHalfWidthGlyph8bpp(text, code, tiles, x, y, size);
        return;
    }
    Text_DrawMixedGlyph8bpp(text, code, tiles, x, y, size);
}
