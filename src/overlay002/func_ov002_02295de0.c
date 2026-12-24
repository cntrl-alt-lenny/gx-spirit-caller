/* func_ov002_02295de0 (ov002): long guard chain over u16@+2 = {b0:1, m5:5}. */
extern char data_ov002_022cf16c[];
extern int  Card_GetAttack(int field0);
extern int  Ov002_PassesAttackRestrictions(int b0, int m5, int one);
extern int  Ov002_CountInHand(int b0, int code);
extern int  Ov002_CountFittingSlotsOf(void *p, int v);
extern int  Ov002_CanStillEnterBattlePhase(int b0);
extern int  func_ov002_02280980(int b0);

struct Ov002Hdr2 {
    char _p2[2];
    unsigned short b0 : 1;
    unsigned short m5 : 5;
};

int func_ov002_02295de0(struct Ov002Hdr2 *p) {
    int a;

    if (Ov002_CountFittingSlotsOf(p, 1 - p->b0) == 0)
        return 0;
    if (Ov002_CountInHand(p->b0, 0x18e8) != 0)
        return 0;
    {
        int b0 = p->b0;
        a = Card_GetAttack(*(unsigned short *)p);
        if (*(int *)(data_ov002_022cf16c + ((1 - b0) & 1) * 0x868) <= a) {
            if (Ov002_CanStillEnterBattlePhase(b0) != 0)
                return 1;
        }
    }
    if (Ov002_PassesAttackRestrictions(p->b0, p->m5, 1) == 0)
        return 1;
    return func_ov002_02280980(p->b0) <= 0;
}
