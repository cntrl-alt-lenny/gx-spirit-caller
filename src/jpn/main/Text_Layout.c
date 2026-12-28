#include "../game/text.h"

/* Half-width and Japanese line layout, respectively. */
extern void Text_LayoutSingleByte(TextState *ctx, const char *text, char *tiles, int x, int y, int size,
    DrawGlyph draw);
extern void Text_LayoutMixedWidth(TextState *ctx, const char *text, char *tiles, int baseX, int y,
        int size,
    DrawGlyph draw);

void Text_Layout(TextState *text, const char *string, char *tiles, int x, int y, int size,
    DrawGlyph draw) {
    if (gTextSettings.halfWidth != 0) {
        Text_LayoutSingleByte(text, string, tiles, x, y, size, draw);
    } else {
        Text_LayoutMixedWidth(text, string, tiles, x, y, size, draw);
    }
}
