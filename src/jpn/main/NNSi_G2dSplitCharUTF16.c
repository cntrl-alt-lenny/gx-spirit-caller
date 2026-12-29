#include "../game/font_drawing.h"

unsigned short NNSi_G2dSplitCharUTF16(const char **pp) {
    const unsigned short *p = (const unsigned short *)*pp;
    unsigned short v = *p++;
    *pp = (const char *)p;
    return v;
}
