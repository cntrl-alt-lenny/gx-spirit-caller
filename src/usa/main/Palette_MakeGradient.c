#include "../game/scene2d.h"

void Palette_MakeGradient(u16 *palette, u16 to, u16 from) {
    int rgb[2][3];
    int mix[3];
    int step;
    int channel;

    rgb[0][0] = from & 0x1f;
    rgb[0][1] = (from & 0x3e0) >> 5;
    rgb[0][2] = (from & 0x7c00) >> 10;
    rgb[1][0] = to & 0x1f;
    rgb[1][1] = (to & 0x3e0) >> 5;
    rgb[1][2] = (to & 0x7c00) >> 10;
    palette[0] = from;
    for (step = 1; step < 15; step++) {
        for (channel = 0; channel < 3; channel++) {
            mix[channel] = ((16 - step) * rgb[0][channel] + step * rgb[1][channel] + 8) / 16;
        }
        palette[step] = mix[0] | (mix[1] << 5) | (mix[2] << 10);
    }
    palette[step] = to;
}
