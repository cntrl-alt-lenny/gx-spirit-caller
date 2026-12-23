#include "game/ov002_duel.h"

extern unsigned int func_0202b8a8(int id);
extern int func_02030808(int id);
extern int func_02030b84(int a0);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224ca08(int player) {
    u32 i;
    int side = player & 1;
    i = 0;
    if (data_ov002_022cf16c.players[side].extraCount <= i) return;
    {
        Ov002CardWord *p;
        p = data_ov002_022cf16c.players[side].extra;
        do {
            int id = p->id;
            if ((int)func_0202b8a8(id) <= 6 && func_02030808(id) && func_02030b84(id) && func_ov002_021ca3f0(player, id))
                func_ov002_02253458(player, 12, i);
            i++;
            p++;
        } while (i < data_ov002_022cf16c.players[side].extraCount);
    }
}
