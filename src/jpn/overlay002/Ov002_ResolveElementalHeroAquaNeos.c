struct S { unsigned short f0; unsigned short b : 1; };
extern int data_ov002_022ce1a8[];
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
extern unsigned short data_ov002_022d0d8c[];
extern void Ov002_DestroyHandCard(int self, int a, int b, int c);
extern void Ov002_RequestRandomHandChoice(int player, int removeCount);

int Ov002_ResolveElementalHeroAquaNeos(struct S *p) {
    int idx;
    switch (data_ov002_022ce1a8[0x5a8 / 4]) {
    case 0x80:
        idx = 1 - p->b;
        if (*(int *)(data_ov002_022cf098 + (idx & 1) * 0x868) == 0) return 0;
        Ov002_RequestRandomHandChoice(idx, 0);
        return 0x7f;
    case 0x7f:
        idx = 1 - p->b;
        Ov002_DestroyHandCard(idx, data_ov002_022d0d8c[0xb0 / 2],
                            (int)(data_ov002_022cf08c + (idx & 1) * 0x868 + 0x120 + data_ov002_022d0d8c[0xb0 / 2] * 4), 1);
        return 0;
    }
    return 0;
}
