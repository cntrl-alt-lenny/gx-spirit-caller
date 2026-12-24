/* func_ov002_0222ba38: decode self->unk14 into (low,high) bytes; if
 * Ov002_SlotHasEffect(low, high, f0) holds, replay it via Ov002_DestroySlot. */
extern int Ov002_SlotHasEffect(int a, int b, int f0);
extern int Ov002_DestroySlot(void *self, int a, int b);

int func_ov002_0222ba38(void *self) {
    int t = *(int *)((char *)self + 0x14);
    int lo = (unsigned char)t;
    int hi = (unsigned char)((unsigned short)t >> 8);
    if (Ov002_SlotHasEffect(lo, hi, *(unsigned short *)self) != 0)
        Ov002_DestroySlot(self, lo, hi);
    return 0;
}
