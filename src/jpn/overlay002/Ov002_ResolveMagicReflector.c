/* Ov002_ResolveMagicReflector: guard on Ov002_IsTargetStillThere(0,0); split the u16
 * from Ov002_GetTargetSlot(ptr,0) into low/high bytes (a,b); if
 * Ov002_EffectStillFitsSlot(ptr,a,b) succeeds, fire Ov002_QueueChangeCountersByEffect with the
 * halfword at *ptr. Always returns 0. */
extern int Ov002_IsTargetStillThere(void *self, int idx, int out);
struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *node, int idx);
extern int Ov002_EffectStillFitsSlot(void *effect, int player, int slot);
extern void Ov002_QueueChangeCountersByEffect(int a, int b, int c, unsigned short id);

int Ov002_ResolveMagicReflector(void *ptr) {
    if (Ov002_IsTargetStillThere(ptr, 0, 0) == 0)
        goto return_zero;

    {
        unsigned int packed = Ov002_GetTargetSlot(ptr, 0);
        int a = packed & 0xff;
        int b = ((unsigned short)packed >> 8) & 0xff;

        if (Ov002_EffectStillFitsSlot(ptr, a, b) == 0)
            goto return_zero;

        Ov002_QueueChangeCountersByEffect(a, b, 1, *(unsigned short *)ptr);
    }
return_zero:
    return 0;
}
