#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_slot_effects.h"

extern int Card_IsFusion(int id);
extern unsigned int Card_GetType(int id);
void Ov002_TributeHandCard(int player, int index, int flag) {
    int kind = GRAVE;
    Ov002CardWord *cards;
    Ov002_PayChainEnergyCost(player);
    if (flag != 0 && Ov002_CountActiveCards(SAMSARA) != 0) {
        if (Card_IsFusion(gOv002_Duel.players[player & 1].hand[index].id) != 0) {
            kind = EXTRA_DECK;
        } else {
            kind = DECK;
        }
    }
    cards = gOv002_Duel.players[player & 1].hand;
    Ov002_QueueHandCardDeparture(player, &cards[index], 0x1000, kind, 0, 0);
    if (Card_GetType(cards[index].id) == 1) {
        Ov002_QueueAddPlayerEffect(player, SUPER_REJUVENATION, 2, 0);
    }
}
