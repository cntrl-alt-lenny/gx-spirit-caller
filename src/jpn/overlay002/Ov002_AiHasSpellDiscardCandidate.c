#include "game/ov002_ai_filter.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiHasSpellDiscardCandidate(int player) {
    int index;
    Ov002CardWord *entry;
    unsigned short cardId;

    index = Ov002_AiPickDiscard(player, Ov002_AiAcceptHandSpell, 1, 1);
    if (index < 0) {
        return 0;
    }
    entry = &DUEL.players[player & 1].hand[index];
    cardId = (unsigned short)entry->id;
    return Ov002_AiShouldKeepCard(player, 1, cardId) == 0 ? 1 : 0;
}
