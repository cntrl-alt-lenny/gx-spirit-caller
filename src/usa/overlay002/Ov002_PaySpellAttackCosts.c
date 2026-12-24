extern char gOv002_Battle[];

extern int  Ov002_GetSpellImmunityMask(int a, int b);
extern int  Ov002_CountActiveCardsOf(int a, int b, int c);
extern void Ov002_QueueShowActiveCardEffects(int a, int b);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern int  Ov002_CountActiveCardsExceptSides(int a, int b, int c);
extern void Ov002_QueueLoseLifePointsAsCost(int a, int b);

int Ov002_PaySpellAttackCosts(int arg0) {
    int f4 = *(int *)(gOv002_Battle + 0x4);
    int ret = Ov002_GetSpellImmunityMask(arg0, *(int *)(gOv002_Battle + 0x1c));

    if (*(int *)(gOv002_Battle + 0x10) != 0) {
        return 1;
    }
    *(int *)(gOv002_Battle + 0x10) = 1;

    if ((ret & 2) <= 0) {
        int r = Ov002_CountActiveCardsOf(f4, 0x131d, -1);
        if (r > 0) {
            Ov002_QueueShowActiveCardEffects(f4, 0x131d);
            Ov002_SendDeckTopToGrave(arg0, r, 1);
        }
    }

    {
        int i;
        int n = Ov002_CountActiveCardsExceptSides(0x1320, arg0, ret);
        if (n > 0) {
            Ov002_QueueShowActiveCardEffects(-1, 0x1320);
            for (i = 0; i < n; i++) {
                Ov002_QueueLoseLifePointsAsCost(arg0, 0x1f4);
            }
        }
    }

    return 1;
}
