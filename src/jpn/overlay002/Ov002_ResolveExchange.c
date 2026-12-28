#include "../game/ov002_effect_steps.h"

extern void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);

/* Each player picks a card from the other's hand, and the two cards change hands.
 * targets[0] and targets[1] keep the two copies. */
int Ov002_ResolveExchange(Ov002Effect *effect) {
    Ov002CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (DUEL.players[0].handCount == 0 || DUEL.players[1].handCount == 0) {
            return 0;
        }
        Ov002_RequestChooseOtherHandCard(effect->player, effect->id, 1);
        return 0x7f;
    case 0x7f:
        card = DUEL.players[(1 - effect->player) & 1].hand;
        card += DUEL.replyValues[0];
        effect->targets[0] = card->index * 2 + card->player;
        Ov002_RequestChooseOtherHandCard(1 - effect->player, effect->id, 1);
        return 0x7e;
    case 0x7e:
        card = DUEL.players[effect->player & 1].hand;
        card += DUEL.replyValues[0];
        effect->targets[1] = card->index * 2 + card->player;
        Ov002_QueueCommand(DUEL_CMD_MOVE_COPY,
                (u16)(((1 - effect->player) & 1) | (HAND << 1) |
                        ((effect->targets[0] & 0x3ff) << 6)),
                (u16)((effect->player & 1) | (HAND << 1) |
                        ((DUEL.players[effect->player & 1].handCount & 0x3ff) << 6)),
                0);
        return 0x7d;
    case 0x7d:
        Ov002_QueueCommand(DUEL_CMD_MOVE_COPY,
                (u16)((effect->player & 1) | (HAND << 1) | ((effect->targets[1] & 0x3ff) << 6)),
                (u16)(((1 - effect->player) & 1) | (HAND << 1) |
                        ((DUEL.players[(1 - effect->player) & 1].handCount & 0x3ff) << 6)),
                0);
        return 0;
    }
    return 0;
}
