#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_effects.h"

extern int Card_GetAttackOrUnknown(int id);

/* Lists the Deck monsters with at most 1500 ATK, leaving out copies recorded under Parasite
 * Paracide. */
void Ov002_ListCardsForSangan(int player, int unusedEffectId, int unusedFilter) {
    u32 side = player;
    u32 i = 0;
    u32 offset = (side & 1) * sizeof(Ov002Player);
    Ov002CardWord *card;
    Ov002Player *row;

    if (i >= gOv002_Duel.players[side & 1].deckCount) {
        return;
    }
    row = (Ov002Player *)((char *)&DUEL + offset);
    card = row->deck;
    do {
        if (Card_IsMonster(card->id) != 0 && Card_GetAttackOrUnknown(card->id) <= 1500) {
            if (Ov002_SlotHasEffectValue(side, PLAYER_EFFECTS, PARASITE_PARACIDE,
                    card->index * 2 + card->player) == 0) {
                Ov002_AddToCardList(side, DECK, i);
            }
        }
        i++;
        card++;
    } while (i < row->deckCount);
}
