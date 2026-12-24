extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern void Ov002_QueueRemoveSlotEffect(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021e30b4(int arg0, int arg1, int arg2);

int func_ov002_02264558(int arg0) {
    if (Ov002_SlotHasEffect(arg0, 0xb, 0x13f5)) {
        func_ov002_021e30b4(((arg0 << 31) & 0x80000000) | 0x0a5013f5, 0, 0);
        Ov002_QueueRemoveSlotEffect(arg0, 0xb, 0x13f5, 0);
        return 0;
    }
    return 1;
}
