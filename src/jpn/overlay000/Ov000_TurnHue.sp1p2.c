/* One frame of an effect: the picture behind goes through all hues, by 5 degrees a frame. */
#include "../game/ov000_story.h"

void Ov000_TurnHue(void) {
    Background *background = &gOv000_Story_Background;
    u16 *src, *dest;
    int r, g, b, h, s, v;
    int i, hue;

    if (!gOv000_Story.background.backFile) {
        return;
    }
    src = background->backColours;
    dest = FILE_COLOURS(background->backFile);
    hue = background->phase;
    for (i = 0; i < 256; i++) {
        SplitColour(*src, &r, &g, &b);
        Ov000_RgbToHsv(ExpandColour(r), ExpandColour(g), ExpandColour(b), &h, &s, &v);
        h += hue;
        if (h > FX(360)) {
            h -= FX(360);
        }
        Ov000_HsvToRgb(&r, &g, &b, h, s, v);
        *dest = JOIN_COLOUR(r, g, b);
        src++;
        dest++;
    }
    background->backColoursWaiting = 1;
    hue += FX(5);
    if (hue > FX(360)) {
        hue -= FX(360);
    }
    background->phase = hue;
}
