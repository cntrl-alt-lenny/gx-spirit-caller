#include "../game/ov002_turn.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanSummonFromExtraDeckById(int player, int cardId) {
    int extraIndex;
    Ov002CardWord *card;

    extraIndex = Ov002_FindInExtraDeckByName(player, cardId);
    if (extraIndex < 0) {
        return 0;
    }
    card = &DUEL.players[player & 1].extra[extraIndex];
    return Ov002_GetSpecialSummonMask(player, COPY_AT(card));
}
