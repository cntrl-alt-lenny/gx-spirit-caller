#include "../game/ov006_core.h"

/* x and y can be any pixel, so the glyph can lie on four tiles. The colour 0 is not drawn, and 15
 * becomes that of Ov006_SetGlyphColour. */
int Ov006_DrawGlyph(Glyphs *glyphs, int set, int glyph, int x, int y) {
    u8 (*from)[4];
    u8 *to;
    int tile;
    int left;
    int top;
    int row;
    int column;

    tile = glyphs->text.width * (y / 8) + x / 8;
    left = x % 8;
    top = y % 8;
    to = (u8 *)glyphs->tiles + tile * TILE_SIZE;
    from = (u8 (*)[4])GraphicsFile_GetBackgroundTiles(glyphs->files[set]) + glyph * 8;
    for (row = 0; row < 8; row++) {
        int toY = top + row;
        int line = toY % 8;

        for (column = 0; column < 8; column++) {
            int toX = left + column;
            u8 *pixels = to + (toY >= 8 ? glyphs->text.width * TILE_SIZE : 0)
                + (toX >= 8 ? TILE_SIZE : 0) + line * 4;
            int offset = toX % 8 / 2;
            u8 value = pixels[offset];      /* two pixels */
            u8 colour;

            if (column % 2 == 0) {
                colour = from[row][column / 2] & 0xf;
            } else {
                colour = (from[row][column / 2] & 0xf0) >> 4;
            }
            if (colour != 0) {
                if (colour == 15) {
                    colour = glyphs->colour;
                }
                if (toX % 2 == 0) {
                    value &= 0xf0;
                    value |= colour;
                } else {
                    value &= 0x0f;
                    value |= colour << 4;
                }
                MI_CpuCopyBytes(&value, pixels + offset, 1);
            }
        }
    }
    return 1;
}
