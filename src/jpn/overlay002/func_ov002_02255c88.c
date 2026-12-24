#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int func_ov002_021b3538(int player, int idx);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
int func_ov002_02255c88(void)
{
    int i, player, j;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022cf08c.turnPlayer ^ i;
        for (j = 0; j <= 4; j++) {
            if (Ov002_IsCardActiveAt(player, j, 0x14fc) != 0) {
                int pair = func_ov002_021b3538(player, j);
                if (pair != 0xffff) {
                    if (data_ov002_022cf08c.players[(u8)pair & 1].slots[(u8)((u16)pair >> 8)].card.id != 0 && data_ov002_022cf08c.players[(u8)pair & 1].slots[(u8)((u16)pair >> 8)].active == 0) {
                        Ov002_DestroySlotByCardId(player, j, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
