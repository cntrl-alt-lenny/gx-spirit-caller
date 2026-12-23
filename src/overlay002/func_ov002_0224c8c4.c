#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b8a8(int id);
extern int func_0202e234(int x);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224c8c4(int player) {
    u32 i;
    int side = player & 1;
    i = 0;
    if (data_ov002_022cf16c.players[side].deckCount <= i) return;
    {
        Ov002CardWord *p;
        p = data_ov002_022cf16c.players[side].deck;
        do {
            int id = p->id;
            if (func_0202e234(id) && (int)func_0202b8a8(id) <= 2 && func_0202b878(id) == 0x12 && func_ov002_021ca440(player, id))
                func_ov002_02253458(player, 13, i);
            i++;
            p++;
        } while (i < data_ov002_022cf16c.players[side].deckCount);
    }
}
