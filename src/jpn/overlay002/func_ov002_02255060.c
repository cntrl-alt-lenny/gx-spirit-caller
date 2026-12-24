#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_02254fd0(int player);

int func_ov002_02255060(void)
{
    int player;
    int j;
    int i;

    for (i = 0; i < 2; i++) {
        player = data_ov002_022cf08c.turnPlayer ^ i;
        for (j = 0; j <= 4; j++) {
            if (Ov002_IsCardActiveAt(player, j, 0x13a4) && func_ov002_02254fd0(player)) {
                Ov002_DestroySlotByCardId(player, j, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
