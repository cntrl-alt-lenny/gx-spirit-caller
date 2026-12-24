extern int Ov002_GetSlotEffectValue(int, int, int);
extern void Ov002_QueueRemoveSlotEffect(int, int, int, int);
extern int func_ov002_021e2fc4(int, int, int);

int func_ov002_02266908(int arg0) {
    int r = Ov002_GetSlotEffectValue(arg0, 0xb, 0x140c);
    if (r >= 0) {
        Ov002_QueueRemoveSlotEffect(arg0, 0xb, 0x140c, 0);
        func_ov002_021e2fc4(((arg0 << 31) & 0x80000000) | 0x0450140c, 0, r);
        return 0;
    }
    return 1;
}
