#include "../game/ov002_ai.h"

extern int Ov002_CountFreeMonsterZonesFor(Ov002Effect *, int notbit0);
extern int Ov002_CountMonsters(int notbit0);
extern unsigned short Ov002_GetTargetSlot(void *, int);

int Ov002_AiRepliesWithOjamaTrio(Ov002Effect *effect, Ov002Effect *previous) {
    int target;
    unsigned short packed;
    int slot;

    if (Ov002_CountFreeMonsterZonesFor(effect, 1 - effect->player) != 3) {
        goto reject;
    }
    if (Ov002_CountMonsters(1 - effect->player) == 0) {
        return 1;
    }
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    if (!previous->targetCount) {
        goto reject;
    }
    target = Ov002_GetTargetSlot(previous, 0);
    packed = (unsigned short)target;
    slot = (packed >> 8) & 0xff;
    if ((unsigned)slot > 10) {
        return 1;
    }
reject:
    return 0;
}
