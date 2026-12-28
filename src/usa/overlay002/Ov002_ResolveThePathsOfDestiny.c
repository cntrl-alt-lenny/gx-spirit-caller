#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

struct State { char pad[0x5a8]; int step; int count; };
extern struct State gOv002_Chain;

extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_QueueGainLifePoints(int side, int amount);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);
int Ov002_ResolveThePathsOfDestiny(Ov002Effect *card) {
    int side = gOv002_Duel.turnPlayer ^ gOv002_Chain.count;
    switch (gOv002_Chain.step) {
    case 0x80:
        gOv002_Chain.count = 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(side, side == card->player ? card->slot : -1, 1, 1);
        return 0x7e;
    case 0x7e:
        if (gOv002_Duel.replyValues[1] != 0)
            Ov002_QueueGainLifePoints(side, 2000);
        else
            Ov002_DealEffectDamage(card, side, 2000);
        return 0x7d;
    case 0x7d:
        if (++gOv002_Chain.count < 2) return 0x7f;
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
