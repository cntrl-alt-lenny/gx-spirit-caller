extern int Card_IsMonster(int a);
extern int Ov002_IsCardActiveAt(int a, int b, int c);
extern void Ov002_QueueSetSlotFlag(int a, int b, int c, int d);

void func_ov002_02253a10(int a, int b)
{
    int i;
    int end;

    if (Card_IsMonster(b) != 0) {
        i = 0;
        end = 4;
    } else {
        i = 5;
        end = 9;
    }
    for (; i <= end; i++) {
        if (Ov002_IsCardActiveAt(a, i, b) != 0) {
            Ov002_QueueSetSlotFlag(a, i, 5, 1);
        }
    }
}
