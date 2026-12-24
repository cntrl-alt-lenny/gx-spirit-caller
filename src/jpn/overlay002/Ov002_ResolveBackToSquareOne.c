/* Ov002_ResolveBackToSquareOne: guard on Ov002_IsTargetStillThere(0,&local); split local
 * (via a 16-bit narrowing) into low/high bytes (a,b); if
 * func_ov002_02257564(ptr,a,b) succeeds, forward to Ov002_ReturnSlotToDeck.
 * Always returns 0. */
extern int Ov002_IsTargetStillThere(void *ptr, int flag, void *outPtr);
extern int func_ov002_02257564(void *ptr, int a, int b);
extern int Ov002_ReturnSlotToDeck(void *ptr, int a, int b);

int Ov002_ResolveBackToSquareOne(void *ptr) {
    unsigned int local;

    if (Ov002_IsTargetStillThere(ptr, 0, &local) == 0)
        goto return_zero;

    {
        int a = (int)local & 0xff;
        int b = ((unsigned short)local >> 8) & 0xff;

        if (func_ov002_02257564(ptr, a, b) == 0)
            goto return_zero;

        Ov002_ReturnSlotToDeck(ptr, a, b);
    }
return_zero:
    return 0;
}
