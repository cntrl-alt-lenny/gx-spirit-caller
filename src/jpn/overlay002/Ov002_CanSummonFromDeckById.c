#include "../game/ov002_turn.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanSummonFromDeckById(int player, int cardId) {
    int deckIndex;
    Ov002CardWord *card;

    deckIndex = Ov002_FindInDeckByName(player, cardId);
    if (deckIndex < 0) {
        return 0;
    }
    card = &DUEL.players[player & 1].deck[deckIndex];
    return Ov002_GetSpecialSummonMask(player, COPY_AT(card));
}
