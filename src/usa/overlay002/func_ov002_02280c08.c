#include "../game/ov002_duel.h"

extern void func_ov002_0227adf0(int a, int b, int *out);
extern void func_ov002_0227ae40(int a, int b, int *out);

int func_ov002_02280c08(int a, int b, int c, int d, int e) {
    int buf[11];
    int i;
    int bestv = 99999;
    Ov002Slot *row = data_ov002_022cf08c.players[b & 1].slots;
    int v;
    int best = -1;
    for (i = 0; i < 5; i++, row++) {
        if (i != c && row->card.id != 0) {
        v = 0;
        if (a == b) {
            func_ov002_0227adf0(b, i, buf);
        } else {
            func_ov002_0227ae40(b, i, buf);
        }
        if (d) {
            v = buf[5];
            if (v < 0) v = 0;
        }
        if (e) {
            if (v <= buf[6]) v = buf[6];
        }
        if (v < bestv) {
            best = i;
            bestv = v;
        }
        }
    }
    return best;
}
