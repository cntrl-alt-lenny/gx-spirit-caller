#include "../game/script_objects.h"

extern int Script_UploadBackgroundPalette(ScriptBackground *background, void *colours, int offset,
    int size);

/* Repeat a pulse from the original colours towards white (positive) or black (negative) and back. */
int Script_StepBackgroundPalette(ScriptBackground *background) {
    int destination, size;
    unsigned short *out;
    long i;
    int half, amount, scale;
    int rr, gg, bb;
    int count;
    int g, b;
    int bright, other;
    int step;

    if (background->hasData) {
        destination = background->data.paletteOffset;
        if (background->data.colourMode == 1) {
            count = 0x100;
        } else {
            count = 0x10;
        }
    } else {
        destination = 0;
        count = 0x100;
    }
    size = count * sizeof(*out);
    out = Memory_AllocForGroup(size, 4, 0);
    i = 0;
    half = background->fadeDuration / 2;
    step = background->fadeStep;
    if (step > half) {
        step = background->fadeDuration - step;
    }
    amount = background->fadeAmount;
    if (amount < 0) {
        amount = -amount;
    }
    scale = 0x10 - amount;
    if (count > 0) {
        bright = amount * 31;
        other = half - step;
        do {
            int colour = background->paletteBuffer[i];
            int r = colour & 0x1f;

            g = (colour >> 5) & 0x1f;
            b = (colour >> 10) & 0x1f;
            if (background->fadeAmount >= 0) {
                rr = (r * scale + bright) / 16;
                gg = (g * scale + bright) / 16;
                bb = (b * scale + bright) / 16;
            } else {
                rr = r * scale / 16;
                gg = g * scale / 16;
                bb = b * scale / 16;
            }
            r = (rr * step + r * other) / half;
            b = (bb * step + b * other) / half;
            g = (gg * step + g * other) / half;
            out[i] = (r & 31) | ((unsigned short)((b & 31) << 10) | ((g & 31) << 5));
            i++;
        } while (i < count);
    }
    Script_UploadBackgroundPalette(background, out, destination, size);
    Memory_FreeBlock(out);
    background->fadeStep++;
    if (background->fadeStep >= background->fadeDuration) {
        background->fadeStep = 0;
    }
    return 1;
}
