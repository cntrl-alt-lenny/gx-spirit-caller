#include "game/ov002_areas.h"
#include "../game/ov002_chain.h"
#include "game/card_ids.h"

extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId); /* whether the player may summon the card */
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* Monsters in the deck with at most maxAttack ATK that may be summoned and are not marked with the
 * Parasite Paracide effect. */
void Ov002_ListCardsForDamageCondenser(int player, int unused1, int maxAttack) {
    u32 limit = maxAttack;
    int side = player & 1;
    u32 i = 0;
    int id;
    Ov002CardWord *card;
    Ov002Player *row;

    if (i < DUEL.players[side].deckCount) {
        row = &DUEL.players[(u32)side];
        card = row->deck;
        do {
            id = card->id;
            if (Card_IsMonster(id) != 0 && (u32)Card_GetAttackOrUnknown(id) <= limit &&
                    Ov002_CanSpecialSummonCard(player, id) != 0) {
                if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                            card->index * 2 + card->player) == 0) {
                    Ov002_AddToCardList(player, DECK, i);
                }
            }
            i++;
            card++;
        } while (i < row->deckCount);
    }
}
