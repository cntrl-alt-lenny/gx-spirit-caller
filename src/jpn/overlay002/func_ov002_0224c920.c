#include "../game/ov002_duel.h"

extern unsigned int func_0202b854(int id);
extern int func_020307b4(int id);
extern int func_02030b30(int a0);
extern int func_ov002_021ca310(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224c920(int player) {
    u32 i;
    int side = player & 1;
    i = 0;
    if (data_ov002_022cf08c.players[side].extraCount <= i) return;
    {
        Ov002CardWord *p;
        p = data_ov002_022cf08c.players[side].extra;
        do {
            int id = p->id;
            if ((int)func_0202b854(id) <= 6 && func_020307b4(id) && func_02030b30(id) && func_ov002_021ca310(player, id))
                func_ov002_02253370(player, 12, i);
            i++;
            p++;
        } while (i < data_ov002_022cf08c.players[side].extraCount);
    }
}
