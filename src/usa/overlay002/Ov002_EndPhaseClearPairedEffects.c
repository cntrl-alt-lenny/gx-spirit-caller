#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

int Ov002_EndPhaseClearPairedEffects(u32 turnPlayer) {
    while (DUEL.scanIndex < 2 * MONSTER_SLOTS) {
        u32 i = DUEL.scanIndex;
        int side;
        int slot;
        side = turnPlayer ^ (i / MONSTER_SLOTS);
        slot = DUEL.scanIndex % MONSTER_SLOTS;
        if (SLOT(side, slot).card.id != 0 && Ov002_SlotHasEffect(side, slot, 0x1a74) != 0) {
            Ov002_QueueRemoveSlotEffect(side, slot, 0x1a74, 1);
            Ov002_QueueRemoveSlotEffect(side, slot, EFFECT_KEY_POSITION_LOCK, 1);
            DUEL.scanIndex++;
            return 0;
        }
        DUEL.scanIndex++;
    }
    return 1;
}
