extern int Card_IsMonster(int x);
extern int Ov002_IsCardActiveAt(int a, int b, int c);
extern void Ov002_QueueSetSlotFlag(int a, int b, int c, int d);

void func_ov002_02253b6c(int arg)
{
    int i, j, lo, hi;

    if (Card_IsMonster(arg) != 0) {
        lo = 0;
        hi = 4;
    } else {
        lo = 5;
        hi = 9;
    }
    for (i = 0; i < 2; i++) {
        for (j = lo; j <= hi; j++) {
            if (Ov002_IsCardActiveAt(i, j, arg) != 0) {
                Ov002_QueueSetSlotFlag(i, j, 5, 1);
            }
        }
    }
}
