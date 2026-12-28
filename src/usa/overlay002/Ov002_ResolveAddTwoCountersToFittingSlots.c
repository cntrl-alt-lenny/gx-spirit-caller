/* Ov002_ResolveAddTwoCountersToFittingSlots: for j in 0..1, k in 0..4, if
 * Ov002_EffectStillFitsSlot(arg0,j,k) is nonzero, ping
 * Ov002_QueueChangeCountersByEffect(j,k,2,0x1a90). */
struct Ov002Effect;
extern int Ov002_EffectStillFitsSlot(struct Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueChangeCountersByEffect(int player, int slot, int amount, int effectId);

struct Ov002Effect;
int Ov002_ResolveAddTwoCountersToFittingSlots(struct Ov002Effect *arg0) {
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
