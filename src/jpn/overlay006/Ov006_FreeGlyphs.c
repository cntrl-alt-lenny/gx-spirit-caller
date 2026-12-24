#include "../game/ov006_core.h"

int Ov006_FreeGlyphs(Glyphs *glyphs) {
    int i;

    for (i = 0; i < GLYPH_SETS; i++) {
        if (glyphs->files[i] != 0) {
            Task_Invoke(glyphs->files[i]);
            glyphs->files[i] = 0;
        }
    }
    return 1;
}
