#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int func_ov002_021b2fcc(int arg0, int arg1, int arg2);
extern int Ov002_CountOtherFaceUpMonstersWithSameId(int a, int b);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern unsigned int func_ov002_021de32c(int a, int b, int c);
extern void Ov002_QueueShowActiveCardEffects(int arg0, int arg1);

int func_ov002_0225499c(void)
{
    int a, b;
    int player;

    if ((data_ov002_022cf08c.flags & 1) && data_ov002_022cf08c.battleStep < 9) {
        return 0;
    }
    for (a = 0; a < 2; a++) {
        player = data_ov002_022cf08c.turnPlayer ^ a;
        for (b = 0; b < 5; b++) {
            if (Ov002_IsCardActiveAt(player, b, 0x1343)) {
                int src = (u8)player | ((u8)b << 8);
                int mask = 0;
                int p, i;
                for (p = 0; p < 2; p++) {
                    for (i = 0; i < 5; i++) {
                        if (data_ov002_022cf08c.players[p & 1].slots[i].card.id
                            && data_ov002_022cf08c.players[p & 1].slots[i].active
                            && !(((data_ov002_022cf08c.players[p & 1].slots[i].flags >> 1) | (data_ov002_022cf08c.players[p & 1].slots[i].flags >> 2)) & 1)
                            && !func_ov002_021b2fcc(p, i, 0x1343)) {
                            if (Ov002_CountOtherFaceUpMonstersWithSameId(p, i)) {
                                mask |= 1 << (i + p * 16);
                            } else {
                                Ov002_QueueAddSlotEffect(p, i, src, 9, 0);
                            }
                        }
                    }
                }
                if (mask) {
                    int side = data_ov002_022cf08c.turnPlayer ^ (Ov002_CountActiveCardsOf(data_ov002_022cf08c.turnPlayer, 0x1343, -1) == 0);
                    Ov002_QueueShowActiveCardEffects(-1, 0x1343);
                    func_ov002_021de32c(side, 0x1343, mask);
                    return 1;
                }
                return 0;
            }
        }
    }
    return 0;
}
