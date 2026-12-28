#include "../game/ov010_core.h"

struct GraphicsFile;
extern void *GraphicsFile_FindBlock(struct GraphicsFile *file, u32 tag);         /* finds a block of a file */
struct GraphicsFile;
extern unsigned short *GraphicsFile_GetPalette(struct GraphicsFile *file);                  /* the colours of its block 'PALT' */

#define BLOCKS 32                   /* 128 pixels, across and down */
#define OPAQUE 0x8000
#define RED(colour) ((colour) & 31)
#define GREEN(colour) (((colour) >> 5) & 31)
#define BLUE(colour) (((colour) >> 10) & 31)

/* Unpacks a picture of 128 by 128 pixels into a bitmap with a colour in each pixel. The file has
 * it as the hardware's compressed texture: blocks of 4 by 4 pixels with two bits for each pixel,
 * then for each block the place of its colours and two flags. With the top one the block has four
 * colours, or, with the other one too, two colours and two mixed ones. Without it number 3 is
 * transparent, and the other flag makes number 2 the middle of the first two. */
void Ov010_UnpackCardPicture(int dest, void *file) {
    u32 *block;
    u16 *info;
    u16 *palette;
    u16 *rows[4];
    int i, x, y, column, row;
    u32 bits;
    u16 *colours;
    int opaque, mixed, number;
    int r, g, b;
    int r0, g0, b0, r1, g1, b1;

    block = (u32 *)(GraphicsFile_FindBlock(file, 'IMGE') + 0x14);
    palette = GraphicsFile_GetPalette(file);
    info = (u16 *)((char *)block + BLOCKS * BLOCKS * 4);
    for (i = 0; i < 4; i++) {
        rows[i] = (u16 *)dest + i * 128;
    }
    for (y = 0; y < BLOCKS; y++) {
        for (x = 0; x < BLOCKS; x++) {
            bits = *block;
            colours = palette + ((*info & 0x3fff) * 2);
            opaque = (*info & 0x8000) ? 1 : 0;
            mixed = (*info & 0x4000) ? 1 : 0;
            for (row = 0; row < 4; row++) {
                for (column = 0; column < 4; column++) {
                    number = bits & 3;
                    bits >>= 2;
                    if (opaque == 1) {
                        if (number >= 2 && mixed == 1) {
                            r0 = RED(colours[0]);
                            g0 = GREEN(colours[0]);
                            b0 = BLUE(colours[0]);
                            r1 = RED(colours[1]);
                            g1 = GREEN(colours[1]);
                            b1 = BLUE(colours[1]);
                            switch (number) {
                            case 2:
                                r = ((r0 * 5 + r1 * 3) >> 3) & 31;
                                g = ((g0 * 5 + g1 * 3) >> 3) & 31;
                                b = ((b0 * 5 + b1 * 3) >> 3) & 31;
                                break;
                            case 3:
                                /* 3 and 4 parts of 8, where the hardware takes 3 and 5 */
                                r = ((r0 * 3 + r1 * 4) >> 3) & 31;
                                g = ((g0 * 3 + g1 * 4) >> 3) & 31;
                                b = ((b0 * 3 + b1 * 4) >> 3) & 31;
                                break;
                            }
                            *rows[row] = r | (g << 5) | (b << 10) | OPAQUE;
                        } else {
                            *rows[row] = colours[number] | OPAQUE;
                        }
                    } else {
                        switch (number) {
                        case 3:
                            *rows[row] = 0;
                            break;
                        case 2:
                            if (mixed == 1) {
                                *rows[row] = ((RED(colours[0]) + RED(colours[1])) >> 1)
                                    | (((GREEN(colours[0]) + GREEN(colours[1])) >> 1) << 5)
                                    | (((BLUE(colours[0]) + BLUE(colours[1])) >> 1) << 10)
                                    | OPAQUE;
                            } else {
                                *rows[row] = colours[number] | OPAQUE;
                            }
                            break;
                        default:
                            *rows[row] = colours[number] | OPAQUE;
                            break;
                        }
                    }
                    rows[row]++;
                }
            }
            block++;
            info++;
        }
        for (i = 0; i < 4; i++) {
            rows[i] += 128 * 3;
        }
    }
}
