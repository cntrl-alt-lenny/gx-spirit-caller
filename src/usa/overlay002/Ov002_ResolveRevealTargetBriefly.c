#include "../game/ov002_effect_steps.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveRevealTargetBriefly(Ov002Effect *effect) {
    int target;

    if (Ov002_IsTargetStillThere(effect, 0, &target)) {
        int highByte = (int)(unsigned short)target >> 8;
        int side = target & 0xff;
        int slot = highByte & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, side, slot)) {
            Ov002_QueueFlipCardDisplay(side, slot, 1);
            Ov002_QueueSendCardId(side, SLOT(side, slot).card.id);
            Ov002_QueueWait(30);
            Ov002_QueueFlipCardDisplay(side, slot, 0);
        }
    }
    return 0;
}
