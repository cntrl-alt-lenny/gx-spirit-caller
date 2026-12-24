/* Ov002_FilterAttackTarget: gate on a != cd3f4[0] and (arg1+arg2) <= 4, then call
 * Ov002_CanAttackMonster(cd3f4[0], cd3f4.f1c, a, arg1+arg2, 1); return 0x800 if nonzero. */

extern char gOv002_Battle[];
extern int Ov002_CanAttackMonster(int a, int b, int c, int d, int e);

int Ov002_FilterAttackTarget(int a, int arg1, int arg2)
{
    int g0 = *(int *)(gOv002_Battle + 0x0);
    int sum;

    if (a == g0)
        goto ret0;
    sum = arg1 + arg2;
    if (sum > 4)
        goto ret0;
    if (Ov002_CanAttackMonster(g0, *(int *)(gOv002_Battle + 0x1c), a, sum, 1) != 0)
        return 0x800;
ret0:
    return 0;
}
