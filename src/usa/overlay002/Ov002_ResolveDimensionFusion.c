#include "../game/ov002_duel.h"

struct Self { u16 id; u16 pad[3]; u16 values[4]; };
struct State { char pad[0x5a8]; int mode; int side; };
extern struct State data_ov002_022ce1a8;

extern void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_RequestCardListChoice(int player, int effectId, int value);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveDimensionFusion(u16 *self) {
    int side = data_ov002_022ce1a8.side;
    switch (data_ov002_022ce1a8.mode) {
    case 0x80:
        data_ov002_022ce1a8.side = data_ov002_022cf08c.turnPlayer;
        self[6] = Ov002_CanSpecialSummon(0);
        self[7] = Ov002_CanSpecialSummon(1);
        func_ov002_021e2a4c();
        return 0x7f;
    case 0x7f:
        if (((struct Self *)self)->values[side + 2] == 0) return 0x78;
        if (Ov002_CountFreeMonsterZones(side) < Ov002_ListCards(side, self[0], 0))
            self[5] = Ov002_CountFreeMonsterZones(side);
        else
            self[5] = Ov002_ListCards(side, self[0], 0);
        if (self[5] == 0) return 0x78;
        return 0x7e;
    case 0x7e:
        Ov002_RequestCardListChoice(side, self[0], self[5]);
        self[4] = 0;
        return 0x7d;
    case 0x7d:
        if (self[4] >= self[5]) return 0x78;
        func_ov002_0227acc8(side, Ov002_GetCardWordByCopy(data_ov002_022cf08c.replyValues[self[4] + 1]), 1, 0);
        self[4]++;
        return 0x7d;
    case 0x78:
        data_ov002_022ce1a8.side = 1 - side;
        if (data_ov002_022ce1a8.side != data_ov002_022cf08c.turnPlayer) return 0x7f;
        func_ov002_021e2b6c();
        return 0;
    default: return 0;
    }
}
