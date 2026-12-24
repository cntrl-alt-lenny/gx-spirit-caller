#include "../game/ov002_duel.h"

extern s32 Ov002_IsCardActiveAt(s32 a, s32 b, s32 c);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_DestroySlotByCardId(s32 a, s32 b, s32 c, s32 d);

s32 func_ov002_02255774(void)
{
    s32 p;
    s32 j;
    s32 i;

    for (i = 0; i < 2; i++) {
        p = data_ov002_022cf08c.turnPlayer ^ i;
        for (j = 0; j <= 4; j++) {
            if (Ov002_IsCardActiveAt(p, j, 0x147a) != 0 && Ov002_CountFaceUpCardsOf(p, 0x146f) == 0) {
                Ov002_DestroySlotByCardId(p, j, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
