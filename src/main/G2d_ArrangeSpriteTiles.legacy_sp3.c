#include "game/display_tables.h"
#include "game/object_size.h"

typedef unsigned int u32;
typedef unsigned short u16;

/* One entry of object memory; the last half word belongs to the affine parameters. */
typedef struct {
    u32 attr01;
    u16 attr2;
    u16 affine;
} ObjectEntry;

extern int OBJSizeToShape(const unsigned char *p);

/* Covers an area of width x height characters with objects of the largest size that fits, then the
 * strip on the right, the strip below and the corner with calls of itself. Returns the number of
 * objects written. `boundary` is the logarithm of the characters per step of the tile number.
 * The clz instruction comes from an inline helper, because the compiler never makes it from C. */
int G2d_ArrangeSpriteTiles(ObjectEntry *oam, int width, int height, int x, int y, int is256Color,
                           int tile, int boundary) {
    int w = GetObjSizeIndex(width);
    int h = GetObjSizeIndex(height);
    const unsigned char *shift = gObjMaxSizeShifts[h][w];
    int xShift = shift[0];
    int yShift = shift[1];
    u32 fullWidth = width & (0xffffffff << xShift);
    u32 fullHeight = height & (0xffffffff << yShift);
    int size = is256Color == 0 ? 1 : 2;
    int count = 0;
    int shapeBits = OBJSizeToShape(shift);
    int columns = width >> xShift;
    int rows = height >> yShift;
    int step = ((size << xShift) << yShift) >> boundary;
    int row, column;

    for (row = 0; row < rows; row++) {
        int top = y + ((row << yShift) << 3);

        for (column = 0; column < columns; column++) {
            int left = x + ((column << xShift) << 3);

            oam->attr01 = (oam->attr01 & 0xfe00ff00) | (top & 0xff) | ((left & 0x1ff) << 16);
            oam->attr01 = (oam->attr01 & 0x3fff3fff) | shapeBits;
            oam->attr2 = (oam->attr2 & ~0x3ff) | tile;
            tile += step;
            oam->attr01 = (oam->attr01 & ~0x2000) | (is256Color << 13);
            oam++;
        }
    }
    count += columns * rows;

    if (fullWidth < (u32)width) {
        int restWidth = width - fullWidth;
        int right = x + (fullWidth << 3);
        int written = G2d_ArrangeSpriteTiles(oam, restWidth, fullHeight, right, y, is256Color, tile,
                                             boundary);

        oam += written;
        tile += (u32)(size * restWidth * fullHeight) >> boundary;
        count += written;
    }
    if (fullHeight < (u32)height) {
        int restHeight = height - fullHeight;
        int below = y + (fullHeight << 3);
        int written = G2d_ArrangeSpriteTiles(oam, fullWidth, restHeight, x, below, is256Color, tile,
                                             boundary);

        oam += written;
        tile += (u32)(size * fullWidth * restHeight) >> boundary;
        count += written;
    }
    if (fullWidth < (u32)width && fullHeight < (u32)height) {
        int restWidth = width - fullWidth;
        int restHeight = height - fullHeight;
        int right = x + (fullWidth << 3);
        int below = y + (fullHeight << 3);

        count += G2d_ArrangeSpriteTiles(oam, restWidth, restHeight, right, below, is256Color, tile,
                                        boundary);
    }
    return count;
}
