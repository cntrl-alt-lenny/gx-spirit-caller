#include "../game/ov002_duel.h"

extern int Card_HasSameName(int a, int b);
extern int func_ov002_021c3304(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void func_ov002_0224e814(int player, int key, int unused2) {
    unsigned int i;
    int match;
    Ov002CardWord *p;
    int kind;
    switch (key) {
    case 0x183d: match = 0x1782; break;
    case 0x1a42: match = 0xfe4; break;
    }
    i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].graveCount) {
        kind = 14;
        p = data_ov002_022cf08c.players[player & 1].grave;
        do {
            if (Card_HasSameName(p->id, match) != 0) {
                if (func_ov002_021c3304(player, player, i) != 0) {
                    Ov002_AddToCardList(player, kind, i);
                }
            }
            i++;
            p++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
