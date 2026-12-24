#include "../game/ov006_core.h"

#define COPY_WORD(n) (((u32 *)&glyphs->text)[n] = ((u32 *)text)[n])

/* tiles are those of the area that text describes. */
int Ov006_SetGlyphTarget(Glyphs *glyphs, TextState *text, char *tiles) {
    /* As an assignment it is one copy of all 52 bytes. */
    COPY_WORD(0);
    COPY_WORD(1);
    COPY_WORD(2);
    COPY_WORD(3);
    COPY_WORD(4);
    COPY_WORD(5);
    COPY_WORD(6);
    COPY_WORD(7);
    COPY_WORD(8);
    COPY_WORD(9);
    COPY_WORD(10);
    COPY_WORD(11);
    COPY_WORD(12);
    glyphs->tiles = tiles;
    return 1;
}
