/* func_ov002_0224cbfc: post kind-13 for indices 0..min(row[0x10],3)-1. */
#include "ov002_core.h"

void func_ov002_0224cbfc(int player, int unused1, int unused2)
{
    int i = 0;
    char *row = (char *)data_ov002_022cf16c + (player & 1) * 0x868;

    while (i < *(u32 *)(row + 0x10) && i < 3) {
        Ov002_AddToCardList(player, 13, i);
        i++;
    }
}
