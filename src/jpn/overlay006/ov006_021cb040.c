#include "../game/ov006_core.h"

int Ov006_SetGlyphColour(Glyphs *glyphs, int colour) {
    glyphs->colour = colour;
    return 1;
}
