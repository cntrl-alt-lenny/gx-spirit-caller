extern int Ov002_SlotHasEffect(int a, int b, int c);
extern void Ov002_QueueShowCardEffect(int a, int b);
extern void Ov002_QueueRemoveSlotEffect(int a, int b, int c, int d);
extern int Ov002_QueueLoseLifePointsByEffect(int a, int b, int c, int d);

int func_ov002_02264b24(int arg0) {
    if (Ov002_SlotHasEffect(arg0, 0xb, 0x1a9d) == 0)
        return 1;
    Ov002_QueueShowCardEffect(arg0, 0x1a9d);
    Ov002_QueueRemoveSlotEffect(arg0, 0xb, 0x1a9d, 0);
    Ov002_QueueLoseLifePointsByEffect(1 - arg0, 0x3e8, 1, 0x1a9d);
    return 0;
}
