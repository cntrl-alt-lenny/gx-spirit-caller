#include "../game/ov002_duel.h"

extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_CountActiveCardsOf(int a, int b, int c);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsUnaffectedByTrap(int a, int b, int c);
extern int Ov002_SendSlotToGraveByCardId(int p, int slot, int q, unsigned short v);
extern void Ov002_QueueShowActiveCardEffects(int arg0, int arg1);
int func_ov002_022546dc(void)
{
    int i, j, mask, p, q;
    if (Ov002_CountActiveCards(0x12fb) != 0) {
        mask = 0;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 5; j++) {
                if (Ov002_SlotHasEffect(i, j, 0x12ea) != 0) {
                    if (Ov002_IsUnaffectedByTrap(i, j, Ov002_CountActiveCardsOf(1-i, 0x12fb, -1) > 0) == 0) {
                        mask |= 1 << (j + i * 16);
                    }
                }
            }
        }
        if (mask != 0) {
            Ov002_QueueShowActiveCardEffects(-1, 0x12fb);
            for (i = 0; i < 2; i++) {
                p = data_ov002_022cf08c.turnPlayer ^ i;
                q = Ov002_CountActiveCardsOf(1-p, 0x12fb, -1) > 0;
                for (j = 0; j < 5; j++) {
                    if (mask & (1 << (p * 16 + j))) {
                        Ov002_SendSlotToGraveByCardId(p, j, q, 0x12fb);
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}
