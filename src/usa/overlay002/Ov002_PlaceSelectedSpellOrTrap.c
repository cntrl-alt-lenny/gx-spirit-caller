#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

extern int Ov002_QueuePlaceSpellOrTrap(int player, int idx, int flag);
extern void Ov002_AppendChainReply(u32 trigger, int copy, void *previous);
extern void Ov002_QueueEffectForEvent(u32 trigger, int copy);
extern unsigned int Card_GetType(int id);
extern void Ov002_QueueSetPlayerFlag(int player, int bit, int enabled);

void Ov002_PlaceSelectedSpellOrTrap(int activate, int reply, void *previous) {
    if (DUEL.actionState == 0) {
        DUEL.actionSlot =
                Ov002_QueuePlaceSpellOrTrap(DUEL.selectedPlayer, DUEL.selectedIndex, activate);
        (DUEL.actionState)++;
        return;
    }
    if (activate != 0) {
        if (reply != 0) {
            Ov002_AppendChainReply(((DUEL.selectedPlayer << 31) & 0x80000000) |
                                           ((DUEL.actionSlot << 16) & 0x1f0000) |
                                           (DUEL.selectedId & 0xffff),
                    DUEL.selectedCopy & 0xffff, previous);
        } else {
            Ov002_QueueEffectForEvent(((DUEL.selectedPlayer << 31) & 0x80000000) |
                                              ((DUEL.actionSlot << 16) & 0x1f0000) |
                                              (DUEL.selectedId & 0xffff),
                    DUEL.selectedCopy & 0xffff);
        }
        if (Card_GetType(DUEL.selectedId) == CARD_TYPE_SPELL) {
            Ov002_QueueSetPlayerFlag(DUEL.selectedPlayer, 0x1a, 1);
        }
    }
    DUEL.selectionDone = 0;
}
