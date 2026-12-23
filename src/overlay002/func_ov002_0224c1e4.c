#include "game/ov002_duel.h"

extern unsigned int func_0202b8a8(int id);
extern int func_02030808(int id);
extern int func_02030b84(int a0);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224c1e4(int player, int unused, unsigned int type)
{
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (data_ov002_022cf16c.players[player & 1].extraCount <= i) return;
    slot = data_ov002_022cf16c.players[player & 1].extra;
    do {
        int id = slot->id;
        if (type == func_0202b8a8(id) && func_02030808(id) != 0 && func_02030b84(id) != 0 && func_ov002_021ca3f0(player, id) != 0)
            func_ov002_02253458(player, 12, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf16c.players[player & 1].extraCount);
}
