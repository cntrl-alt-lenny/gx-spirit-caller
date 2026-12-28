#include "../game/ov002_effect.h"

/* The cost and summon checks still apply to tag 0x23. It skips only the face-up card tests. */
typedef unsigned short u16;

extern int Ov002_CanActivateWithHandSendCost(Ov002Effect *effect);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CountFaceUpCardsOf(int player, int id);

int Ov002_CanActivatePhantasmalMartyrs(Ov002Effect *s)
{
    if (!Ov002_CanActivateWithHandSendCost(s))
        return 0;
    if (!Ov002_CanSpecialSummon(s->player))
        return 0;
    if (!Ov002_IsSummonTypeAndAttributeAllowed(s->player, 0x19ba))
        return 0;
    if (Ov002_CountFreeMonsterZones(s->player) < 3)
        return 0;
    if (s->event == 0x23)
        goto ret_one_b;
    if (Ov002_CountFaceUpCardsOf(s->player, 0x19a3))
        goto ret_one_a;
    if (Ov002_CountFaceUpCardsOf(s->player, 0x19a4) == 0)
        goto ret_zero;

ret_one_a:
    return 1;
ret_zero:
    return 0;
ret_one_b:
    return 1;
}
