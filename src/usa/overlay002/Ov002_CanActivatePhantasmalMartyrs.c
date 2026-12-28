/* The cost and summon checks still apply to tag 0x23. It skips only the face-up card tests. */
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 b0 : 1;
    u16 sub5 : 5;
    u16 type6 : 6;
    u16 pad : 4;
} Card0220c1e4;

extern int Ov002_CanActivateWithHandSendCost(Card0220c1e4 *effect);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_CountFreeMonsterZones(int a);
extern int Ov002_CountFaceUpCardsOf(int player, int id);

int Ov002_CanActivatePhantasmalMartyrs(Card0220c1e4 *s)
{
    if (!Ov002_CanActivateWithHandSendCost(s))
        return 0;
    if (!Ov002_CanSpecialSummon(s->b0))
        return 0;
    if (!Ov002_IsSummonTypeAndAttributeAllowed(s->b0, 0x19ba))
        return 0;
    if (Ov002_CountFreeMonsterZones(s->b0) < 3)
        return 0;
    if (s->type6 == 0x23)
        goto ret_one_b;
    if (Ov002_CountFaceUpCardsOf(s->b0, 0x19a3))
        goto ret_one_a;
    if (Ov002_CountFaceUpCardsOf(s->b0, 0x19a4) == 0)
        goto ret_zero;

ret_one_a:
    return 1;
ret_zero:
    return 0;
ret_one_b:
    return 1;
}
