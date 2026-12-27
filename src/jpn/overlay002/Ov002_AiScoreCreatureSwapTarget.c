#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Card_IsToken(int id);
extern int Ov002_AiIsCreatureSwapCandidate(int cardId);

int Ov002_AiScoreCreatureSwapTarget(int player, int slotIndex) {
    Ov002CardWord *slot = &DUEL.players[player & 1].slots[slotIndex].card;
    unsigned int id = slot->id;

    if (DUEL.players[player & 1].slots[slotIndex].faceUp != 0) {
        if (id == AMEBA) {
            return 3;
        }
    }
    if (Card_IsToken(id) != 0) {
        return 2;
    }
    return Ov002_AiIsCreatureSwapCandidate(id) != 0;
}
