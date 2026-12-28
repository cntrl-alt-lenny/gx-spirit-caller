#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern char gOv002_HandCounts[];

extern int Ov002_FindInHand(int player, u32 copy);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

/* Summons the copy named in bits 0 to 8 of effect->value from the hand. If it is not there, the
 * hand is shown to the opponent. Neither happens if the opponent has no cards in hand. */
int Ov002_ResolveSummonHandCopyOrRevealHand(Ov002Effect *effect) {
    int index;
    int state;

    index = Ov002_FindInHand(effect->player, ((FlipEvent *)&effect->value)->bits.copy);
    state = EFFECTS.resolveResult;

    if (state == 0x64) {
        goto close_hand;
    }
    if (state == 0x6e) {
        goto prompt_opponent;
    }
    if (state != 0x80) {
        goto done;
    }

    if (*(int *)(gOv002_HandCounts +
                ((1 - effect->player) & 1) * (int)sizeof(Ov002Player)) == 0) {
        return 0;
    }
    if (index < 0) {
        Ov002_QueueSetHandOpen(effect->player, 1);
        return 0x6e;
    } else {
        Ov002_StartSpecialSummonAskPosition(
                effect->player, DUEL.players[effect->player & 1].hand + index, 1, 0);
        return 0;
    }

prompt_opponent:
    Ov002_RequestCardPrompt(1 - effect->player, effect->id);
    return 0x64;

close_hand:
    Ov002_QueueSetHandOpen(effect->player, 0);
    return 0;

done:
    return 0;
}
