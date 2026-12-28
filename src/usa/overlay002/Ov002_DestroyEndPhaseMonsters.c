#include "../game/ov002_turn.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

int Ov002_DestroyEndPhaseMonsters(u32 turnPlayer, int effectId) {
    while (DUEL.scanIndex < 2 * MONSTER_SLOTS) {
        u32 scan = DUEL.scanIndex;
        int player;
        int slot;
        player = turnPlayer ^ (scan / MONSTER_SLOTS);
        slot = DUEL.scanIndex % MONSTER_SLOTS;
        if (SLOT(player, slot).card.id != 0 && Ov002_SlotHasEffect(player, slot, effectId) != 0) {
            if (Ov002_DestroySlotByCardId(player, slot, 0, 0) == 0) {
                Ov002_QueueRemoveSlotEffect(player, slot, effectId, 1);
            }
            DUEL.scanIndex++;
            return 0;
        }
        DUEL.scanIndex++;
    }
    return 1;
}
