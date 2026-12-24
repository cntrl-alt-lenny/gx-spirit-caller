extern int Card_IsMonster(int id);
extern int Ov002_IsCardActiveAt(int a, int b, int c);
extern void Ov002_QueueSetSlotCounterByAddition(int a, int b, int c);

void func_ov002_02253928(int a, int b) {
    int i;
    int j;
    int lo;
    int hi;

    if (Card_IsMonster(a) != 0) {
        lo = 0;
        hi = 4;
    } else {
        lo = 5;
        hi = 9;
    }
    for (i = 0; i < 2; i++) {
        for (j = lo; j <= hi; j++) {
            if (Ov002_IsCardActiveAt(i, j, a) != 0) {
                Ov002_QueueSetSlotCounterByAddition(i, j, b);
            }
        }
    }
}
