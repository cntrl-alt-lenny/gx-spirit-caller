struct S021d0ccc { unsigned short f0; unsigned short f2; unsigned short f4; char pad[0x80c - 6]; int f80c; int f810; };
extern struct S021d0ccc data_ov002_022ce870;
extern unsigned int data_ov002_022cf09c[];
extern int data_ov002_022d008c[];
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
extern void Ov002_ShuffleDeck(int a);

void Ov002_CommandDeckShuffle(void) {
    int flag;
    int f810;
    unsigned int f2;
    unsigned int f4;
    unsigned int packed;
    flag = (data_ov002_022ce870.f0 & 0x8000) ? 1 : 0;
    f2 = data_ov002_022ce870.f2;
    f4 = data_ov002_022ce870.f4;
    f810 = data_ov002_022ce870.f810;
    packed = f2 | (f4 << 16);

    switch (f810) {
    case 0:
        if (*(unsigned int *)((char *)data_ov002_022cf09c + (flag & 1) * 0x868) < 2) {
            data_ov002_022ce870.f80c = 0;
            return;
        }
        func_ov002_0229acd0(0x13, flag, 0, 0);
        data_ov002_022ce870.f810++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x13) != 0) {
            return;
        }
        *(unsigned int *)((char *)data_ov002_022d008c + 0xce4) = packed;
        Ov002_ShuffleDeck(flag);
        func_ov002_0229acd0(0x14, flag, 0xd, 0);
        data_ov002_022ce870.f80c = 0;
        break;
    }
}
