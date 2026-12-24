extern int Ov002_CountTributableMonstersExcept(int a, int b);
extern int Ov002_CanTribute(int a, int b, int c);
extern int Ov002_GetSlotCardId(int a, int b);

int func_ov002_0226de80(int arg0)
{
    int who;
    int j;
    int i;

    if (Ov002_CountTributableMonstersExcept(arg0, -1) < 2) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        who = arg0 ^ i;
        for (j = 0; j <= 4; j++) {
            if (Ov002_CanTribute(arg0, who, j) != 0) {
                switch (Ov002_GetSlotCardId(who, j)) {
                case 0x13e5:
                case 0x13e7:
                    return 1;
                }
            }
        }
    }
    return 0;
}
