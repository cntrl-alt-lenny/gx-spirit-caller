extern char data_ov002_022cf0c2[];
extern int Ov002_SlotHasEffect(int a, int b, int f0);
extern int Ov002_ReturnSlotToHand(void *self, int a, int b);
extern int Ov002_ReturnSlotToDeck(void *self, int a, int b);
extern int Ov002_TryChangePosition(void *self, int a, int b, int c, int d);

int func_ov002_0222b864(void *self) {
    int t = *(int *)((char *)self + 0x14);
    int lo = (unsigned char)t;
    int hi = (unsigned char)(((int)(unsigned short)t) >> 8);
    int f0 = *(unsigned short *)self;
    if (Ov002_SlotHasEffect(lo, hi, f0) != 0) {
        switch (*(unsigned short *)self) {
        case 0x1700:
            Ov002_ReturnSlotToHand(self, lo, hi);
            break;
        case 0x1749:
            Ov002_ReturnSlotToDeck(self, lo, hi);
            break;
        case 0x1703:
            if (*(unsigned short *)(data_ov002_022cf0c2 + (lo & 1) * 0x868 + hi * 0x14) == 0)
                Ov002_TryChangePosition(self, lo, hi, 0, 1);
            break;
        }
    }
    return 0;
}
