#include "../game/ov002_effect_steps.h"

extern int Ov002_RunCanActivateTest(Ov002Effect *effect, Ov002Effect *context);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueWait(int threshold);
extern int Ov002_CountInHand(int player, int cardId);
extern int Card_HasSameName(int first, int second);
extern void Ov002_RequestDDDesignatorHandChoice(int player, int effectId, int declaredId);
extern void Ov002_QueueRemoveFromPlayByHandCopy(int player, Ov002CardWord *card, int flags);
extern void Ov002_RequestRandomHandChoice(int player, int removeCount);

/* targets[0] is the declared card. If the other player's hand has it, it is removed from play: they
 * choose which one if there are several. If not, a random card of the hand of this
 * card's player is removed from play. */
int Ov002_ResolveDDDesignator(Ov002Effect *effect, Ov002Effect *context) {
    u32 i;
    int declaredId = effect->targets[0];

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        int count;

        if (Ov002_RunCanActivateTest(effect, context) == 0) {
            return 0;
        }
        Ov002_QueueSetHandOpen(1 - effect->player, 1);
        Ov002_QueueWait(30);
        count = Ov002_CountInHand(1 - effect->player, (u16)declaredId);
        if (count == 0) {
            return 0x78;
        }
        if (count == 1) {
            i = 0;
            if (i < DUEL.players[(1 - effect->player) & 1].handCount) {
                do {
                    if (Card_HasSameName(DUEL.players[(1 - effect->player) & 1].hand[i].id,
                            declaredId) != 0) {
                        DUEL.replyValues[0] = i;
                    }
                    i++;
                } while (i < DUEL.players[(1 - effect->player) & 1].handCount);
            }
            return 0x7e;
        }
        return 0x7f;
    }
    case 0x7f:
        Ov002_RequestDDDesignatorHandChoice(1 - effect->player, effect->id, declaredId);
        return 0x7e;
    case 0x7e:
        Ov002_QueueRemoveFromPlayByHandCopy(1 - effect->player,
                &DUEL.players[(1 - effect->player) & 1].hand[DUEL.replyValues[0]], 1);
        return 0x64;
    case 0x78:
        Ov002_ShowPrompt(effect->player, MSG_NO_HAND_TARGET);
        return 0x77;
    case 0x77:
        Ov002_RequestRandomHandChoice(effect->player, 1);
        return 0x64;
    case 0x64:
        Ov002_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
