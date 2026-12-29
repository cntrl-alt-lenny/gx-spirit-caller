#include "../game/ov002_list_view.h"

/* Copy two pixels at a time into 8 by 8 tiles, starting four rows down. */
void Ov002_CopyListGlyphTiles(unsigned char *dst, int x, int width, unsigned char *src) {
    int y;
    unsigned char *tileRow;
    int column, offset;
    unsigned short *sourcePair;

    for (y = 0, offset = 0; y < 8; y++, offset += 8) {
        tileRow = dst + (((y + 4) >> 3) << 8) + (((y + 4) & 7) << 3);
        column = 0;
        if (width > 0) {
            sourcePair = (unsigned short *)(src + offset);
            do {
                *(unsigned short *)(tileRow + (((x + column) >> 3) << 6) + ((x + column) & 7)) =
                        *sourcePair++;
                column += 2;
            } while (column < width);
        }
    }
}
