#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_summon.h"

extern unsigned int Card_GetType(int id);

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
