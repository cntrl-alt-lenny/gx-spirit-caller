#include "ov008_core.h"
extern void Ov008_DrawPackCursor(int, int);
void Ov008_DrawListCursor(int a0) {
    unsigned v = *(unsigned short *)(data_ov008_021b2b60 + 90);
    int r;
    if (v > 6) v = 6;
    r = 240 / (int)(v << 1);
    Ov008_DrawPackCursor(a0 * (r << 1) + r - 10, 34);
}
