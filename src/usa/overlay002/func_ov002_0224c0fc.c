#include "../game/ov002_duel.h"

extern unsigned int func_0202b854(int id);
extern int func_020307b4(int id);
extern int func_02030b30(int a0);
extern int func_ov002_021ca310(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224c0fc(int player, int unused, unsigned int type)
{
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (data_ov002_022cf08c.players[player & 1].extraCount <= i) return;
    slot = data_ov002_022cf08c.players[player & 1].extra;
    do {
        int id = slot->id;
        if (type == func_0202b854(id) && func_020307b4(id) != 0 && func_02030b30(id) != 0 && func_ov002_021ca310(player, id) != 0)
            func_ov002_02253370(player, 12, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf08c.players[player & 1].extraCount);
}
