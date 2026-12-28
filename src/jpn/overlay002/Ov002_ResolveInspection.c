#include "../game/ov002_effect_steps.h"

extern unsigned int Ov002_Random(unsigned int upperBound);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueShowTargetCopy(int player, int area, int copy);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_QueueShowHandCard(int player, int copy);

/* Shows one card of the other player's hand, picked at random. */
int Ov002_ResolveInspection(Ov002Effect *effect) {
    int handIndex;
    int id;
    Ov002CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    card = &DUEL.players[effect->player & 1].slots[effect->slot].card;
    if (effect->copy != card->index * 2 + card->player) {
        return 0;
    }
    if (DUEL.players[(1 - effect->player) & 1].handCount != 0) {
        handIndex = Ov002_Random(DUEL.players[(1 - effect->player) & 1].handCount);
        id = DUEL.players[(1 - effect->player) & 1].hand[handIndex].id;
        Ov002_QueueCommand((u16)(((1 - effect->player) ? DUEL_CMD_PLAYER_BIT : 0) |
                DUEL_CMD_CYCLE_HAND_HIGHLIGHT), 0, 0, 0);
        card = DUEL.players[(1 - effect->player) & 1].hand;
        Ov002_QueueShowTargetCopy(1 - effect->player, HAND,
                card[handIndex].index * 2 + card[handIndex].player);
        Ov002_QueueSendCardId(1 - effect->player, id);
        card = DUEL.players[(1 - effect->player) & 1].hand;
        Ov002_QueueShowHandCard(1 - effect->player,
                card[handIndex].index * 2 + card[handIndex].player);
    }
    return 0;
}
