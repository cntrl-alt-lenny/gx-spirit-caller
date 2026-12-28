#include "../game/ov002_effect_steps.h"

extern void Ov002_StoreFieldTargetCopy(Ov002Effect *effect, unsigned int side, unsigned int slot);
extern void Ov002_QueueShowTarget(int player, int area, int copy, int index);
extern int Ov002_GetSlotCardId(int player, int slot);

/* Record the card in a slot as the effect's next target and show it. At the sixth target,
 * targetBase notes where the rest start in EFFECTS.extraTargets. */
void Ov002_AddTarget(Ov002Effect *effect, int player, int slot) {
    u32 count = effect->targetCount;
    int cardId;

    if (count < 5) {
        Ov002_StoreFieldTargetCopy(effect, player, slot);
    } else if (count == 5) {
        /* targetBase, just behind targets: the original works out the address from the count. */
        *(u16 *)((char *)effect + count * 2 + 8) = EFFECTS.nextExtraTarget;
    }
    Ov002_QueueShowTarget(player, slot, COPY(SLOT(player, slot).card), effect->targetCount);
    effect->targetCount++;
    if (SLOT(player, slot).faceUp == 0) {
        return;
    }
    if (slot > LAST_MONSTER_SLOT) {
        return;
    }
    cardId = Ov002_GetSlotCardId(player, slot);
    if (cardId != SPIRIT_REAPER && cardId != 0x1598) {
        return;
    }
    Ov002_QueueAddSlotEffect(player, slot, EFFECT_KEY_TARGETED, 2, effect->copy);
}
