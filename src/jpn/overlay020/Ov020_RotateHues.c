#include "../game/ov020_core.h"

/* Copies colours and turns the hue of each by an angle. The low half of the last argument is the
 * number of colours, the high half the angle in degrees. */
void Ov020_RotateHues(u16 *src, u16 *dest, u32 countAndAngle) {
    int h, s, v;
    int i;
    int count = (u16)countAndAngle;
    u16 angle = countAndAngle >> 16;

    for (i = 0; i < count; i++) {
        Ov020_Rgb555ToHsv(*src++, &h, &s, &v);
        h = (h + angle) % 360;
        *dest++ = Ov020_HsvToRgb555(h, s, v);
    }
}
