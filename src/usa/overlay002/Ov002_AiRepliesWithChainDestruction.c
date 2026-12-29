#include "../game/ov002_ai_event.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiRepliesWithChainDestruction(Ov002Effect *effect) {
    unsigned int i;

    for (i = 0; i < EFFECTS.eventCount; i++) {
        switch (EFFECTS.events[i]) {
        case 6:
        case 7:
        case 8:
            if (effect->player != gOv002_Chain_EventDetails[i].player &&
                    DUEL.players[gOv002_Chain_EventDetails[i].player &
                    1].slots[gOv002_Chain_EventDetails[i].slot].faceUp != 0 && Ov002_CanTargetSlot(effect,
                    gOv002_Chain_EventDetails[i].player, gOv002_Chain_EventDetails[i].slot) != 0 &&
                    Ov002_GetSlotAttack(gOv002_Chain_EventDetails[i].player,
                    gOv002_Chain_EventDetails[i].slot) <= 2000 &&
                    Ov002_CountInDeck(gOv002_Chain_EventDetails[i].player,
                    (u16)DUEL.players[gOv002_Chain_EventDetails[i].player &
                    1].slots[gOv002_Chain_EventDetails[i].slot].card.id) != 0) {
                return 1;
            }
            break;
        }
    }
    return 0;
}
