/* Shifts one component of all colours of the picture. The amount goes to and fro between two
 * values: `phase` is the place in the swing, 0 to FX(255). For the picture behind (`front` 0) it
 * does nothing: it returns when that is loaded, probably a mistake of the original. */
#include "../game/ov000_story.h"

void Ov000_ShiftColours(int front, int component, int from, int to, int phase) {
    Background *background = &gOv000_Story_Background;
    u16 *src, *dest;
    int r, g, b, h, s, v;
    int i, offset, middle, half, angle, sine;

    if (front) {
        if (!background->frontLoaded) {
            return;
        }
    } else {
        if (!background->backColours || background->backFile) {
            return;
        }
    }
    src = front ? gOv000_BackgroundColours : background->backColours;
    dest = front ? gOv000_ShiftedColours : FILE_COLOURS(background->backFile);
    angle = (phase >> 12) * 65535 / 255;
    half = (to - from) >> 1;
    middle = from + half;
    sine = SINE(angle);
    if (half < 0) {
        half = -half;
    }
    offset = middle + FX_MUL(half, sine);
    for (i = 0; i < 256; i++) {
        SplitColour(*src, &r, &g, &b);
        Ov000_RgbToHsv(ExpandColour(r), ExpandColour(g), ExpandColour(b), &h, &s, &v);
        switch (component) {
        case SHIFT_HUE:
            h += offset;
            if (h > FX(360)) {
                h -= FX(360);
            }
            break;
        case SHIFT_SATURATION:
            s += offset;
            if (s > FX(1)) {
                s -= FX(1);
            }
            break;
        case SHIFT_VALUE:
            v += offset;
            if (v > FX(1)) {
                v = FX(1);
            } else if (v < 0) {
                v = 0;
            }
            break;
        }
        Ov000_HsvToRgb(&r, &g, &b, h, s, v);
        *dest = JOIN_COLOUR(r, g, b);
        src++;
        dest++;
    }
    if (front) {
        background->frontColoursWaiting = 1;
    } else {
        background->backColoursWaiting = 1;
    }
}
