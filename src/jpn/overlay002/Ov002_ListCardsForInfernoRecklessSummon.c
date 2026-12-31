#include "game/ov002_extra_cards.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

extern int Card_HasSameName(int first, int second);
void Ov002_ListCardsForInfernoRecklessSummon(int player, int unused, int card) {
    unsigned int i = 0;
    if (gOv002_Duel.players[player & 1].deckCount > i) {
        Ov002CardWord *e = gOv002_Duel.players[player & 1].deck;
        Ov002Player *base = &gOv002_Duel.players[player & 1];
        do {
            if (Card_HasSameName(e->id, card) != 0 &&
                Ov002_CanSpecialSummonCard(player, card) != 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
            i++;
            e++;
        } while (i < base->deckCount);
    }
    if (Ov002_CountActiveCards(NECROVALLEY) == 0 ||
            Ov002_CountActiveCardsOf(player, 0x158b, -1) != 0) {
        i = 0;
        if (gOv002_Duel.players[player & 1].graveCount > i) {
            Ov002CardWord *e = gOv002_Duel.players[player & 1].grave;
            Ov002Player *base = &gOv002_Duel.players[player & 1];
            do {
                if (Card_HasSameName(e->id, card) != 0 &&
                    Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
                i++;
                e++;
            } while (i < base->graveCount);
        }
    }
    i = 0;
    if (gOv002_Duel.players[player & 1].handCount > i) {
        Ov002CardWord *e = gOv002_Duel.players[player & 1].hand;
        Ov002Player *base = &gOv002_Duel.players[player & 1];
        do {
            if (Card_HasSameName(e->id, card) != 0 &&
                Ov002_CanSpecialSummonCard(player, card) != 0) {
                Ov002_AddToCardList(player, HAND, i);
            }
            i++;
            e++;
        } while (i < base->handCount);
    }
}
