#include "../game/ov000_story.h"

void Ov000_RgbToHsv(int r, int g, int b, int *h, volatile int *s, int *v) {
    int max, min, delta;

    max = r >= g ? r : g;
    if (b > max) {
        max = b;
    }
    min = r <= g ? r : g;
    if (b < min) {
        min = b;
    }
    *v = max / 255;
    delta = max - min;
    *s = max == 0 ? 0 : Fx_Divide(delta, max);
    if (*s == 0) {
        *s = 0;
        *h = 0;
    }
    if (r == max) {
        if (delta == 0) {
            *h = 0;
        } else {
            *h = Fx_Divide(g - b, delta);
        }
    } else if (g == max) {
        if (delta == 0) {
            *h = FX(2);
        } else {
            *h = Fx_Divide(b - r, delta) + FX(2);
        }
    } else if (b == max) {
        if (delta == 0) {
            *h = FX(4);
        } else {
            *h = Fx_Divide(r - g, delta) + FX(4);
        }
    }
    *h *= 60;
    if (*h < 0) {
        *h += FX(360);
    }
}
