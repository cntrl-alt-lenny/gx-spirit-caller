#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Card_IsMonster(int id);
extern int Card_GetDefenceOrUnknown(int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern char gOv002_Duel_DeckCount[]; /* The first player's deck count. */

/* Lists the Deck's monsters with 1500 DEF or less, leaving out copies that the player's effects
 * record under Parasite Paracide's key. */
void Ov002_ListCardsForWitchOfTheBlackForest(int player, int unusedEffectId, int unusedFilter) {
    u32 i = 0;
    Ov002CardWord *card;
    Ov002Player *duelist;

    if (i >= *(u32 *)(gOv002_Duel_DeckCount + PLAYER_OFFSET(player))) {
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
