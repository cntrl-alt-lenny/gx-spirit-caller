/* Ov002_CanActivatePhantasmalMartyrs (ov002): guard chain (022069a8; Ov002_CanSpecialSummon(b0);
 * 021ca310(b0,0x19ba); Ov002_CountFreeMonsterZones(b0)>=3) then a type6==0x23 fast accept,
 * else two Ov002_CountFaceUpCardsOf OR-checks. */
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 b0 : 1;
    u16 sub5 : 5;
    u16 type6 : 6;
    u16 pad : 4;
} Card0220c1e4;

extern int func_ov002_022069a8(Card0220c1e4 *s);
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_021ca310(int a, int id);
extern int Ov002_CountFreeMonsterZones(int a);
extern int Ov002_CountFaceUpCardsOf(int player, int id);

int Ov002_CanActivatePhantasmalMartyrs(Card0220c1e4 *s)
{
    if (!func_ov002_022069a8(s))
        return 0;
    if (!Ov002_CanSpecialSummon(s->b0))
        return 0;
    if (!func_ov002_021ca310(s->b0, 0x19ba))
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
