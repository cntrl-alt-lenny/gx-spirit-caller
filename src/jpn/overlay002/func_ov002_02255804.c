#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int Ov002_CountFaceUpSlotMatches(int self, int arg2);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
int func_ov002_02255804(void)
{
    int p, j, i;
    for (i = 0; i < 2; i++) {
        p = data_ov002_022cf08c.turnPlayer ^ i;
        for (j = 0; j <= 4; j++) {
            if (Ov002_IsCardActiveAt(p, j, 0x1914) != 0 && Ov002_CountFaceUpSlotMatches(0, 0x1784) == 0 && Ov002_CountFaceUpSlotMatches(1, 0x1784) == 0) {
                Ov002_DestroySlotByCardId(p, j, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
