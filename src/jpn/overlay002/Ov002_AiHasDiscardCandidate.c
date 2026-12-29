#include "game/ov002_ai_filter.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiHasDiscardCandidate(int player) {
    int index;
    Ov002CardWord *entry;

    index = Ov002_AiPickDiscard(player, Ov002_AiAcceptAnyHandCard, 1, 1);
    if (index < 0) {
        return 0;
    }
    entry = &DUEL.players[player & 1].hand[index];
    return Ov002_AiShouldKeepCard(player, 1, (unsigned short)entry->id) == 0;
}
