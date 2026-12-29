#include "../game/object_model.h"
#include "../game/object3d.h"
#include <nitro/mi.h>

/* Makes the colours of a palette brighter (up to 16: white) or darker (down to -16: black); 0 brings
 * the original ones back. Use it on one palette of an object only: the first call keeps a copy of
 * that palette and its index, and until Object3d_DiscardPaletteBackup later calls fill palette
 * `index` from that copy and only the first is uploaded. Objects with a parent use the palettes of
 * the parent, for them it returns 0. */
int Object3d_AdjustPaletteBrightness(Object3d *object, int index, int amount) {
    ModelPalette *palette;
    int magnitude;
    u16 *dest;
    int scale;
    unsigned int i;
    long offset;
    int bias;
    int red, green, blue;
    int newRed, newGreen, newBlue;

    if (object->parent != 0) {
        return 0;
    }
    palette = &object->model.palettes[index];
    if (object->paletteBackup == 0) {
        object->paletteBackup = Memory_AllocForGroup(palette->size, 4, 0);
        Copy32(palette->colours, object->paletteBackup, palette->size);
        object->adjustedPalette = index;
    }
    if (amount == 0) {
        Copy32(object->paletteBackup, palette->colours, palette->size);
    } else {
        magnitude = amount >= 0 ? amount : -amount;
        scale = 16 - magnitude;
        i = 0;
        if (palette->size / 2 != 0) {
            /* Byte offsets: with an index for both tables the code does not match. */
            offset = 0;
            bias = magnitude * 31;
            do {
                u16 colour = *(u16 *)((char *)object->paletteBackup + offset);

                dest = palette->colours;
                red = colour & 31;
                green = (colour >> 5) & 31;
                blue = (colour >> 10) & 31;
                if (amount > 0) {
                    newRed = (red * scale + bias) / 16;
                    newGreen = (green * scale + bias) / 16;
                    newBlue = (blue * scale + bias) / 16;
                } else {
                    newRed = (red * scale) / 16;
                    newGreen = (green * scale) / 16;
                    newBlue = (blue * scale) / 16;
                }
                *(u16 *)((char *)dest + offset) = newRed | (newGreen << 5) | (newBlue << 10);
                i++;
                offset += 2;
            } while (i < palette->size / 2);
        }
    }
    object->paletteAdjusted = 1;
    return 1;
}
