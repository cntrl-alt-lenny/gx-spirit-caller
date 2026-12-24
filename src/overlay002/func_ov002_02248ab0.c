#include "game/ov002_duel.h"

extern int func_02030808(int id);
extern int func_02030b84(int a0);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void func_ov002_02248ab0(int player, int unused1, int unused2)
{
    u32 side = player & 1;
    u32 i = 0;
    if (data_ov002_022cf16c.players[side].extraCount > i) {
        Ov002CardWord *row;
        row = data_ov002_022cf16c.players[side].extra;
        do {
            int id = row->id;
            if (func_02030808(id) && func_02030b84(id) && func_ov002_021ca3f0(player, id))
                Ov002_AddToCardList(player, 12, i);
            i++;
            row++;
        } while (i < data_ov002_022cf16c.players[side].extraCount);
    }
}
