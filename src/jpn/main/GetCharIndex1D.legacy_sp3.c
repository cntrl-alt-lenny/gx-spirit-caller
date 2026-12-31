#include "../game/display_tables.h"
#include "../game/font_drawing.h"
#include "game/object_size.h"

/* The index of the character at (x, y) in a canvas that is built from the largest objects that fit:
 * skip whole areas of objects until (x, y) lies inside one, then count inside that object.
 * The clz instruction comes from an inline helper, because the compiler never makes it from C. */
int GetCharIndex1D(int x, int y, int width, int height, int xShift, int yShift) {
    int index = 0;

    for (;;) {
        u32 xMask = 0xffffffff << xShift;
        u32 yMask = 0xffffffff << yShift;
        u32 fullWidth = width & xMask;
        u32 fullHeight = height & yMask;

        if (fullHeight <= y) {
            index += width * fullHeight;
            if (fullWidth > x) {
                width = fullWidth;
                y -= fullHeight;
                height -= fullHeight;
            } else {
                height -= fullHeight;
                index += fullWidth * height;
                x -= fullWidth;
                y -= fullHeight;
                width -= fullWidth;
            }
        } else {
            u32 yInside = ~yMask;

            if (fullWidth <= x) {
                index += fullWidth * fullHeight;
                height = fullHeight;
                x -= fullWidth;
                width -= fullWidth;
            } else {
                u32 xInside = ~xMask;

                index += fullWidth * (y & yMask);
                index += (x & xMask) << yShift;
                index += (y & yInside) << xShift;
                index += x & xInside;
                return index;
            }
        }
        {
            int w = GetObjSizeIndex(width);
            int h = GetObjSizeIndex(height);
            const unsigned char *shift = gObjMaxSizeShifts[h][w];

            xShift = shift[0];
            yShift = shift[1];
        }
    }
}
