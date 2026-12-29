#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_summon_rules.h"

/*
 * Ov002_GetHandCardLevel  the Level of a copy in the hand
 * Ov002_CanSpecialSummonCard  may the player Special Summon it?
 */

extern u32 Card_GetType(int id);
extern u32 Card_GetLevel(int id);

/* Lists the monsters of types 10, 11 and 16 in the hand and the Deck up to a Level, which is that
 * of the tribute plus 3. Copies marked by Parasite Paracide are left out. */
void Ov002_ListCardsForNinjitsuArtOfTransformation(int player, int unusedEffectId,
        int maxLevelArg) {
    u32 maxLevel = maxLevelArg;
    u32 i = 0;

    if (i < DUEL.players[player & 1].handCount) {
        do {
            int id = DUEL.players[player & 1].hand[i].id;
            u32 type = Card_GetType(id);

            if (type == 10 || type == 11 || type == 16) {
                if (Ov002_GetHandCardLevel(player, COPY(DUEL.players[player & 1].hand[i])) <=
                                maxLevel &&
                        Ov002_CanSpecialSummonCard(player, id) != 0 &&
                        Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                                COPY(DUEL.players[player & 1].hand[i])) == 0) {
                    Ov002_AddToCardList(player, HAND, i);
                }
            }
            i++;
        } while (i < DUEL.players[player & 1].handCount);
    }
    i = 0;
    if (i < DUEL.players[player & 1].deckCount) {
        do {
            int id = DUEL.players[player & 1].deck[i].id;
            u32 type = Card_GetType(id);

            if (type == 10 || type == 11 || type == 16) {
                if (Card_GetLevel(id) <= maxLevel && Ov002_CanSpecialSummonCard(player, id) != 0 &&
                        Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                                COPY(DUEL.players[player & 1].deck[i])) == 0) {
                    Ov002_AddToCardList(player, DECK, i);
                }
            }
            i++;
        } while (i < DUEL.players[player & 1].deckCount);
    }
}
