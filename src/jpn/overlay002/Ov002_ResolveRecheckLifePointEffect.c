#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_ResolveLifePointChanges(void *effect, int param2);

int Ov002_ResolveRecheckLifePointEffect(Ov002Effect *effect, int previous) {
    int player = effect->player & 1;
    int slotIndex = effect->slot;
    Ov002CardWord *slot = (Ov002CardWord *)(((char *)&DUEL) + player * (int)sizeof(Ov002Player) +
            0x30 + slotIndex *
            20);
    int copy = COPY_AT(slot);

    if (effect->copy != copy) {
        return 0;
    }
    {
        u16 faceUp = *(u16 *)((char *)data_ov002_022cf0c4 + player * (int)sizeof(Ov002Player) +
                slotIndex * 20);
        if (faceUp == 0) {
            return 0;
        }
    }
    if (Ov002_CanActivateEffect(effect, (void *)previous) == 0) {
        return 0;
    }
    return Ov002_ResolveLifePointChanges(effect, previous);
}
