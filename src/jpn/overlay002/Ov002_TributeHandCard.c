#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void Ov002_PayChainEnergyCost(int player);
extern int Ov002_CountActiveCards(int id);
extern int Card_IsFusion(int id);
extern unsigned int Card_GetType(int id);
extern void Ov002_QueueHandCardDeparture(int player, Ov002CardWord *card, int flags, int kind, int active, int mode);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
void Ov002_TributeHandCard(int player, int index, int flag) {
    int kind = GRAVE;
    Ov002CardWord *cards;
    Ov002_PayChainEnergyCost(player);
    if (flag != 0 && Ov002_CountActiveCards(0x19da) != 0) {
        if (Card_IsFusion(data_ov002_022cf08c.players[player & 1].hand[index].id) != 0)
            kind = EXTRA_DECK;
        else
            kind = DECK;
    }
    cards = data_ov002_022cf08c.players[player & 1].hand;
    Ov002_QueueHandCardDeparture(player, &cards[index], 0x1000, kind, 0, 0);
    if (Card_GetType(cards[index].id) == 1)
        Ov002_AddPlayerEffect(player, 0x14e2, 2, 0);
}
