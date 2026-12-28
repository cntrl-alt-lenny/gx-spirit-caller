#include "../game/ov002_chain.h"

struct Positions { int side0; int side1; int pad[5]; int pos0; int pos1; };

extern struct Positions gOv002_Battle;
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
int Ov002_ResolveClayCharge(Ov002Effect *card) {
    unsigned int flags = gOv002_Duel.flags;
    int mask = 0;
    int result;
    if (flags & 1) return 0;
    flags >>= 1;
    if (!(flags & 1)) return 0;
    Ov002_BeginEventGroup();
    mask |= 1 << (gOv002_Battle.pos0 + (gOv002_Battle.side0 << 4));
    mask |= 1 << (gOv002_Battle.pos1 + (gOv002_Battle.side1 << 4));
    Ov002_DestroySlots(card, mask);
    result = Ov002_DealEffectDamage(card, 1 - card->player, 0x320);
    Ov002_EndEventGroup();
    return 0;
}
