#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/card_text.h"

extern int Card_GetDefenceOrUnknown(int id);

/* Lists the Deck's monsters with 1500 DEF or less, leaving out copies that the player's effects
 * record under Parasite Paracide's key. */
void Ov002_ListCardsForWitchOfTheBlackForest(int player, int unusedEffectId, int unusedFilter) {
    u32 i = 0;
    Ov002CardWord *card;
    Ov002Player *duelist;

    if (i >= gOv002_Duel.players[player & 1].deckCount) {
        return;
    }
    duelist = &DUEL.players[player & 1];
    card = duelist->deck;
    do {
        if (Card_IsMonster(card->id) != 0 && Card_GetDefenceOrUnknown(card->id) <= 1500) {
            if (Ov002_SlotHasEffectValue(
                        player, PLAYER_EFFECTS, PARASITE_PARACIDE, COPY_AT(card)) == 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
        }
        i++;
        card++;
    } while (i < duelist->deckCount);
}
