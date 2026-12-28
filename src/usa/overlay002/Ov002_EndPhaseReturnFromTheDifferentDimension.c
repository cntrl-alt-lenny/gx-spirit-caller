#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_IsUnaffectedByTrap(int player, int slot, int opposingEffect);
extern int Ov002_RemoveOwnSlotFromPlay(int a, int b, int c);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

int Ov002_EndPhaseReturnFromTheDifferentDimension(u32 turnPlayer) {
    while (DUEL.scanIndex < 2 * MONSTER_SLOTS) {
        u32 i = DUEL.scanIndex;
        int side;
        int slot;
        side = turnPlayer ^ (i / MONSTER_SLOTS);
        slot = DUEL.scanIndex % MONSTER_SLOTS;
        if (SLOT(side, slot).card.id != 0 &&
                Ov002_SlotHasEffect(side, slot, RETURN_FROM_THE_DIFFERENT_DIMENSION) != 0 &&
                Ov002_IsUnaffectedByTrap(side, slot, 0) == 0) {
            if (Ov002_RemoveOwnSlotFromPlay(side, slot, 0) == 0) {
                Ov002_QueueRemoveSlotEffect(side, slot, RETURN_FROM_THE_DIFFERENT_DIMENSION, 1);
            }
            DUEL.scanIndex++;
            return 0;
        }
        DUEL.scanIndex++;
    }
    return 1;
}
