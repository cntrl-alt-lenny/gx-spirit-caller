#include "../game/ov006_tables.h"

/* info_num, info_num_m and info_num_s with the digits, info_limit, and popup, all in /trunk */

int Ov006_LoadGlyphs(Glyphs *glyphs) {
    int i;

    Fill32(0, &gOv006_Glyphs, sizeof(Glyphs));
    for (i = 0; i < GLYPH_SETS; i++) {
        if (glyphs->files[i] == 0) {
            glyphs->files[i] = File_Load(gOv006_GlyphPaths[i], 4, 0);
        }
    }
    Ov006_SetGlyphColour(glyphs, 15);
    return 1;
}
