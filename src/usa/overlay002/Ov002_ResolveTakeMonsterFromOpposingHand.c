#include "../game/ov002_effect_steps.h"

extern int Ov002_CountMonstersInHand(int player);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);

/* The effect's player takes a monster out of the other player's hand. A hand without monsters is
 * shown instead. */
int Ov002_ResolveTakeMonsterFromOpposingHand(Ov002Effect *effect, Ov002Effect *previous) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanActivateEffect(effect, previous) == 0) {
            return 0;
        }
        if (Ov002_CountMonstersInHand(1 - effect->player) == 0) {
            Ov002_QueueSetHandOpen(1 - effect->player, 1);
            return 0x6e;
        }
        Ov002_RequestChooseOtherHandCard(effect->player, effect->id, 1);
        return 0x7f;
    case 0x7f: {
        int player = effect->player;
        int opponent = 1 - player;
        u32 copy = COPY(DUEL.players[opponent & 1].hand[DUEL.replyValues[0]]);
        u32 handCount = DUEL.players[player & 1].handCount;

        /* Both locations are an Ov002MoveLocation. */
        Ov002_QueueCommand(DUEL_CMD_MOVE_COPY,
                (u16)((opponent & 1) | (HAND << 1) | ((copy & 0x3ff) << 6)),
                (u16)((player & 1) | (HAND << 1) | ((handCount & 0x3ff) << 6)), 0);
        return 0;
    }
    case 0x6e:
        Ov002_ShowPrompt(effect->player, MSG_NO_HAND_TARGET);
        return 0x64;
    case 0x64:
        Ov002_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
