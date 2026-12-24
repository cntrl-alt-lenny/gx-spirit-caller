#include "game/ov002_duel.h"

struct St {
    u16 f0;
    u16 f2_0 : 1;
    u16 f2_rest : 15;
};

extern int func_ov002_021ff3bc(struct St *a, int b);
extern int func_ov002_021ff320(struct St *a, int b);
extern int Ov002_CountListableCards(u32 a, u32 b, u32 c);

int func_ov002_0220a008(struct St *st, int arg) {
    u32 i;
    if (func_ov002_021ff3bc(st, arg) == 0) {
        return 0;
    }
    if (func_ov002_021ff320(st, arg) == 0) {
        return 0;
    }
    i = 0;
    if (i < data_ov002_022cf16c.players[st->f2_0 & 1].handCount) {
        do {
            if (Ov002_CountListableCards(st->f2_0, st->f0, i) != 0) {
                return 1;
            }
            i++;
        } while (i < data_ov002_022cf16c.players[st->f2_0 & 1].handCount);
    }
    return 0;
}
