#include "../game/ov002_effect_steps.h"

enum { TYPE_INSECT = 10 };

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId); /* Can the player Special Summon this card? */
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

/* Insects in the Deck one Level above the tribute, except a copy marked by Parasite Paracide. */
void Ov002_ListCardsForInsectImitation(int player, int unusedEffectId, int tributeLevel) {
    u32 oldLevel = tributeLevel;
    u32 newLevel;
    u32 i = 0;
    int id;
    Ov002CardWord *card;
    Ov002Player *row;
    int side = player & 1;

    if (i < DUEL.players[side].deckCount) {
        card = DUEL.players[side].deck;
        row = &DUEL.players[side];
        do {
            id = card->id;
            if (Card_GetType(id) == TYPE_INSECT &&
                    (newLevel = oldLevel + 1) == Card_GetLevel(id) &&
                    Ov002_CanSpecialSummonCard(player, id) != 0 &&
                    Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                            COPY_AT(card)) == 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
            i++;
            card++;
        } while (i < row->deckCount);
    }
}
