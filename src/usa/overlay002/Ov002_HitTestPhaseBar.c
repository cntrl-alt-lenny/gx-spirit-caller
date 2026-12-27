#include "../game/ov002_buttons.h"

extern int gSave[];
extern const int data_ov002_022ca400[];

int Ov002_HitTestPhaseBar(Ov002PhaseBar *unused, int x, int y, int phaseMask) {
    int field = (unsigned)(*(int *)((char *)gSave + 4) << 0x1b) >> 0x1e;
    int half = field / 2;
    int base = (half != 0) ? 0 : 0x10;

    if ((field % 2) != 0) {
        if (x <= 0xe8) {
            return -1;
        }
    } else {
        if (x >= 0x18) {
            return -1;
        }
    }
    {
        int i;
        for (i = 0; i < 6; i++) {
            if (phaseMask & (1 << i)) {
                if (y >= base && y < base + 0x14) {
                    return i;
                }
            }
            base += data_ov002_022ca400[i];
        }
    }
    return -1;
}
