#include "game/ov002_card_tables.h"

typedef unsigned short u16;

extern int data_ov002_022cdc78[];

int Ov002_CountListableCards(int player, int arg1, int arg2)
{
    int idx;
    int old_val;
    int new_val;

    idx = func_ov002_02253638((u16)arg1);
    old_val = data_ov002_022cdc78[0xc / 4];
    if (idx >= 0) {
        data_ov002_022cad34[idx].function(player, arg1, arg2);
    }
    new_val = data_ov002_022cdc78[0xc / 4];
    data_ov002_022cdc78[0xc / 4] = old_val;
    return new_val - old_val;
}
