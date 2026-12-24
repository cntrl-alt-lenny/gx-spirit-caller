#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int func_ov002_021c3304(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void func_ov002_0224baf0(int arg0, int arg1, int unused2) {
    unsigned int i = 0;
    Ov002CardWord *p;
    if (i < data_ov002_022cf08c.players[arg0 & 1].graveCount) {
        p = data_ov002_022cf08c.players[arg0 & 1].grave;
        do {
            if (Card_GetType(p->id) == Card_GetType(arg1)) {
                if (func_ov002_021c3304(arg0, arg0, i) != 0) {
                    Ov002_AddToCardList(arg0, 14, i);
                }
            }
            i++;
            p++;
        } while (i < data_ov002_022cf08c.players[arg0 & 1].graveCount);
    }
}
