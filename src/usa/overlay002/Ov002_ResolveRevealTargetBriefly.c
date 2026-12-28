#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueFlipCardDisplay(int player, int slot, int faceUp);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_QueueWait(int threshold);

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
