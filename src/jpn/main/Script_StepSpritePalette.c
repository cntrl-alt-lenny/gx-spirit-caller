#include "../game/script_objects.h"

extern void *Memory_AllocForGroup(int size, int alignment, int group);
extern void Memory_FreeBlock(void *block);
extern int Script_UploadSpritePalette(ScriptSprite *sprite, void *buffer, int dest, int size);

int Script_StepSpritePalette(ScriptSprite *sprite) {
    long i;
    int n, dest, size;
    u16 *out;
    int scale, green, blue, half, amount;
    long bias, remain, phase;

    if (sprite->isStill) {
        dest = sprite->still.data.paletteOffset;
        n = sprite->still.data.colourMode == 1 ? 0x100 : 0x10;
    } else {
        dest = sprite->animated.data.paletteOffset;
        n = sprite->animated.data.colourMode == 1 ? 0x100 : 0x10;
    }
    size = n * 2;
    out = Memory_AllocForGroup(size, 4, 0);
    i = 0;
    half = sprite->fadeDuration / 2;
    phase = sprite->fadeStep;
    if (phase > half) {
        phase = sprite->fadeDuration - phase;
    }
    amount = sprite->fadeAmount;
    if (amount < 0) {
        amount = -amount;
    }
    scale = 16 - amount;
    if (n > 0) {
        do {
            int red, r, g, b;
            int color = sprite->paletteBuffer[i];

            bias = amount * 31;
            remain = half - phase;
            red = color & 31;
            green = (color >> 5) & 31;
            blue = (color >> 10) & 31;
            if (sprite->fadeAmount >= 0) {
                r = (red * scale + bias) / 16;
                g = (green * scale + bias) / 16;
                b = (blue * scale + bias) / 16;
            } else {
                r = red * scale / 16;
                g = green * scale / 16;
                b = blue * scale / 16;
            }
            red = (r * phase + red * remain) / half;
            blue = (b * phase + blue * remain) / half;
            green = (g * phase + green * remain) / half;
            out[i] = (red & 31) | ((u16)((blue & 31) << 10) | ((green & 31) << 5));
            i++;
        } while (i < n);
    }
    Script_UploadSpritePalette(sprite, out, dest, size);
    Memory_FreeBlock(out);
    sprite->fadeStep++;
    if (sprite->fadeStep >= sprite->fadeDuration) {
        sprite->fadeStep = 0;
    }
    return 1;
}
