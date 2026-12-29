#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve.h"

int Ov002_ResolveRedirectEffectTarget(Ov002Effect *effect, Ov002Effect *previous) {
    int target;
    unsigned char targetPlayer;
    int player, targetSlot;
    char *row;
    Ov002CardWord *slot;

    if (Ov002_IsTargetStillThere(effect, 0, &target) == 0) {
        goto done;
    }
    targetPlayer = (unsigned char)target;
    player = targetPlayer & 1;
    targetSlot = ((unsigned short)target >> 8) & 0xff;
    row = ((char *)&DUEL) + player * (int)sizeof(Ov002Player);
    slot = (Ov002CardWord *)(row + 0x30 + targetSlot * (int)sizeof(Ov002Slot));

    if (slot->id != 0) {
        previous->targets[0] = effect->targets[0];
    }
done:
    return 0;
}
