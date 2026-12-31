#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "game/card_ids.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_summon_rules.h"

/* Lists the Deck monsters that can be Special Summoned, leaving out copies recorded under
 * Parasite Paracide. */
void Ov002_ListCardsForLastTurn(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i = 0;

    int id;
    Ov002CardWord *card;
    if (gOv002_Duel.players[player & 1].deckCount <= i) {
        return;
    }
    card = gOv002_Duel.players[player & 1].deck;
    do {
        id = card->id;
        if (Card_IsMonster(id) != 0 && Ov002_CanSpecialSummonCard(player, id) != 0) {
            if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                    card->index * 2 + card->player) == 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
        }
        i++;
        card++;
    } while (i < gOv002_Duel.players[player & 1].deckCount);
}
