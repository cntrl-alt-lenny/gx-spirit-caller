#include "game/ov002_areas.h"
#include "../game/ov002_chain.h"
#include "game/card_ids.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_summon_rules.h"

/* Ov002_CanSpecialSummonCard  whether the player may summon the card */

extern int Card_GetAttackOrUnknown(int id);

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
