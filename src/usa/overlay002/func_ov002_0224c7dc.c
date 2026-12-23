#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b854(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224c7dc(int player) {
    u32 i;
    int side = player & 1;
    i = 0;
    if (data_ov002_022cf08c.players[side].deckCount <= i) return;
    {
        Ov002CardWord *p;
        p = data_ov002_022cf08c.players[side].deck;
        do {
            int id = p->id;
            if (func_0202e1e0(id) && (int)func_0202b854(id) <= 2 && func_0202b824(id) == 0x12 && func_ov002_021ca360(player, id))
                func_ov002_02253370(player, 13, i);
            i++;
            p++;
        } while (i < data_ov002_022cf08c.players[side].deckCount);
    }
}
