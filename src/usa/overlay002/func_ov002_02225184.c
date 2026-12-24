extern int Ov002_IsTargetStillThere(void *a, int b, int c);
extern unsigned short Ov002_GetTargetSlot(void *self, int arg1);
extern int func_ov002_02257564(void *a0, int a1, int a2);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);

int func_ov002_02225184(unsigned short *a0) {
    int r;
    int byte0, byte1;

    if (Ov002_IsTargetStillThere(a0, 0, 0) == 0) {
        goto done;
    }
    r = Ov002_GetTargetSlot(a0, 0);
    byte0 = r & 0xff;
    byte1 = ((unsigned short)r >> 8) & 0xff;
    if (func_ov002_02257564(a0, byte0, byte1) == 0) {
        goto done;
    }
    Ov002_QueueAddSlotEffect(byte0, byte1, *a0, 3, 0);
done:
    return 0;
}
