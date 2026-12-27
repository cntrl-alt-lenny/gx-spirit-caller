#include "../game/text.h"

/* Advance the cursor without writing any tiles. */
void Text_Measure(TextState *text, char *string, int x, int y, int size) {
    Text_Layout(text, string, 0, x, y, size, (DrawGlyph)Text_SkipGlyph);
}
