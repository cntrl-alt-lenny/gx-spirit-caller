#include "game/ov002_ai_filter.h"
#include "../game/ov002_ai.h"

extern int Ov002_AiAcceptAnyHandCard(int player, int area, int index);
extern int Ov002_AiPickDiscard(int player, Ov002AiFilter filter, int flag, int excludeFallback);
extern int Ov002_AiShouldKeepCard(int player, int priority, int id);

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
