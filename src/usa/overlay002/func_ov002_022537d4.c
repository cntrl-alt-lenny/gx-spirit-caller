extern int Card_IsMonster(int a);
extern int Ov002_IsCardActiveAt(int a, int b, int c);
extern void Ov002_QueueSetSlotCounterByAddition(int a, int b, int c);
void func_ov002_022537d4(int a, int b, int c) {
    int i, end;
    if (Card_IsMonster(b) != 0) {
        i = 0;
        end = 4;
    } else {
        i = 5;
        end = 9;
    }
    for (; i <= end; i++) {
        if (Ov002_IsCardActiveAt(a, i, b) != 0)
            Ov002_QueueSetSlotCounterByAddition(a, i, c);
    }
}
