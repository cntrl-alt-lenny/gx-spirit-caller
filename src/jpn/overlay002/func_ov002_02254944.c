extern int Ov002_CountActiveCards(int id);
extern void Ov002_QueueShowActiveCardEffects(int a, int id);
extern void Ov002_QueueLoseLifePointsAsCost(int a, int b);

void func_ov002_02254944(int a)
{
    int i;
    int n;

    n = Ov002_CountActiveCards(0x132c);
    if (n <= 0) {
        return;
    }
    Ov002_QueueShowActiveCardEffects(-1, 0x132c);
    for (i = 0; i < n; i++) {
        Ov002_QueueLoseLifePointsAsCost(a, 500);
    }
}
