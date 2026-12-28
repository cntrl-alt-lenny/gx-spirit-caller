#include "../game/ov002_effect_steps.h"

extern int gOv002_Duel_DeckCount[];
extern int Card_HasSameName(int first, int second);
extern void Ov002_QueueShowTargetAtDeckTop(int player);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);

/* Shows the top card of the player's deck. It goes to the hand if it has the name in targets[0],
 * else to the grave. */
int Ov002_ResolveArchfiendsOath(Ov002Effect *effect) {
    if (*(int *)((char *)gOv002_Duel_DeckCount +
                (effect->player & 1) * (int)sizeof(Ov002Player)) == 0) {
        goto done;
    }

    Ov002_QueueFlipDeckTopDisplay(effect->player);
    Ov002_QueueShowTargetAtDeckTop(effect->player);

    if (Card_HasSameName(DUEL.players[effect->player & 1].deck[0].id, effect->targets[0]) != 0) {
        Ov002_AddDeckCardToHand(effect->player, &DUEL.players[effect->player & 1].deck[0]);
    } else {
        Ov002_SendDeckTopToGrave(effect->player, 1, 0);
    }
done:
    return 0;
}
