/* Ov002_ResolveAddTwoCountersToFittingSlots: for j in 0..1, k in 0..4, if
 * Ov002_EffectStillFitsSlot(arg0,j,k) is nonzero, ping
 * Ov002_QueueChangeCountersByEffect(j,k,2,0x1a90). */
extern int Ov002_EffectStillFitsSlot(void *effect, int player, int slot);
extern void Ov002_QueueChangeCountersByEffect(int j, int k, int a, int b);

int Ov002_ResolveAddTwoCountersToFittingSlots(void *arg0) {
    int j, k;
    for (j = 0; j < 2; j++) {
        for (k = 0; k <= 4; k++) {
            if (Ov002_EffectStillFitsSlot(arg0, j, k) != 0) {
                Ov002_QueueChangeCountersByEffect(j, k, 2, 0x1a90);
            }
        }
    }
    return 0;
}
