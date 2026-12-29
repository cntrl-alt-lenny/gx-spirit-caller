#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_card_search.h"

int Ov002_AiScoreByHandLevel(int player, int handIndex) {
    Ov002CardWord *card = &DUEL.players[player & 1].hand[handIndex];

    return Ov002_GetHandCardLevel(player, COPY_AT(card));
}
